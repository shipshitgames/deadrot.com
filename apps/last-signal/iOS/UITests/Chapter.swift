import XCTest

final class Chapter: XCTestCase {
    @MainActor func testEscapeAndResume() {
        let app = XCUIApplication()
        app.launchArguments = ["-freshStory"]
        app.launch()
        func choose(_ label: String) {
            let button = app.buttons[label]
            XCTAssertTrue(button.waitForExistence(timeout: 5), label)
            if !button.isHittable { app.scrollViews.element(boundBy: 1).swipeUp() }
            button.tap()
        }
        let input = app.textFields.firstMatch
        XCTAssertTrue(input.waitForExistence(timeout: 5))
        input.tap()
        input.typeText("hello")
        app.buttons["transmit"].tap()
        choose("I promise I’ll help find Eli.")
        choose("Get down. Keep quiet.")
        choose("Search the ambulance.")
        app.terminate()
        app.launchArguments = []
        app.launch()
        choose("Evidence")
        XCTAssertTrue(app.staticTexts["Jack"].waitForExistence(timeout: 4))
        choose("Done")
        choose("Open the drain with the jack.")
        choose("What did I promise you?")
        choose("Release the gate.")
        XCTAssertTrue(app.staticTexts["Clear signal"].waitForExistence(timeout: 4))
        choose("Play again")
        choose("Where are you?")
        choose("Run for the stairs!")
        choose("Cut the power.")
        choose("Use the stairwell.")
        choose("Seal the gate. Stay with me.")
        XCTAssertTrue(app.staticTexts["Contained"].waitForExistence(timeout: 4))
    }
}
