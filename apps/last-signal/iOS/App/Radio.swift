import Foundation
import JavaScriptCore
import Observation

struct Transmission: Decodable {
    struct Turn: Decodable {
        let text: String
        let lines: [String]
    }

    let save: String
    let messages: [Turn]
    let contact: String
    let choices: [String]
    let evidence: [String]
    let ending: String?
    let scene: String?
}

@MainActor @Observable final class Radio {
    private let context = JSContext()
    private let key = "firstContact.v1"
    private(set) var signal: Transmission?
    var failed = false

    init() {
        guard let url = Bundle.main.url(forResource: "Story", withExtension: "js"),
              let code = try? String(contentsOf: url, encoding: .utf8) else { failed = true; return }
        context?.evaluateScript(code)
        #if DEBUG
            if ProcessInfo.processInfo.arguments.contains("-freshStory") { UserDefaults.standard.removeObject(forKey: key) }
        #endif
        send("")
    }

    func send(_ text: String, restart: Bool = false) {
        let saved = restart ? "" : UserDefaults.standard.string(forKey: key) ?? ""
        guard let turn = context?.objectForKeyedSubscript("turn"),!turn.isUndefined else { failed = true; return }
        let receive: @convention(block) (String) -> Void = { [weak self] value in
            guard let self else { return }
            guard let next = try? JSONDecoder().decode(Transmission.self, from: Data(value.utf8)) else { failed = true; return }
            UserDefaults.standard.set(next.save, forKey: key)
            signal = next
        }
        turn.call(withArguments: [saved, text, receive])
        if context?.exception != nil { failed = true }
    }
}
