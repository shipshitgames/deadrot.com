import XCTest

final class RunUITests: XCTestCase {
  @MainActor
  func testLandscapeRun() throws {
    let app = XCUIApplication()
    XCUIDevice.shared.orientation = .landscapeLeft
    app.launch()
    XCTAssertTrue(app.wait(for: .runningForeground, timeout: 15))
    let view = app.otherElements["Ashgate"]
    XCTAssertTrue(view.waitForExistence(timeout: 10))
    XCTAssertGreaterThan(app.frame.width, app.frame.height)
    func point(_ x: CGFloat, _ y: CGFloat) -> XCUICoordinate {
      app.coordinate(withNormalizedOffset: CGVector(dx: x, dy: y))
    }
    func expectPhase(_ state: String) {
      let check = XCTNSPredicateExpectation(
        predicate: NSPredicate(format: "value == %@", state), object: view)
      XCTAssertEqual(XCTWaiter.wait(for: [check], timeout: 8), .completed, state)
    }
    func capture(_ name: String) {
      let art = XCTAttachment(screenshot: XCUIScreen.main.screenshot())
      art.name = name
      art.lifetime = .keepAlways
      add(art)
    }
    expectPhase("Ready")
    capture("Title")
    point(0.21, 0.77).tap()
    expectPhase("Running")
    point(0.72, 0.5).press(forDuration: 0.05, thenDragTo: point(0.66, 0.5))
    capture("Ashgate")
    point(0.9, 0.09).tap()
    expectPhase("Paused")
    point(0.21, 0.77).tap()
    expectPhase("Running")
    point(0.87, 0.77).tap()
    expectPhase("Draft")
    capture("Upgrade")
    point(0.21, 0.53).tap()
    expectPhase("Running")
    XCUIDevice.shared.press(.home)
    app.activate()
    expectPhase("Paused")
  }
}
