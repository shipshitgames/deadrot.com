import CoreText
import SwiftUI

let bone = Color(red: 0.95, green: 0.9, blue: 0.8)
let ink = Color(red: 0.045, green: 0.03, blue: 0.03)
private let amber = Color(red: 0.96, green: 0.7, blue: 0.3)
private let blood = Color(red: 0.62, green: 0.05, blue: 0.03)

@MainActor private enum Lettering {
    /// Comic lettering for words, a heavy display face for noises.
    static let words = load("Kalam-Bold")
    static let noise = load("Bangers-Regular")

    private static func load(_ name: String) -> CTFontDescriptor? {
        guard let url = Bundle.main.url(forResource: name, withExtension: "ttf"),
              let found = CTFontManagerCreateFontDescriptorsFromURL(url as CFURL) as? [CTFontDescriptor] else { return nil }
        return found.first
    }

    static func font(_ size: CGFloat) -> Font {
        words.map { Font(CTFontCreateWithFontDescriptor($0, size, nil)) } ?? .system(size: size, weight: .bold)
    }
}

// MARK: Reveal

extension View {
    /// Springs the lettering out of its source at its moment.
    func revealed(_ letter: Letter, touch: TouchState, opened: Date?, atOnce: Bool, from: [Double]) -> some View {
        modifier(Reveal(start: letter.start, touch: touch, opened: opened, atOnce: atOnce, anchor: UnitPoint(x: from[0], y: from[1])))
    }
}

private struct Reveal: ViewModifier {
    let start: Trigger
    let touch: TouchState
    let opened: Date?
    /// A page read before opens with all its words in place.
    let atOnce: Bool
    let anchor: UnitPoint

    @Environment(\.accessibilityReduceMotion) private var reduceMotion
    @State private var shown = false

    private struct Cue: Equatable {
        let opened: Date?
        let ready: Bool
    }

    private var ready: Bool {
        switch start.on {
        case nil: true
        case .touch: touch.used
        case .done: touch.doneAt != nil
        }
    }

    func body(content: Content) -> some View {
        content
            .scaleEffect(shown || atOnce || reduceMotion ? 1 : 0.35, anchor: anchor)
            .opacity(shown || atOnce ? 1 : 0)
            .allowsHitTesting(false)
            .task(id: Cue(opened: opened, ready: ready)) {
                guard opened != nil, ready, !shown else { return }
                try? await Task.sleep(for: .seconds(start.delay ?? 0))
                if Task.isCancelled { return }
                withAnimation(reduceMotion ? .easeIn(duration: 0.2) : .spring(duration: 0.26, bounce: 0.4)) { shown = true }
            }
    }
}

// MARK: Captions, speech and radio

struct CardView: View {
    let letter: Letter
    let page: CGSize
    @ScaledMetric(relativeTo: .body) private var scale = 1.0

    private var seed: Double { Double(letter.text.count) + letter.at[0] * 31 }

    var body: some View {
        Pinned(at: UnitPoint(x: letter.at[0], y: letter.at[1])) { lettering }
            .frame(width: page.width, height: page.height)
            .coordinateSpace(.named("page"))
    }

    @ViewBuilder private var lettering: some View {
        switch letter.kind {
        case .caption:
            words(14.5, letter.text, .leading)
                .padding(.horizontal, 10)
                .padding(.top, 4)
                .padding(.bottom, 1)
                .background {
                    ZStack {
                        Strip(seed: seed, grow: 2).fill(ink).offset(x: 1.5, y: 2)
                        Strip(seed: seed, grow: 0).fill(amber)
                    }
                }
        case .speech:
            words(16.5, letter.text.uppercased(), .center)
                .padding(.horizontal, 19)
                .padding(.top, 11)
                .padding(.bottom, 7)
                .background { balloon(radio: false) }
                .accessibilityLabel(letter.text)
        case .radio:
            words(16.5, letter.text.uppercased(), .center)
                .padding(.horizontal, 21)
                .padding(.top, 17)
                .padding(.bottom, 9)
                .background { balloon(radio: true) }
                .overlay(alignment: .topLeading) {
                    HStack(spacing: 5) {
                        Image(systemName: "antenna.radiowaves.left.and.right").font(.system(size: 10, weight: .black))
                        Text(letter.from ?? "").font(Lettering.font(13 * min(scale, 1.15))).offset(y: 1.5)
                    }
                    .foregroundStyle(bone)
                    .padding(.horizontal, 9)
                    .padding(.vertical, 1)
                    .background {
                        ZStack {
                            Strip(seed: seed, grow: 2).fill(ink)
                            Strip(seed: seed, grow: 0).fill(blood)
                        }
                    }
                    .rotationEffect(.degrees(-3))
                    .offset(x: 10, y: -10)
                }
                .accessibilityLabel("\(letter.from ?? "Radio"): \(letter.text)")
        case .sound:
            EmptyView()
        }
    }

    /// The writer breaks the lines. They sit closer than the face allows by itself, as lettering does.
    private func words(_ size: CGFloat, _ text: String, _ side: HorizontalAlignment) -> some View {
        let size = size * min(scale, 1.15)
        return VStack(alignment: side, spacing: -size * 0.48) {
            ForEach(Array(text.split(separator: "\n").enumerated()), id: \.offset) { _, line in Text(line) }
        }
        .font(Lettering.font(size))
        .foregroundStyle(ink)
        .fixedSize()
        .accessibilityElement(children: .combine)
    }

    /// Two hand-drawn outlines that never quite agree make a line that swells and thins like a brush.
    private func balloon(radio: Bool) -> some View {
        GeometryReader { space in
            let tail = letter.tail.map {
                CGPoint(x: $0[0] * page.width - space.frame(in: .named("page")).minX,
                        y: $0[1] * page.height - space.frame(in: .named("page")).minY)
            }
            ZStack {
                Balloon(tail: tail, bow: letter.bow ?? 0.18, seed: seed + 5, grow: 2.6, radio: radio).fill(ink).offset(x: 0.8, y: 1.3)
                Balloon(tail: tail, bow: letter.bow ?? 0.18, seed: seed, grow: 0, radio: radio).fill(bone)
            }
        }
    }
}

/// Centres a card on its point, but never lets it leave the page, whatever the text size.
private struct Pinned: Layout {
    let at: UnitPoint

    func sizeThatFits(proposal: ProposedViewSize, subviews: Subviews, cache: inout ()) -> CGSize {
        proposal.replacingUnspecifiedDimensions()
    }

    func placeSubviews(in bounds: CGRect, proposal: ProposedViewSize, subviews: Subviews, cache: inout ()) {
        for card in subviews {
            let half = card.sizeThatFits(.unspecified).width / 2 + 4
            let x = min(max(at.x * bounds.width, half), max(bounds.width - half, half))
            card.place(at: CGPoint(x: bounds.minX + x, y: bounds.minY + at.y * bounds.height), anchor: .center, proposal: .unspecified)
        }
    }
}

/// A caption cut by hand: no two corners are square.
private struct Strip: Shape {
    let seed: Double
    let grow: CGFloat

    func path(in rect: CGRect) -> Path {
        let rect = rect.insetBy(dx: -grow, dy: -grow)
        func slip(_ n: Double) -> CGFloat { 3.5 * (scatter(seed + n) - 0.3) }
        return Path { path in
            path.addLines([
                CGPoint(x: rect.minX - slip(1), y: rect.minY - slip(2)), CGPoint(x: rect.maxX + slip(3), y: rect.minY + slip(4)),
                CGPoint(x: rect.maxX - slip(5), y: rect.maxY + slip(6)), CGPoint(x: rect.minX + slip(7), y: rect.maxY - slip(8)),
            ])
            path.closeSubpath()
        }
    }
}

private struct Balloon: Shape {
    let tail: CGPoint?
    let bow: Double
    let seed: Double
    let grow: CGFloat
    let radio: Bool

    func path(in rect: CGRect) -> Path {
        let body = radio ? jagged(rect) : round(rect)
        guard let tail else { return body }
        let centre = CGPoint(x: rect.midX, y: rect.midY)
        let (dx, dy) = (tail.x - centre.x, tail.y - centre.y)
        let length = max(hypot(dx, dy), 1)
        let along = CGVector(dx: dx / length, dy: dy / length), across = CGVector(dx: -dy / length, dy: dx / length)
        func point(_ far: CGFloat, _ side: CGFloat) -> CGPoint {
            CGPoint(x: centre.x + along.dx * far + across.dx * side, y: centre.y + along.dy * far + across.dy * side)
        }
        let half = 9 + grow, swing = length * bow
        let tip = point(length + grow * 1.6, 0)
        let spike = Path { path in
            path.move(to: point(0, -half - swing * 0.4))
            path.addQuadCurve(to: tip, control: point(length * 0.62, -half * 0.55 + swing))
            path.addQuadCurve(to: point(0, half - swing * 0.4), control: point(length * 0.62, half * 0.55 + swing))
            path.closeSubpath()
        }
        return body.union(spike)
    }

    /// Between an ellipse and a box, with the wobble of a hand.
    private func round(_ rect: CGRect) -> Path {
        contour(steps: 28) { angle, step in
            let c = cos(angle), s = sin(angle)
            let wobble = 1 + 0.035 * sin(angle * 2 + seed) + 0.022 * sin(angle * 3 + seed * 1.7)
            let x = pow(abs(c), 0.72) * (c < 0 ? -1 : 1), y = pow(abs(s), 0.72) * (s < 0 ? -1 : 1)
            return CGPoint(x: rect.midX + (rect.width / 2 * wobble + grow) * x, y: rect.midY + (rect.height / 2 * wobble + grow) * y)
        }
    }

    /// A voice through a bad line.
    private func jagged(_ rect: CGRect) -> Path {
        let teeth = 34
        return Path { path in
            path.addLines((0..<teeth).map { tooth in
                let angle = 2 * .pi * Double(tooth) / Double(teeth)
                let c = cos(angle), s = sin(angle)
                let x = pow(abs(c), 0.5) * (c < 0 ? -1 : 1), y = pow(abs(s), 0.5) * (s < 0 ? -1 : 1)
                let out = (tooth.isMultiple(of: 2) ? 5 + 5 * scatter(Double(tooth) + seed.rounded()) : -1) + grow * 1.2
                return CGPoint(x: rect.midX + (rect.width / 2 + out) * x, y: rect.midY + (rect.height / 2 + out) * y)
            })
            path.closeSubpath()
        }
    }

    private func contour(steps: Int, _ point: (Double, Int) -> CGPoint) -> Path {
        let points = (0..<steps).map { point(2 * .pi * Double($0) / Double(steps), $0) }
        func middle(_ a: CGPoint, _ b: CGPoint) -> CGPoint { CGPoint(x: (a.x + b.x) / 2, y: (a.y + b.y) / 2) }
        return Path { path in
            path.move(to: middle(points[steps - 1], points[0]))
            for step in 0..<steps {
                path.addQuadCurve(to: middle(points[step], points[(step + 1) % steps]), control: points[step])
            }
            path.closeSubpath()
        }
    }
}

// MARK: Sound words

/// A noise drawn into the scene. Its letters are bent to a quad and pushed out of the thing that made them.
struct SoundWord: View {
    let letter: Letter

    var body: some View {
        // A picture, so the page does not redraw some fifty strokes on every frame.
        if let drawn = Self.drawn(letter) {
            Image(decorative: drawn, scale: 1).resizable()
        }
    }

    private static var kept: [String: CGImage] = [:]

    /// Drawn once at the size of the art. The word is ready before its page opens.
    private static func drawn(_ letter: Letter) -> CGImage? {
        let key = "\(letter.text) \(letter.at) \(letter.quad ?? [])"
        if let done = kept[key] { return done }
        let size = CGSize(width: 1280, height: 1920)
        guard let quad = letter.quad, let space = CGColorSpace(name: CGColorSpace.sRGB),
              let context = CGContext(data: nil, width: Int(size.width), height: Int(size.height), bitsPerComponent: 8, bytesPerRow: 0,
                                      space: space, bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue) else { return nil }
        context.concatenate(CGAffineTransform(a: 1, b: 0, c: 0, d: -1, tx: 0, ty: size.height))
        func color(_ red: Double, _ green: Double, _ blue: Double) -> CGColor { CGColor(srgbRed: red, green: green, blue: blue, alpha: 1) }
        let ink = color(0.045, 0.03, 0.03)
        let corners = quad.map { CGPoint(x: $0[0] * size.width, y: $0[1] * size.height) }
        let source = CGPoint(x: letter.at[0] * size.width, y: letter.at[1] * size.height)
        let word = word(letter.text, in: corners)
        let weight = hypot(corners[3].x - corners[0].x, corners[3].y - corners[0].y) * 0.075
        func pulled(_ by: Double) -> CGPath {
            word.applying(CGAffineTransform(translationX: source.x, y: source.y).scaledBy(x: 1 - by, y: 1 - by).translatedBy(x: -source.x, y: -source.y)).cgPath
        }
        context.setLineJoin(.miter)
        context.setMiterLimit(3)
        context.setStrokeColor(ink)
        // The sides of the letters run back to the source: ink first, then hot metal.
        context.setLineWidth(weight * 2)
        for step in stride(from: 0.17, through: 0, by: -0.01) {
            context.addPath(pulled(step))
            context.strokePath()
        }
        for step in stride(from: 0.15, through: 0.02, by: -0.006) {
            context.setFillColor(color(0.75 - step * 2.6, 0.12 - step * 0.5, 0.03))
            context.addPath(pulled(step))
            context.fillPath()
        }
        context.setLineWidth(weight)
        context.addPath(word.cgPath)
        context.strokePath()
        context.addPath(word.cgPath)
        context.clip()
        let reach = corners.map { hypot($0.x - source.x, $0.y - source.y) }.max() ?? 1
        let heat = [color(1, 0.42, 0.08), color(1, 0.72, 0.24), color(0.95, 0.9, 0.8)]
        if let gradient = CGGradient(colorsSpace: space, colors: heat as CFArray, locations: [0, 0.3, 0.62]) {
            context.drawRadialGradient(gradient, startCenter: source, startRadius: 0, endCenter: source, endRadius: reach, options: .drawsAfterEndLocation)
        }
        kept[key] = context.makeImage()
        return kept[key]
    }

    private static func word(_ text: String, in quad: [CGPoint]) -> Path {
        guard let face = Lettering.noise else { return Path() }
        let font = CTFontCreateWithFontDescriptor(face, 200, nil)
        let glyphs = CGMutablePath()
        var pen: CGFloat = 0
        for unit in text.utf16 {
            var unit = unit, glyph = CGGlyph(), advance = CGSize.zero
            guard CTFontGetGlyphsForCharacters(font, &unit, &glyph, 1) else { continue }
            CTFontGetAdvancesForGlyphs(font, .horizontal, &glyph, &advance, 1)
            if let shape = CTFontCreatePathForGlyph(font, glyph, nil) { glyphs.addPath(shape, transform: CGAffineTransform(translationX: pen, y: 0)) }
            pen += advance.width * 1.03
        }
        let box = glyphs.boundingBoxOfPath
        /// Perspective is close enough as a blend of the four corners.
        func bend(_ point: CGPoint) -> CGPoint {
            let u = (point.x - box.minX) / box.width, v = 1 - (point.y - box.minY) / box.height
            let top = CGPoint(x: quad[0].x + (quad[1].x - quad[0].x) * u, y: quad[0].y + (quad[1].y - quad[0].y) * u)
            let low = CGPoint(x: quad[3].x + (quad[2].x - quad[3].x) * u, y: quad[3].y + (quad[2].y - quad[3].y) * u)
            return CGPoint(x: top.x + (low.x - top.x) * v, y: top.y + (low.y - top.y) * v)
        }
        return Path { path in
            glyphs.applyWithBlock { element in
                let points = element.pointee.points
                switch element.pointee.type {
                case .moveToPoint: path.move(to: bend(points[0]))
                case .addLineToPoint: path.addLine(to: bend(points[0]))
                case .addQuadCurveToPoint: path.addQuadCurve(to: bend(points[1]), control: bend(points[0]))
                case .addCurveToPoint: path.addCurve(to: bend(points[2]), control1: bend(points[0]), control2: bend(points[1]))
                case .closeSubpath: path.closeSubpath()
                @unknown default: break
                }
            }
        }
    }
}
