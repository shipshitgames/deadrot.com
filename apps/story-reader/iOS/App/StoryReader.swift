import SwiftUI

@main
struct StoryReaderApp: App {
    private let reader = Result { Reader(book: try Book.load()) }

    var body: some Scene {
        WindowGroup {
            switch reader {
            case .success(let reader): ReaderView(reader: reader)
            case .failure(let error): ContentUnavailableView("This book can’t be opened", systemImage: "book.closed", description: Text(error.localizedDescription))
            }
        }
    }
}

/// The open book. Leaf 0 is the cover, then one leaf per page, then the ending.
@Observable @MainActor
final class Reader {
    let book: Book
    let tilt = Tilt()
    private(set) var leaf: Int
    var isAwake = true
    /// Comic pages read to their last panel. They open complete when the reader comes back.
    @ObservationIgnored var finished = Set<Int>()

    var lastLeaf: Int { book.pages.count + 1 }

    init(book: Book) {
        self.book = book
        leaf = min(max(UserDefaults.standard.integer(forKey: "leaf"), 0), book.pages.count + 1)
    }

    func open(_ leaf: Int) {
        let leaf = min(max(leaf, 0), lastLeaf)
        guard leaf != self.leaf else { return }
        self.leaf = leaf
        UserDefaults.standard.set(leaf, forKey: "leaf")
    }
}

struct ReaderView: View {
    let reader: Reader
    @Environment(\.scenePhase) private var phase
    @Environment(\.accessibilityReduceMotion) private var reduceMotion
    @State private var showsPages = false

    var body: some View {
        ZStack(alignment: .bottom) {
            Color.black
            if reduceMotion {
                StillPages(reader: reader)
            } else {
                PageCurl(reader: reader, leaf: reader.leaf)
            }
            if (1...reader.book.pages.count).contains(reader.leaf) { pageNumber }
        }
        .ignoresSafeArea()
        .statusBarHidden()
        .persistentSystemOverlays(.hidden)
        .preferredColorScheme(.dark)
        .sheet(isPresented: $showsPages) { PageList(reader: reader) }
        .onChange(of: phase, initial: true) { _, phase in
            reader.isAwake = phase != .background
        }
        .onChange(of: phase == .active && !reduceMotion, initial: true) { _, enabled in
            if enabled { reader.tilt.start() } else { reader.tilt.stop() }
        }
    }

    private var pageNumber: some View {
        Button { showsPages = true } label: {
            Text("\(reader.leaf) of \(reader.book.pages.count)")
                .font(.footnote.monospacedDigit())
                .foregroundStyle(.white.opacity(0.65))
                .frame(minWidth: 88, minHeight: 44)
                .background(.black.opacity(0.75), in: .capsule)
                .contentShape(.capsule)
        }
        .padding(.bottom, 18)
        .accessibilityLabel("Page \(reader.leaf) of \(reader.book.pages.count)")
        .accessibilityHint("Opens the page list. Swipe up or down to turn the page.")
        .accessibilityAdjustableAction { direction in
            reader.open(reader.leaf + (direction == .increment ? 1 : -1))
        }
        .accessibilityIdentifier("pageNumber")
    }
}

/// Reduce Motion: pages fade instead of curling.
private struct StillPages: View {
    let reader: Reader

    var body: some View {
        PageView(leaf: reader.leaf, reader: reader)
            .environment(reader.tilt)
            .id(reader.leaf)
            .transition(.opacity)
            .animation(.easeInOut(duration: 0.3), value: reader.leaf)
    }
}

private struct PageList: View {
    let reader: Reader
    @Environment(\.dismiss) private var dismiss

    var body: some View {
        NavigationStack {
            ScrollViewReader { list in
                ScrollView {
                    LazyVGrid(columns: [GridItem(.adaptive(minimum: 96), spacing: 12)], spacing: 16) {
                        ForEach(0...reader.book.pages.count, id: \.self) { leaf in
                            Button {
                                reader.open(leaf)
                                dismiss()
                            } label: {
                                thumbnail(leaf)
                            }
                            .accessibilityLabel(leaf == 0 ? "Cover" : "Page \(leaf)")
                            .accessibilityAddTraits(leaf == reader.leaf ? .isSelected : [])
                            .accessibilityIdentifier("leaf-\(leaf)")
                        }
                    }
                    .padding()
                }
                .onAppear { list.scrollTo(reader.leaf, anchor: .center) }
            }
            .navigationTitle(reader.book.title)
            .navigationBarTitleDisplayMode(.inline)
            .toolbar { ToolbarItem(placement: .confirmationAction) { Button("Done") { dismiss() } } }
        }
    }

    private func thumbnail(_ leaf: Int) -> some View {
        VStack(spacing: 6) {
            Thumbnail(url: (leaf == 0 ? reader.book.cover : reader.book.pages[leaf - 1]).artURL)
                .aspectRatio(0.85, contentMode: .fit)
                .clipShape(.rect(cornerRadius: 6))
                .overlay {
                    if leaf == reader.leaf { RoundedRectangle(cornerRadius: 6).stroke(.orange, lineWidth: 2) }
                }
            Text(leaf == 0 ? "Cover" : "\(leaf)")
                .font(.caption.monospacedDigit())
                .foregroundStyle(.white.opacity(0.65))
        }
    }
}

private struct Thumbnail: View {
    let url: URL
    @State private var image: UIImage?

    var body: some View {
        Color(white: 0.1)
            .overlay(alignment: .top) {
                if let image { Image(uiImage: image).resizable().scaledToFill() }
            }
            .clipped()
            .task {
                image = await UIImage(contentsOfFile: url.path)?.byPreparingThumbnail(ofSize: CGSize(width: 300, height: 450))
            }
    }
}
