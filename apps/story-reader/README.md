# Deadrot Stories

Native portrait iPhone reader for illustrated stories. Pages curl like paper, the art moves while you read, and some pages react to a tap, a hold or a drag. Requires iOS 18+, Xcode and XcodeGen.

The reader contains no story. Set BOOK to the absolute path of a book pack and run this from the current directory

```sh
BOOK=/path/to/pack bash iOS/prepare.sh
open iOS/StoryReader.xcodeproj
```

Select the StoryReader scheme and an iPhone simulator. Run the app or run the UI test suite. Re-run prepare after changing the pack or the project specification. Preparation decodes the book with the app’s Swift models and checks animation parameters, cue text, touch targets and image pairs before replacing the previous pack. Only the manifest and referenced images go into the ignored `iOS/Generated` directory. Keep the manifest free of unpublished material. Depth maps may use a lower resolution with the same 2:3 aspect ratio. Do not commit story text or art here.

Run `bash iOS/Pack/test.sh` after preparation to check image selection and rejection of invalid packs.

## Book pack

```text
book.json
art/page-01.jpg      2:3 portrait art
depth/page-01.png    the same frame in greyscale, white is near
```

`iOS/App/Book.swift` defines `book.json`. Every position and size is a fraction of the art, measured from its top left. An effect starts when the reader is likely to reach its `cue`, a phrase copied from the page text. Reading speed is set to four words per second. An effect that follows a `touch` also starts at its cue when the reader has not touched the art.

A page with `panels` is a comic page. Each panel has four corners on the page, the part of the art it shows, its own `shot` with movement and touch, and its lettering: captions, speech, radio cards and sound words. A tap reveals the next panel, and a tap after the last one turns the page. A finished touch carries on by itself, once there was time to read the words. Panel cues are delays, because the page has no running text.

A sound word is bent to a `quad` in the art and pushed out of its source point. Set `front` on the shot and add `front/page-NN.png`, a transparent cutout the size of the art, to let the word pass behind what stands in front. Break lines of lettering with a newline. Kalam and Bangers are bundled under the SIL Open Font License in `iOS/App/Fonts`.

With Reduce Motion on, pages fade, the art stays still and only slow changes of light remain.

Launch with `-leaf 12` to open a page directly. Leaf 0 is the cover. The app icon is the Deadrot mark on the site’s near-black, redrawn from the master as vector shapes. Audio and purchases are absent in this build.
