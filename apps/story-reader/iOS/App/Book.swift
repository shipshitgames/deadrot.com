import CoreGraphics
import Foundation

/// A book pack: `book.json` next to `art/page-NN.jpg` and `depth/page-NN.png`.
/// Every position and size is a fraction of the art, measured from its top left.
struct Book: Decodable {
    let title: String
    let subtitle: String
    let closing: String
    let cover: Page
    let pages: [Page]

    static let folder = Bundle.main.bundleURL.appending(path: "Book")

    static func load() throws -> Book {
        try JSONDecoder().decode(Book.self, from: Data(contentsOf: folder.appending(path: "book.json")))
    }
}

struct Page: Decodable {
    /// Number of the art and depth files, so the cover can reuse a page.
    let art: Int
    let text: [String]
    let alt: String
    let camera: Camera
    /// How far near and far parts of the art slide apart, as a fraction of its width.
    let relief: Double
    let effects: [Effect]
    let particles: [Particles]
    let touch: Touch?
    /// A comic page. Its own art is then only the picture in the page list.
    let panels: [Panel]?
    /// The pack has a cutout of what stands in front, so a sound word can pass behind it.
    let front: Bool?

    var artURL: URL { file("art", "jpg") }
    var depthURL: URL { file("depth", "png") }
    var frontURL: URL? { front == true ? file("front", "png") : nil }

    private func file(_ folder: String, _ type: String) -> URL {
        Book.folder.appending(path: "\(folder)/page-\(String(format: "%02d", art)).\(type)")
    }

    /// Seconds a reader needs to reach a phrase in this page's text.
    func readingTime(to phrase: String?) -> Double {
        guard let phrase else { return 0 }
        let story = text.joined(separator: " ")
        guard let found = story.range(of: phrase) else { return 0 }
        let wordsPerSecond = 4.0
        return Double(story[..<found.lowerBound].split(separator: " ").count) / wordsPerSecond
    }
}

/// One comic panel. Positions are fractions of the comic page; a tap reveals the next panel.
struct Panel: Decodable {
    /// Top left, top right, bottom right, bottom left.
    let corners: [[Double]]
    /// Left, top and width of the part of the art shown, as fractions of the art.
    let focus: [Double]
    let shot: Page
    let letters: [Letter]
}

struct Letter: Decodable {
    enum Kind: String, Decodable {
        case caption, speech, radio, sound
    }

    let kind: Kind
    let text: String
    /// Centre on the comic page, or for a sound word its source in the art: a muzzle, a lever.
    let at: [Double]
    let width: Double?
    /// The speaker's mouth.
    let tail: [Double]?
    /// Sideways bow of the tail, as a fraction of its length.
    let bow: Double?
    /// Callsign on a radio card.
    let from: String?
    let start: Trigger
    /// Where a sound word stands in the art: top left, top right, bottom right, bottom left.
    let quad: [[Double]]?
}

struct Camera: Decodable {
    /// Zoom, then the offset of the view across and down.
    let from: [Double]
    let to: [Double]
    let seconds: Double
}

struct Trigger: Decodable {
    enum Source: String, Decodable {
        /// Follows the reader's finger.
        case touch
        /// Starts once the reader has finished the touch.
        case done
    }

    let on: Source?
    let cue: String?
    let delay: Double?
}

struct Effect: Decodable {
    enum Kind: String, Decodable {
        case move, turn, scale, flow, light, ripple, shake
    }

    enum Motion: String, Decodable {
        case steady, grow, settle, sway, pulse, flicker, shiver, flash, ticks
    }

    let kind: Kind
    let motion: Motion
    let start: Trigger
    let at: [Double]?
    let size: [Double]?
    let angle: Double?
    let feather: Double?
    let box: Bool?
    /// Keep the effect behind (`far`) or in front of (`near`) this depth.
    let far: Double?
    let near: Double?
    /// Distance for `move` and `ripple`, speed per second for `flow`.
    let move: [Double]?
    let pivot: [Double]?
    let amount: Double?
    let color: [Double]?
    let seconds: Double?
    let period: Double?
    let count: Int?
    /// Stops the effect after this many seconds, or at this phrase.
    let lasts: Double?
    let until: String?
    /// Begins in the changed state and returns to the drawn one.
    let reverse: Bool?
    let haptic: Haptic?
}

enum Haptic: String, Decodable {
    case light, heavy
}

struct Particles: Decodable {
    enum Look: String, Decodable {
        case ash, dust, ember, brass, debris
    }

    let look: Look
    let start: Trigger
    let area: [Double]
    let drift: [Double]
    let count: Int
    let lasts: Double?
}

struct Touch: Decodable {
    enum Kind: String, Decodable {
        case tap, hold, drag
    }

    let kind: Kind
    let area: [Double]
    let hint: String
    /// Drag vector that completes the touch.
    let drag: [Double]?
    let haptic: Haptic?
}
