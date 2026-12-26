import SwiftUI

/// The art of one page, moving while the page is open.
struct PageArt: View {
    let page: Page
    let touch: TouchState
    /// When the reader opened the page. Nil keeps the art still.
    let opened: Date?
    /// Drawn into the scene behind its front cutout, so it takes the same camera, light and shake.
    let inked: AnyView?

    @Environment(\.accessibilityReduceMotion) private var reduceMotion
    @Environment(Tilt.self) private var tilt
    @State private var art: UIImage?
    @State private var depth: UIImage?
    @State private var front: UIImage?

    init(page: Page, touch: TouchState, opened: Date?, inked: AnyView? = nil) {
        self.page = page
        self.touch = touch
        self.opened = opened
        self.inked = inked
        // Loaded here because a turning page is drawn before any task runs.
        _art = State(initialValue: UIImage(contentsOfFile: page.artURL.path))
        _depth = State(initialValue: UIImage(contentsOfFile: page.depthURL.path))
        _front = State(initialValue: page.frontURL.flatMap { UIImage(contentsOfFile: $0.path) })
    }

    var body: some View {
        GeometryReader { space in
            TimelineView(.animation(minimumInterval: 1 / 60, paused: opened == nil)) { line in
                let time = opened.map { max(line.date.timeIntervalSince($0), 0) } ?? 0
                let moment = Moment(page: page, time: time, touch: touch)
                ZStack {
                    if let art, let depth {
                        let reach = CGSize(width: 80, height: 80)
                        Image(uiImage: art)
                            .resizable()
                            .layerEffect(shader(moment, space.size, depth), maxSampleOffset: reach)
                        if let inked {
                            // Letters follow the camera, the shake and any glow, but never smear with smoke or dim with a lamp.
                            inked
                                .compositingGroup()
                                .layerEffect(shader(moment, space.size, depth, letters: true), maxSampleOffset: reach)
                            if let front {
                                Image(uiImage: front)
                                    .resizable()
                                    .layerEffect(shader(moment, space.size, depth), maxSampleOffset: reach)
                            }
                        }
                    }
                    if !reduceMotion {
                        ParticleField(moment: moment)
                    }
                }
            }
        }
        .accessibilityElement()
        .accessibilityLabel(page.alt)
        .accessibilityAddTraits(.isImage)
        .accessibilityIdentifier("art")
    }

    private func shader(_ moment: Moment, _ size: CGSize, _ depth: UIImage, letters: Bool = false) -> Shader {
        let view = reduceMotion ? (1.0, 0.0, 0.0) : camera(moment)
        let lean = reduceMotion || letters ? .zero : lean(moment.time)
        return ShaderLibrary.pageArt(
            .float2(size),
            .float(moment.time),
            .float3(view.0, view.1, view.2),
            .float2(lean),
            .image(Image(uiImage: depth)),
            .floatArray(page.effects.filter { !letters || $0.kind == .light && ($0.amount ?? 0) > 0 }.flatMap { floats($0, moment) })
        )
    }

    private func camera(_ moment: Moment) -> (Double, Double, Double) {
        let path = page.camera
        let mix = 0.5 - 0.5 * cos(.pi * moment.time / path.seconds)
        let now = zip(path.from, path.to).map { $0 + ($1 - $0) * mix }
        var shake = CGSize.zero
        for effect in page.effects where effect.kind == .shake {
            let force = moment.level(effect) * (effect.amount ?? 0.01)
            shake.width += force * (2 * noise(moment.time * 24) - 1)
            shake.height += force * (2 * noise(moment.time * 24 + 50) - 1)
        }
        return (now[0], now[1] + shake.width, now[2] * 1.5 + shake.height)
    }

    private func lean(_ time: Double) -> CGPoint {
        let idle = min(time / 2, 1)
        return CGPoint(
            x: page.relief * (tilt.x + 0.5 * idle * sin(time * 0.55)),
            y: page.relief * (tilt.y + 0.3 * idle * sin(time * 0.4))
        )
    }

    /// Kind, centre, size, rotation, feather, box, far, near, then five values for the kind.
    private func floats(_ effect: Effect, _ moment: Moment) -> [Float] {
        let code: Double
        switch effect.kind {
        case .move: code = 0
        case .turn: code = 1
        case .scale: code = 2
        case .flow: code = 3
        case .light: code = 4
        case .ripple: code = 5
        case .shake: return []
        }
        // Reduce Motion keeps slow changes of light and drops everything that moves or flickers.
        if reduceMotion, effect.kind != .light || ![.grow, .steady].contains(effect.motion) { return [] }
        let level = moment.level(effect)
        if level == 0 { return [] }

        let at = effect.at ?? [0.5, 0.5], size = effect.size ?? [1, 1]
        let angle = (effect.angle ?? 0) * .pi / 180
        let move = effect.move ?? [0, 0], amount = effect.amount ?? 0
        var values: [Double]
        switch effect.kind {
        case .turn:
            let pivot = effect.pivot ?? at
            values = [amount * .pi / 180 * level, pivot[0], pivot[1] * 1.5, 0, 0]
        case .scale:
            values = [amount * level, 0, 0, 0, 0]
        case .light:
            values = [amount * level] + (effect.color ?? [0, 0, 0]).map { $0 * level } + [0]
        case .ripple:
            values = [move[0] * level, move[1] * 1.5 * level, 2 * .pi / (effect.period ?? 1), 0, 0]
        default:
            values = [move[0] * level, move[1] * 1.5 * level, 0, 0, 0]
        }
        values = [
            code, at[0], at[1] * 1.5, size[0], size[1] * 1.5, cos(angle), sin(angle),
            effect.feather ?? 0.5, effect.box == true ? 1 : 0, effect.far ?? 2, effect.near ?? -1,
        ] + values
        return values.map(Float.init)
    }
}
