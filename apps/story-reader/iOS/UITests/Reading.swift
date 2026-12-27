import XCTest

/// Works with any book pack of three pages or more. The touch test needs a page with a touch.
@MainActor final class Reading: XCTestCase {
    private let app = XCUIApplication()

    override func setUp() async throws { continueAfterFailure = false }

    private func open(_ leaf: Int) {
        app.launchArguments = ["-leaf", "\(leaf)"]
        app.launch()
    }

    private func expectPage(_ page: Int) {
        let number = app.buttons["pageNumber"]
        let shown = NSPredicate(format: "label BEGINSWITH %@", "Page \(page) of ")
        wait(for: [expectation(for: shown, evaluatedWith: number)], timeout: 6)
    }

    /// Swipes over the words, where a page always turns.
    private func swipe(from: Double, to: Double) {
        let start = app.coordinate(withNormalizedOffset: CGVector(dx: from, dy: 0.75))
        start.press(forDuration: 0.05, thenDragTo: app.coordinate(withNormalizedOffset: CGVector(dx: to, dy: 0.75)))
    }

    func testSwipesTurnPages() {
        open(0)
        app.buttons["Start reading"].tap()
        expectPage(1)
        swipe(from: 0.9, to: 0.1)
        expectPage(2)
        swipe(from: 0.1, to: 0.9)
        expectPage(1)
    }

    func testPageListJumpsAndBookReopensThere() {
        open(1)
        XCTAssertFalse(app.images["art"].label.isEmpty)
        app.buttons["pageNumber"].tap()
        let third = app.buttons["leaf-3"]
        XCTAssertTrue(third.waitForExistence(timeout: 5))
        if !third.isHittable { app.scrollViews.firstMatch.swipeDown() }
        XCTAssertEqual(third.label, "Page 3")
        third.tap()
        expectPage(3)
        app.terminate()
        app.launchArguments = []
        app.launch()
        expectPage(3)
    }

    func testDragOnTheTouchSpotKeepsThePage() throws {
        open(1)
        let label = app.buttons["pageNumber"].label
        let count = try XCTUnwrap(label.split(separator: " ").last.flatMap { Int($0) })
        let page = try XCTUnwrap((1...count).first { page in
            open(page)
            expectPage(page)
            return app.buttons["touch"].exists
        }, "This book has no touch")
        let spot = app.buttons["touch"]
        spot.coordinate(withNormalizedOffset: CGVector(dx: 0.8, dy: 0.5))
            .press(forDuration: 0.1, thenDragTo: spot.coordinate(withNormalizedOffset: CGVector(dx: -0.8, dy: 0.5)))
        sleep(2)
        expectPage(page)
    }

    func testLastPageLeadsToTheEnding() throws {
        open(1)
        let label = app.buttons["pageNumber"].label
        open(try XCTUnwrap(label.split(separator: " ").last.flatMap { Int($0) }))
        swipe(from: 0.9, to: 0.1)
        app.buttons["Read again"].tap()
        XCTAssertTrue(app.buttons["Start reading"].waitForExistence(timeout: 6))
    }

    /// Words that answer a touch stay long enough to read before the page turns by itself.
    func testTouchLeavesTimeToRead() throws {
        open(1)
        try XCTSkipUnless(app.otherElements["comic"].waitForExistence(timeout: 3), "Not a comic")
        let label = app.buttons["pageNumber"].label
        let count = try XCTUnwrap(label.split(separator: " ").last.flatMap { Int($0) })
        let page = try XCTUnwrap((1...count).first { page in
            open(page)
            expectPage(page)
            return app.buttons["touch"].exists
        }, "This comic opens no page with a touch")
        app.buttons["touch"].press(forDuration: 1)
        sleep(3)
        expectPage(page)
    }

    /// Only a comic pack has panels: taps reveal them, then turn the page.
    func testTapsRevealPanelsThenTurnThePage() throws {
        open(1)
        expectPage(1)
        try XCTSkipUnless(app.otherElements["comic"].waitForExistence(timeout: 3), "Not a comic")
        let edge = app.coordinate(withNormalizedOffset: CGVector(dx: 0.93, dy: 0.5))
        edge.tap()
        XCTAssertTrue(app.images.matching(identifier: "art").element(boundBy: 1).waitForExistence(timeout: 3))
        expectPage(1)
        for _ in 0..<12 where app.buttons["pageNumber"].label.hasPrefix("Page 1 ") {
            edge.tap()
            sleep(2)
        }
        expectPage(2)
        swipe(from: 0.1, to: 0.9)
        expectPage(1)
        XCTAssertGreaterThan(app.images.matching(identifier: "art").count, 1, "A page already read opens complete")
    }
}
