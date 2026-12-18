import SwiftUI

@main struct LastSignal: App {
    var body: some Scene { WindowGroup { Channel().preferredColorScheme(.dark).tint(.orange) }}
}

struct Channel: View {
    @State private var radio = Radio()
    @State private var draft = ""
    @State private var notes = false
    @State private var restart = false
    @FocusState private var typing: Bool
    var body: some View {
        NavigationStack {
            VStack(spacing: 0) {
                if let signal = radio.signal {
                    header(signal)
                    Divider()
                    ScrollViewReader { proxy in
                        ScrollView {
                            LazyVStack(alignment: .leading, spacing: 9) {
                                ForEach(signal.messages.indices, id: \.self) { i in
                                    let turn = signal.messages[i]
                                    if !turn.text.isEmpty { bubble(turn.text, outgoing: true) }
                                    ForEach(turn.lines.indices, id: \.self) { j in bubble(turn.lines[j], outgoing: false) }
                                }
                                if let ending = signal.ending {
                                    Text(ending).font(.title.bold()).foregroundStyle(.orange).padding(.top)
                                    Text("END OF CHAPTER 01").font(.caption.monospaced())
                                }
                                Color.clear.frame(height: 1).id("tail")
                            }.padding()
                        }.scrollDismissesKeyboard(.interactively)
                            .defaultScrollAnchor(.bottom, for: .initialOffset)
                            .onChange(of: signal.messages.count) { proxy.scrollTo("tail", anchor: .bottom) }
                    }
                    controls(signal)
                }
            }.background(Color(white: 0.055))
                .navigationTitle("LAST SIGNAL").navigationBarTitleDisplayMode(.inline)
                .toolbar {
                    ToolbarItem(placement: .topBarLeading) { Text("01").font(.caption.monospaced()).foregroundStyle(.orange) }
                    ToolbarItem(placement: .topBarTrailing) { Button("Evidence", systemImage: "folder", action: { notes = true }) }
                }
                .sheet(isPresented: $notes) {
                    NavigationStack {
                        List {
                            Section("First contact") {
                                if radio.signal?.evidence.isEmpty == true { Text("No evidence collected yet.") }
                                ForEach(radio.signal?.evidence ?? [], id: \.self) { item in Label(item, systemImage: "paperclip") }
                            }
                            Button("Restart chapter", role: .destructive) { restart = true }
                                .confirmationDialog("Erase this conversation?", isPresented: $restart, titleVisibility: .visible) {
                                    Button("Start over", role: .destructive) { notes = false; reset() }
                                }
                        }.navigationTitle("Evidence").toolbar { Button("Done") { notes = false }}
                    }.presentationDetents([.medium, .large])
                }
                .alert("Transmission unavailable", isPresented: $radio.failed) {
                    Button("Retry") { radio.send("") }
                    Button("Restart chapter", role: .destructive) { reset() }
                }
        }
    }

    func reset() { draft = ""; radio.send("", restart: true) }
    func header(_ s: Transmission) -> some View {
        HStack(spacing: 14) {
            Image(systemName: "waveform").font(.title).foregroundStyle(.orange)
            VStack(alignment: .leading) {
                Text(s.contact).font(.title2.bold())
                Text(s.ending != nil ? "OFFLINE" : s.scene != nil ? "QUARANTINE GATE" : "FIRST CONTACT").font(.caption.monospaced()).tracking(1.6)
            }
            Spacer()
            Image(systemName: s.ending == nil ? "antenna.radiowaves.left.and.right" : "antenna.radiowaves.left.and.right.slash")
        }.padding().background(LinearGradient(colors: [.orange.opacity(0.17), .clear], startPoint: .leading, endPoint: .trailing))
    }

    func bubble(_ text: String, outgoing: Bool) -> some View {
        Text(text).padding(12).background(outgoing ? Color.orange.opacity(0.24) : Color(white: 0.135), in: RoundedRectangle(cornerRadius: 16))
            .padding(outgoing ? .leading : .trailing, 38)
            .frame(maxWidth: .infinity, alignment: outgoing ? .trailing : .leading)
            .accessibilityLabel((outgoing ? "You: " : "Incoming: ") + text)
    }

    @ViewBuilder func controls(_ s: Transmission) -> some View {
        if s.ending != nil { Button("Play again") { reset() }.buttonStyle(.borderedProminent).padding() }
        else {
            VStack(spacing: 10) {
                ScrollView {
                    VStack(spacing: 4) {
                        ForEach(s.choices, id: \.self) { choice in
                            Button { submit(choice) } label: {
                                HStack { Text(choice).multilineTextAlignment(.leading); Spacer(); Image(systemName: "arrow.up.right").font(.caption) }
                                    .padding(.horizontal, 12).frame(minHeight: 44).background(.orange.opacity(0.09), in: RoundedRectangle(cornerRadius: 12))
                            }.accessibilityLabel(choice)
                        }
                    }
                }.scrollBounceBehavior(.basedOnSize).frame(maxHeight: typing ? 54 : min(CGFloat(s.choices.count) * 49, 154))
                HStack {
                    TextField("Send a transmission", text: $draft).focused($typing).submitLabel(.send).onSubmit { submit(draft) }.padding(12).background(.thinMaterial, in: Capsule())
                    Button("Send", systemImage: "arrow.up.circle.fill") { submit(draft) }.accessibilityIdentifier("transmit").labelStyle(.iconOnly).font(.largeTitle).disabled(draft.isEmpty || draft.utf16.count > 500)
                }
            }.padding(12).background(.ultraThinMaterial)
        }
    }

    func submit(_ text: String) {
        let clean = text.trimmingCharacters(in: .whitespacesAndNewlines)
        guard !clean.isEmpty, clean.utf16.count <= 500 else { return }
        typing = false; draft = ""; radio.send(clean)
    }
}
