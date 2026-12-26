import SwiftUI

/// Turns leaves like paper, by swipe or by a tap near either edge.
struct PageCurl: UIViewControllerRepresentable {
    let reader: Reader
    /// Read here so a jump from the page list updates the open leaf.
    let leaf: Int

    func makeCoordinator() -> Coordinator { Coordinator(reader) }

    func makeUIViewController(context: Context) -> UIPageViewController {
        let curl = UIPageViewController(transitionStyle: .pageCurl, navigationOrientation: .horizontal)
        curl.dataSource = context.coordinator
        curl.delegate = context.coordinator
        curl.isDoubleSided = true
        curl.view.backgroundColor = .black
        // Taps reveal panels in a comic, so only a swipe curls the page.
        if reader.book.pages.contains(where: { $0.panels != nil }) {
            for case let tap as UITapGestureRecognizer in curl.gestureRecognizers { tap.isEnabled = false }
        }
        curl.setViewControllers([context.coordinator.page(leaf)], direction: .forward, animated: false)
        return curl
    }

    func updateUIViewController(_ curl: UIPageViewController, context: Context) {
        guard let shown = curl.viewControllers?.first?.view.tag, shown != leaf else { return }
        curl.setViewControllers(
            [context.coordinator.page(leaf), context.coordinator.back(min(leaf, shown))],
            direction: leaf > shown ? .forward : .reverse,
            animated: true
        )
    }

    @MainActor
    final class Coordinator: NSObject, UIPageViewControllerDataSource, UIPageViewControllerDelegate {
        private let reader: Reader

        init(_ reader: Reader) { self.reader = reader }

        func page(_ leaf: Int) -> UIViewController {
            let host = UIHostingController(rootView: PageView(leaf: leaf, reader: reader).environment(reader.tilt))
            host.view.backgroundColor = .black
            host.view.tag = leaf
            return host
        }

        /// The dark paper seen while a leaf turns.
        func back(_ leaf: Int) -> UIViewController {
            let paper = Back()
            paper.view.backgroundColor = UIColor(red: 0.13, green: 0.085, blue: 0.065, alpha: 1)
            paper.view.tag = leaf
            return paper
        }

        // Paper order: front 0, back 0, front 1, back 1, and so on.
        func pageViewController(_ curl: UIPageViewController, viewControllerBefore page: UIViewController) -> UIViewController? {
            let leaf = page.view.tag
            if page is Back { return self.page(leaf) }
            return leaf > 0 ? back(leaf - 1) : nil
        }

        func pageViewController(_ curl: UIPageViewController, viewControllerAfter page: UIViewController) -> UIViewController? {
            let leaf = page.view.tag
            guard leaf < reader.lastLeaf else { return nil }
            return page is Back ? self.page(leaf + 1) : back(leaf)
        }

        func pageViewController(
            _ curl: UIPageViewController, didFinishAnimating finished: Bool,
            previousViewControllers: [UIViewController], transitionCompleted completed: Bool
        ) {
            if completed, let leaf = curl.viewControllers?.first?.view.tag { reader.open(leaf) }
        }
    }
}

private final class Back: UIViewController {}
