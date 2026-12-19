import SwiftUI

/// Ash, dust, embers, shells and debris. Every position comes from the page time, so nothing is stored.
struct ParticleField: View {
    let moment: Moment

    var body: some View {
        Canvas { context, size in
            for (index, group) in moment.page.particles.enumerated() {
                guard let elapsed = moment.elapsed(group.start) else { continue }
                var strength = min(elapsed / 1.2, 1)
                if let lasts = group.lasts { strength *= 1 - smooth((elapsed - lasts) / 1.2) }
                if group.start.on == .touch, let released = moment.touch.releasedAt {
                    strength *= 1 - smooth((moment.time - released) / 0.6)
                }
                guard strength > 0 else { continue }
                for number in 0..<group.count {
                    draw(group, seed: Double(number + index * 100), elapsed, strength, context, size)
                }
            }
        }
        .allowsHitTesting(false)
    }

    private func draw(
        _ group: Particles, seed: Double, _ time: Double, _ strength: Double,
        _ context: GraphicsContext, _ size: CGSize
    ) {
        if group.look == .brass || group.look == .debris {
            return toss(group, seed: seed, time, strength, context, size)
        }
        let x0 = scatter(seed), y0 = scatter(seed + 0.31), pace = 0.6 + 0.8 * scatter(seed + 0.57)
        let wander = 0.02 * sin(time * (0.5 + pace) + seed * 3)
        let x = wrap(x0 + (group.drift[0] * pace * time + wander) / group.area[2])
        let y = wrap(y0 + group.drift[1] * pace * time / group.area[3])
        // Fade at the rim of the area so nothing pops in or out.
        let rim = smooth(min(x, 1 - x) * 6) * smooth(min(y, 1 - y) * 6)
        let grain = 0.5 + scatter(seed + 0.83)
        let at = CGPoint(
            x: (group.area[0] + x * group.area[2]) * size.width,
            y: (group.area[1] + y * group.area[3]) * size.height
        )
        let radius: Double, color: Color, alpha: Double
        switch group.look {
        case .dust: (radius, color, alpha) = (1.1 * grain, Color(red: 1, green: 0.72, blue: 0.45), 0.35)
        case .ash: (radius, color, alpha) = (1.3 * grain, Color(red: 0.75, green: 0.62, blue: 0.55), 0.6)
        default:
            let flicker = 0.55 + 0.45 * noise(time * 9 + seed * 7)
            (radius, color, alpha) = (1.5 * grain, Color(red: 1, green: 0.5, blue: 0.12), flicker)
            let halo = CGRect(x: at.x - radius * 3, y: at.y - radius * 3, width: radius * 6, height: radius * 6)
            context.fill(Path(ellipseIn: halo), with: .color(color.opacity(0.16 * alpha * rim * strength)))
        }
        let dot = CGRect(x: at.x - radius, y: at.y - radius, width: radius * 2, height: radius * 2)
        context.fill(Path(ellipseIn: dot), with: .color(color.opacity(alpha * rim * strength)))
    }

    /// Thrown pieces that fall and spin.
    private func toss(
        _ group: Particles, seed: Double, _ time: Double, _ strength: Double,
        _ context: GraphicsContext, _ size: CGSize
    ) {
        let life = 1.3
        let local = time - life * scatter(seed)
        guard local > 0 else { return }
        let round = (local / life).rounded(.down), t = local - round * life
        let a = scatter(seed + round * 17), b = scatter(seed + round * 29 + 0.4)
        let x = group.area[0] + a * group.area[2] + group.drift[0] * (0.6 + b) * t
        let y = group.area[1] + b * group.area[3] + group.drift[1] * (0.7 + a) * t + 0.42 * t * t
        var piece = context
        piece.translateBy(x: x * size.width, y: y * size.height)
        piece.rotate(by: .radians(a * 6 + t * (6 + 8 * b)))
        piece.opacity = strength * (1 - smooth((t - life + 0.3) / 0.3))
        if group.look == .brass {
            let shell = CGRect(x: -11, y: -3.5, width: 22, height: 7)
            piece.fill(
                Path(roundedRect: shell, cornerRadius: 1.5),
                with: .linearGradient(
                    Gradient(colors: [Color(red: 1, green: 0.78, blue: 0.3), Color(red: 0.5, green: 0.22, blue: 0.04)]),
                    startPoint: CGPoint(x: 0, y: -3.5), endPoint: CGPoint(x: 0, y: 3.5)
                )
            )
        } else {
            let edge = 1.5 + 2.5 * b
            piece.fill(Path(CGRect(x: -edge, y: -edge / 2, width: edge * 2, height: edge)), with: .color(Color(red: 0.55, green: 0.27, blue: 0.15)))
        }
    }

    private func wrap(_ x: Double) -> Double { x - x.rounded(.down) }
}
