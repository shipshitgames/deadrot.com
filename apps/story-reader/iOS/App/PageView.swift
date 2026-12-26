import SwiftUI

/// One leaf of the book: cover, story page or ending.
struct PageView: View {
    let leaf: Int
    let reader: Reader

    @Environment(\.accessibilityReduceMotion) private var reduceMotion
    @State private var touch = TouchState()
    @State private var opened: Date?
    @ScaledMetric(relativeTo: .body) private var textSize = 19

    private var isOpen: Bool { reader.leaf == leaf && reader.isAwake }

    var body: some View {
        if let panels = page?.panels {
            ComicPage(panels: panels, leaf: leaf, reader: reader, isOpen: isOpen)
        } else {
            prose
        }
    }

    private var prose: some View {
        GeometryReader { screen in
            let footer: CGFloat = (1...reader.book.pages.count).contains(leaf) ? 64 : 0
            let art = CGSize(width: screen.size.width, height: screen.size.width * 1.5)
            ScrollView {
                ZStack(alignment: .top) {
                    if let page {
                        PageArt(page: page, touch: touch, opened: opened)
                            .frame(width: art.width, height: art.height)
                            .clipped()
                        LinearGradient(
                            stops: [.init(color: .clear, location: 0.58), .init(color: .black.opacity(0.9), location: 0.71), .init(color: .black, location: 0.78)],
                            startPoint: .top, endPoint: .bottom
                        )
                        .frame(height: art.height)
                        .allowsHitTesting(false)
                        if let spot = page.touch {
                            TouchSpot(touch: spot, state: touch, opened: opened)
                                .frame(width: art.width, height: art.height)
                        }
                    }
                    words
                        .fixedSize(horizontal: false, vertical: true)
                        .padding(.horizontal, 24)
                        .padding(.top, page == nil ? screen.size.height * 0.35 : art.height * 0.69)
                        .padding(.bottom, 12 + screen.safeAreaInsets.bottom)
                        .frame(maxWidth: .infinity, alignment: .leading)
                }
                .frame(minHeight: screen.size.height - footer, alignment: .top)
                .contentShape(Rectangle())
                .simultaneousGesture(DragGesture(minimumDistance: 30).onEnded { drag in
                    // Use the scrolling content's coordinates so the hit area follows the art.
                    if let spot = page?.touch, spot.rect(in: art).contains(drag.startLocation) { return }
                    let across = drag.translation.width
                    guard abs(across) > 50, abs(across) > abs(drag.translation.height) * 1.5 else { return }
                    reader.open(leaf + (across < 0 ? 1 : -1))
                }, isEnabled: reduceMotion)
            }
            .scrollBounceBehavior(.basedOnSize)
            .scrollIndicators(.hidden)
            .ignoresSafeArea()
            .padding(.bottom, footer)
        }
        .background(.black)
        .onChange(of: isOpen, initial: true) { _, open in
            touch = TouchState()
            opened = open ? .now : nil
        }
        .task(id: opened) { await playHaptics() }
    }

    private var page: Page? {
        switch leaf {
        case 0: reader.book.cover
        case 1...reader.book.pages.count: reader.book.pages[leaf - 1]
        default: nil
        }
    }

    @ViewBuilder private var words: some View {
        if leaf == 0 {
            VStack(alignment: .leading, spacing: 6) {
                Text(reader.book.title)
                    .font(.system(size: 52, weight: .bold, design: .serif))
                    .minimumScaleFactor(0.6)
                    .accessibilityAddTraits(.isHeader)
                Text(reader.book.subtitle)
                    .font(.system(size: textSize, design: .serif))
                    .foregroundStyle(.secondary)
                LeafButton("Start reading") { reader.open(1) }
                    .padding(.top, 20)
            }
        } else if let page {
            VStack(alignment: .leading, spacing: 12) {
                ForEach(Array(page.text.enumerated()), id: \.offset) { _, paragraph in
                    Text(paragraph)
                }
            }
            .font(.system(size: textSize, design: .serif))
            .lineSpacing(textSize * 0.24)
            .foregroundStyle(Color(red: 0.94, green: 0.9, blue: 0.85))
        } else {
            VStack(alignment: .leading, spacing: 20) {
                Text(reader.book.closing)
                    .font(.system(size: textSize * 1.4, design: .serif))
                LeafButton("Read again") { reader.open(0) }
            }
        }
    }

    private func playHaptics() async {
        guard let opened, let page else { return }
        let beats = page.effects
            .compactMap { effect in
                effect.haptic.map { (effect, page.readingTime(to: effect.start.cue) + (effect.start.delay ?? 0), $0) }
            }
            .sorted { $0.1 < $1.1 }
        for (effect, time, haptic) in beats {
            try? await Task.sleep(for: .seconds(time - Date.now.timeIntervalSince(opened)))
            if Task.isCancelled { return }
            if effect.start.on == nil || !touch.used { haptic.play() }
        }
    }
}

private struct LeafButton: View {
    let title: String
    let action: () -> Void

    init(_ title: String, action: @escaping () -> Void) {
        self.title = title
        self.action = action
    }

    var body: some View {
        Button(action: action) {
            Text(title)
                .font(.headline)
                .foregroundStyle(.black)
                .padding(.horizontal, 22)
                .frame(minHeight: 48)
                .background(Color(red: 1, green: 0.45, blue: 0.15), in: .capsule)
        }
    }
}
