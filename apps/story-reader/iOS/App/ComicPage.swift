import SwiftUI

/// A page of comic panels. Each tap brings in the next one; after the last, a tap turns the page.
struct ComicPage: View {
    let panels: [Panel]
    let leaf: Int
    let reader: Reader
    let isOpen: Bool

    @Environment(\.accessibilityReduceMotion) private var reduceMotion
    @State private var opened: [Date] = []
    @State private var touches: [TouchState]
    @State private var returning = false

    init(panels: [Panel], leaf: Int, reader: Reader, isOpen: Bool) {
        self.panels = panels
        self.leaf = leaf
        self.reader = reader
        self.isOpen = isOpen
        _touches = State(initialValue: panels.map { _ in TouchState() })
    }

    /// A page that is still turning already shows its first panel.
    private var shown: Int { max(opened.count, reader.finished.contains(leaf) ? panels.count : 1) }

    var body: some View {
        GeometryReader { space in
            ZStack(alignment: .topLeading) {
                ForEach(panels.indices, id: \.self) { index in
                    let shape = PanelShape(corners: panels[index].corners)
                    if index < shown {
                        PanelView(panel: panels[index], touch: touches[index], opened: opened(index), page: space.size, atOnce: returning)
                            .transition(reduceMotion ? .opacity : .scale(scale: 1.18).combined(with: .opacity))
                    } else {
                        shape.stroke(ink.opacity(0.13), lineWidth: 1.5)
                    }
                }
                ForEach(panels.indices, id: \.self) { index in
                    if index < shown {
                        ForEach(Array(panels[index].letters.enumerated()), id: \.offset) { _, letter in
                            if letter.kind != .sound {
                                CardView(letter: letter, page: space.size)
                                    .revealed(letter, touch: touches[index], opened: opened(index), atOnce: returning, from: letter.tail ?? letter.at)
                            }
                        }
                    }
                }
            }
            .contentShape(Rectangle())
            .onTapGesture { advance() }
            .simultaneousGesture(DragGesture(minimumDistance: 30).onEnded { drag in
                let across = drag.translation.width
                guard abs(across) > 50, abs(across) > abs(drag.translation.height) * 1.5 else { return }
                reader.open(leaf + (across < 0 ? 1 : -1))
            }, isEnabled: reduceMotion)
        }
        .padding(.horizontal, 8)
        .padding(.bottom, 36)
        .background { bone.ignoresSafeArea() }
        .accessibilityElement(children: .contain)
        .accessibilityIdentifier("comic")
        .accessibilityAction(named: "Next panel") { advance() }
        .onChange(of: isOpen, initial: true) { _, open in
            guard open else { return }
            touches = panels.map { _ in TouchState() }
            returning = reader.finished.contains(leaf)
            opened = Array(repeating: .now, count: returning ? panels.count : 1)
        }
        .task(id: isOpen) {
            // A page starts over only once it has turned out of sight.
            guard !isOpen, !opened.isEmpty else { return }
            try? await Task.sleep(for: .seconds(1))
            if Task.isCancelled { return }
            touches = panels.map { _ in TouchState() }
            opened = []
        }
        .task(id: finishedTouch) {
            // A finished touch carries the story on: the shot is fired, so show what it hit.
            guard let beat = finishedTouch, !returning else { return }
            try? await Task.sleep(for: .seconds(max(1.3, beat == panels.count - 1 ? readingTime(beat) : 0)))
            if !Task.isCancelled, opened.count == beat + 1 { advance() }
        }
    }

    private func opened(_ index: Int) -> Date? { index < opened.count ? opened[index] : nil }

    /// The newest panel, once the reader has finished touching it.
    private var finishedTouch: Int? {
        guard let beat = opened.indices.last, let touch = panels[beat].shot.touch else { return nil }
        let state = touches[beat]
        return (touch.kind == .drag ? state.doneAt : state.releasedAt) == nil ? nil : beat
    }

    /// Seconds the reader still needs for the words of a panel, counted from its touch.
    private func readingTime(_ beat: Int) -> Double {
        let cards = panels[beat].letters.filter { $0.kind != .sound }
        func needed(_ cards: [Letter]) -> Double {
            let words = cards.reduce(0) { $0 + $1.text.split(whereSeparator: \.isWhitespace).count }
            return cards.isEmpty ? 0 : (cards.compactMap(\.start.delay).max() ?? 0) + 1 + Double(words) / 3
        }
        let before = needed(cards.filter { $0.start.on == nil }) - Date.now.timeIntervalSince(opened[beat])
        return max(before, 0) + needed(cards.filter { $0.start.on != nil })
    }

    private func advance() {
        guard isOpen, let beat = opened.indices.last else { return }
        if !returning, let touch = panels[beat].shot.touch, !touches[beat].used {
            touches[beat].perform(touch, at: Date.now.timeIntervalSince(opened[beat]))
            return
        }
        guard opened.count < panels.count else {
            reader.finished.insert(leaf)
            reader.open(leaf + 1)
            return
        }
        withAnimation(reduceMotion ? .easeInOut(duration: 0.25) : .spring(duration: 0.28, bounce: 0.25)) {
            opened.append(.now)
        }
        Haptic.light.play()
    }
}

private struct PanelShape: Shape {
    let corners: [[Double]]

    func path(in rect: CGRect) -> Path {
        Path { path in
            path.addLines(corners.map { CGPoint(x: $0[0] * rect.width, y: $0[1] * rect.height) })
            path.closeSubpath()
        }
    }
}

private struct PanelView: View {
    let panel: Panel
    let touch: TouchState
    let opened: Date?
    let page: CGSize
    let atOnce: Bool

    private var sounds: AnyView? {
        let words = panel.letters.filter { $0.kind == .sound }
        if words.isEmpty { return nil }
        return AnyView(ForEach(Array(words.enumerated()), id: \.offset) { _, word in
            SoundWord(letter: word)
                .revealed(word, touch: touch, opened: opened, atOnce: atOnce, from: word.at)
        })
    }

    var body: some View {
        let shape = PanelShape(corners: panel.corners)
        let bounds = shape.path(in: CGRect(origin: .zero, size: page)).boundingRect
        let width = bounds.width / panel.focus[2]
        let art = CGSize(width: width, height: width * 1.5)
        ZStack(alignment: .topLeading) {
            shape.fill(ink).offset(x: 4, y: 4)
            ZStack {
                PageArt(page: panel.shot, touch: touch, opened: opened, inked: sounds)
                if let spot = panel.shot.touch {
                    TouchSpot(touch: spot, state: touch, opened: opened)
                }
            }
            .frame(width: art.width, height: art.height)
            .offset(x: bounds.minX - panel.focus[0] * art.width, y: bounds.minY - panel.focus[1] * art.height)
            .frame(width: page.width, height: page.height, alignment: .topLeading)
            .background(ink)
            .clipShape(shape)
            .contentShape(shape)
            shape.stroke(ink, style: StrokeStyle(lineWidth: 3, lineJoin: .miter))
                .allowsHitTesting(false)
        }
    }
}
