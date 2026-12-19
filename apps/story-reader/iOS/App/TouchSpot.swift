import SwiftUI

extension Touch {
    func rect(in size: CGSize) -> CGRect {
        CGRect(x: area[0] * size.width, y: area[1] * size.height,
               width: area[2] * size.width, height: area[3] * size.height)
    }
}

/// The part of the art the reader can tap, hold or drag. It takes the touch at once,
/// so a page never turns by accident there; everywhere else swipes turn the page.
struct TouchSpot: View {
    let touch: Touch
    let state: TouchState
    let opened: Date?

    var body: some View {
        GeometryReader { space in
            let rect = touch.rect(in: space.size)
            SpotSurface(touch: touch, state: state, opened: opened, artWidth: space.size.width)
                .overlay { if !state.used { SpotHint(text: touch.hint) } }
                .frame(width: rect.width, height: rect.height)
                .offset(x: rect.minX, y: rect.minY)
        }
    }
}

private struct SpotHint: View {
    let text: String
    @Environment(\.accessibilityReduceMotion) private var reduceMotion
    @State private var wide = false

    var body: some View {
        ZStack {
            Circle()
                .stroke(.white.opacity(0.75), lineWidth: 1.5)
                .frame(width: 46, height: 46)
                .scaleEffect(wide ? 1.15 : 0.85)
            Text(text)
                .font(.footnote.weight(.medium))
                .padding(.horizontal, 10)
                .padding(.vertical, 5)
                .background(.black.opacity(0.7), in: .capsule)
                .fixedSize()
                .offset(y: 44)
        }
        .foregroundStyle(.white)
        .allowsHitTesting(false)
        .accessibilityHidden(true)
        .onAppear {
            guard !reduceMotion else { return }
            withAnimation(.easeInOut(duration: 1.1).repeatForever()) { wide = true }
        }
    }
}

private struct SpotSurface: UIViewRepresentable {
    let touch: Touch
    let state: TouchState
    let opened: Date?
    let artWidth: CGFloat

    func makeUIView(context: Context) -> SpotView { SpotView() }

    func updateUIView(_ view: SpotView, context: Context) {
        view.touch = touch
        view.state = state
        view.opened = opened
        view.artWidth = artWidth
        view.accessibilityLabel = touch.hint
    }
}

private final class SpotView: UIView {
    var touch: Touch?
    var state: TouchState?
    var opened: Date?
    var artWidth: CGFloat = 1
    private var origin = CGPoint.zero
    private var progressAtStart = 0.0

    init() {
        super.init(frame: .zero)
        isAccessibilityElement = true
        accessibilityTraits = .button
        accessibilityIdentifier = "touch"
        let press = UILongPressGestureRecognizer(target: self, action: #selector(pressed))
        press.minimumPressDuration = 0
        press.allowableMovement = .greatestFiniteMagnitude
        addGestureRecognizer(press)
    }

    required init?(coder: NSCoder) { fatalError("init(coder:) is not used") }

    private var now: Double? { opened.map { Date.now.timeIntervalSince($0) } }

    @objc private func pressed(_ press: UILongPressGestureRecognizer) {
        guard let touch, let state, let now else { return }
        // A finished pull stays pulled.
        if touch.kind == .drag, press.state == .began, state.doneAt != nil { return }
        let point = press.location(in: window)
        switch press.state {
        case .began:
            origin = point
            progressAtStart = state.progress
            state.used = true
            state.pressedAt = now
            state.releasedAt = nil
            if touch.kind != .drag { finish(touch, state, now) }
        case .changed where touch.kind == .drag && state.doneAt == nil:
            let goal = touch.drag ?? [0, 0.15]
            let (dx, dy) = (goal[0] * artWidth, goal[1] * artWidth * 1.5)
            let along = ((point.x - origin.x) * dx + (point.y - origin.y) * dy) / (dx * dx + dy * dy)
            state.progress = min(max(progressAtStart + along, 0), 1)
            if state.progress == 1 { finish(touch, state, now) }
        case .ended, .cancelled, .failed:
            guard touch.kind != .drag || state.doneAt == nil else { return }
            state.releasedAt = now
            // Let go early and the pull finishes by itself, so a page never gets stuck.
            if state.doneAt == nil { finish(touch, state, now + TouchState.followThrough) }
        default:
            break
        }
    }

    private func finish(_ touch: Touch, _ state: TouchState, _ now: Double) {
        state.doneAt = now
        touch.haptic?.play()
    }

    override func accessibilityActivate() -> Bool {
        guard let touch, let state, let now else { return false }
        state.used = true
        state.progress = 1
        state.pressedAt = now
        state.releasedAt = touch.kind == .hold ? now + 2 : now
        finish(touch, state, now)
        return true
    }
}

extension Haptic {
    @MainActor func play() {
        UIImpactFeedbackGenerator(style: self == .heavy ? .heavy : .light).impactOccurred()
    }
}
