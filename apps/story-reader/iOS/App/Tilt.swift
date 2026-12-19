import CoreMotion
import Observation

/// How far the phone leans from the way the reader usually holds it, -1...1.
@Observable @MainActor
final class Tilt {
    private(set) var x = 0.0
    private(set) var y = 0.0
    private let motion = CMMotionManager()
    private var rest: (x: Double, y: Double)?

    func start() {
        guard motion.isDeviceMotionAvailable, !motion.isDeviceMotionActive else { return }
        motion.deviceMotionUpdateInterval = 1 / 60
        motion.startDeviceMotionUpdates(to: .main) { [weak self] data, _ in
            guard let gravity = data?.gravity else { return }
            let (gx, gy) = (gravity.x, gravity.y)
            MainActor.assumeIsolated { self?.follow(gx, gy) }
        }
    }

    func stop() {
        motion.stopDeviceMotionUpdates()
        rest = nil
    }

    private func follow(_ gx: Double, _ gy: Double) {
        var rest = rest ?? (gx, gy)
        // The resting position catches up slowly, so any comfortable grip becomes level.
        rest.x += (gx - rest.x) * 0.01
        rest.y += (gy - rest.y) * 0.01
        self.rest = rest
        x += (min(max((gx - rest.x) * 3, -1), 1) - x) * 0.12
        y += (min(max((gy - rest.y) * 3, -1), 1) - y) * 0.12
    }
}
