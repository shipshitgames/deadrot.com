import Foundation
import Observation

/// What the reader has done with a page's touch moment, in page time.
@Observable @MainActor
final class TouchState {
    var used = false
    var progress = 0.0
    var pressedAt: Double?
    var releasedAt: Double?
    var doneAt: Double?

    /// Seconds a drag takes to finish after the reader lets go early.
    static let followThrough = 0.3

    /// Completes the touch without a finger.
    func perform(_ touch: Touch, at now: Double) {
        used = true
        progress = 1
        pressedAt = now
        releasedAt = touch.kind == .hold ? now + 2 : now
        doneAt = now
        touch.haptic?.play()
    }

    func pull(at time: Double) -> Double {
        guard let releasedAt else { return progress }
        return progress + (1 - progress) * smooth((time - releasedAt) / Self.followThrough)
    }
}

@MainActor
struct Moment {
    let page: Page
    let time: Double
    let touch: TouchState

    /// Seconds since a trigger fired, or nil while it waits.
    func elapsed(_ start: Trigger) -> Double? {
        let delay = start.delay ?? 0
        let began: Double?
        switch start.on {
        case nil:
            began = page.readingTime(to: start.cue)
        case .touch where touch.used:
            began = page.touch?.kind == .tap ? touch.doneAt : touch.pressedAt
        case .done where touch.used:
            began = touch.doneAt
        default:
            // Nobody touched it: the story moves on by itself. A comic panel has no cue and waits.
            began = start.cue.map { page.readingTime(to: $0) }
        }
        guard let began, time >= began + delay else { return nil }
        return time - began - delay
    }

    /// Current strength of an effect: 0 is the art as drawn.
    func level(_ effect: Effect) -> Double {
        let raw = strength(effect)
        return effect.reverse == true ? 1 - raw : raw
    }

    private func strength(_ effect: Effect) -> Double {
        if effect.start.on == .touch, touch.used, page.touch?.kind == .drag, effect.motion == .grow {
            return touch.pull(at: time)
        }
        guard let t = elapsed(effect.start) else { return 0 }
        return wave(effect, t) * window(effect, t)
    }

    private func wave(_ effect: Effect, _ t: Double) -> Double {
        let period = effect.period ?? 1
        let rampUp = smooth(t / (effect.seconds ?? 1))
        switch effect.motion {
        case .steady, .grow: return rampUp
        case .settle: return 1 - exp(-2.5 * t) * cos(9 * t)
        case .sway: return rampUp * sin(2 * .pi * t / period)
        case .pulse: return 0.5 - 0.5 * cos(2 * .pi * t / period)
        case .flicker: return rampUp * (0.6 * noise(t * 7) + 0.4 * noise(t * 19 + 40))
        case .shiver: return rampUp * (2 * noise(t * 14 + (effect.at?.first ?? 0) * 90) - 1)
        case .flash:
            let local = effect.period == nil ? t : t.truncatingRemainder(dividingBy: period)
            let fade = effect.seconds ?? 0.6
            return min(local / 0.04, 1) * exp(-3 * local / fade)
        case .ticks:
            let whole = (t / period).rounded(.down)
            let snap = 1 - pow(1 - min((t - whole * period) / 0.12, 1), 3)
            return min(whole + snap, Double(effect.count ?? .max))
        }
    }

    private func window(_ effect: Effect, _ t: Double) -> Double {
        var open = 1.0
        if let lasts = effect.lasts { open *= 1 - smooth((t - lasts) / 0.3) }
        if let until = effect.until {
            open *= 1 - smooth((time - page.readingTime(to: until)) / 0.25)
        }
        if effect.start.on == .touch, page.touch?.kind == .hold, let released = touch.releasedAt {
            open *= 1 - smooth((time - released) / 0.35)
        }
        return open
    }
}

func smooth(_ x: Double) -> Double {
    let x = min(max(x, 0), 1)
    return x * x * (3 - 2 * x)
}

/// Repeatable value in 0..<1 for a whole number.
func scatter(_ n: Double) -> Double {
    let x = sin(n * 127.1 + 11.7) * 43758.5453
    return x - x.rounded(.down)
}

func noise(_ t: Double) -> Double {
    let whole = t.rounded(.down)
    let mix = smooth(t - whole)
    return scatter(whole) * (1 - mix) + scatter(whole + 1) * mix
}
