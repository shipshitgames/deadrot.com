import CoreGraphics
import Foundation
import ImageIO

// Reject a black world with a working HUD. Sample a strip between the HUD
// and controls, clear of the center reticle, in the Ashgate smoke route.
let url = URL(fileURLWithPath: CommandLine.arguments[1])
guard let source = CGImageSourceCreateWithURL(url as CFURL, nil),
  let image = CGImageSourceCreateImageAtIndex(source, 0, nil)
else {
  print("Could not read the gameplay capture")
  exit(1)
}
let size = 64
var luma = [UInt8](repeating: 0, count: size * size)
luma.withUnsafeMutableBytes { pixels in
  let context = CGContext(
    data: pixels.baseAddress, width: size, height: size, bitsPerComponent: 8,
    bytesPerRow: size, space: CGColorSpaceCreateDeviceGray(), bitmapInfo: 0)!
  context.draw(image, in: CGRect(x: 0, y: 0, width: size, height: size))
}
let sample = luma[(19 * size)..<(27 * size)]
guard sample.filter({ $0 > 12 }).count > sample.count / 3,
  Set(sample).count >= 12
else {
  print("Ashgate failed to render behind the HUD")
  exit(1)
}
print("Ashgate scene is visible at \(image.width) x \(image.height)")
