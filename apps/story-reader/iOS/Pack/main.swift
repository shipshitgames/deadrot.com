import Foundation
import ImageIO

// Compile with the reader's actual decoder. Only referenced images enter the app.
let source = URL(fileURLWithPath: CommandLine.arguments[1])
let output = URL(fileURLWithPath: CommandLine.arguments[2])
let files = FileManager.default

func require(_ condition: Bool, _ message: String) throws {
    if !condition { throw NSError(domain: "Book", code: 1, userInfo: [NSLocalizedDescriptionKey: message]) }
}

func check(_ page: Page, leaf: Int) throws {
    let label = leaf == 0 ? "Cover" : "Page \(leaf)"
    func rectangle(_ values: [Double]) -> Bool {
        values.count == 4 && values[2] > 0 && values[3] > 0
    }
    let camera = page.camera
    try require(camera.seconds > 0 && [camera.from, camera.to].allSatisfy { $0.count == 3 && $0[0] > 0 },
                "\(label) needs a positive duration and two camera triples")
    try require(!page.alt.isEmpty, "\(label) needs an image description")
    if let touch = page.touch {
        let drag = touch.drag ?? [0, 0.15]
        try require(rectangle(touch.area) && drag.count == 2 && drag != [0, 0] && !touch.hint.isEmpty,
                    "\(label) has an invalid touch target")
    }
    for (index, effect) in page.effects.enumerated() {
        let vectors = [effect.at, effect.size, effect.move, effect.pivot].compactMap { $0 }
        try require(vectors.allSatisfy { $0.count == 2 } && (effect.color?.count ?? 3) == 3
                    && (effect.size ?? [1, 1]).allSatisfy { $0 > 0 } && (effect.seconds ?? 1) > 0 && (effect.period ?? 1) > 0,
                    "\(label) has invalid vectors or timing in effect \(index + 1)")
    }
    for group in page.particles {
        try require(rectangle(group.area) && group.drift.count == 2 && group.count >= 0,
                    "\(label) has invalid particles")
    }
    let story = page.text.joined(separator: " ")
    let triggers = page.effects.map(\.start) + page.particles.map(\.start)
    for cue in triggers.compactMap(\.cue) + page.effects.compactMap(\.until) {
        try require(story.contains(cue), "\(label) has a timing cue missing from its text")
    }
}

func copyImage(_ path: String) throws -> CGSize {
    let data = try Data(contentsOf: source.appending(path: path))
    guard let image = CGImageSourceCreateWithData(data as CFData, nil),
          let frame = CGImageSourceCreateImageAtIndex(image, 0, nil),
          CGImageSourceGetStatusAtIndex(image, 0) == .statusComplete else {
        throw NSError(domain: "Book", code: 1, userInfo: [NSLocalizedDescriptionKey: "Cannot decode \(path)"])
    }
    try data.write(to: output.appending(path: path))
    return CGSize(width: frame.width, height: frame.height)
}

do {
    let data = try Data(contentsOf: source.appending(path: "book.json"))
    let book = try JSONDecoder().decode(Book.self, from: data)
    try require(!book.pages.isEmpty, "A book needs at least one story page")
    for folder in ["art", "depth"] {
        try files.createDirectory(at: output.appending(path: folder), withIntermediateDirectories: true)
    }
    var copied = Set<Int>()
    for (leaf, page) in ([book.cover] + book.pages).enumerated() {
        try check(page, leaf: leaf)
        guard copied.insert(page.art).inserted else { continue }
        let art = try copyImage("art/" + page.artURL.lastPathComponent)
        let depth = try copyImage("depth/" + page.depthURL.lastPathComponent)
        try require(art.width * 3 == art.height * 2 && depth.width * 3 == depth.height * 2, "Expected 2:3 art and depth for image \(page.art)")
    }
    try data.write(to: output.appending(path: "book.json"))
    print("Validated \(book.pages.count) pages and \(copied.count) image pairs")
} catch {
    let message = error is DecodingError ? String(describing: error) : error.localizedDescription
    FileHandle.standardError.write(Data("Book preparation failed. \(message)\n".utf8))
    exit(1)
}
