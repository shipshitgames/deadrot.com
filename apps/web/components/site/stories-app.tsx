import Image from "next/image";

import { Eyebrow } from "@/components/site/eyebrow";
import { SectionHeading } from "@/components/site/section-heading";
import { Button } from "@/components/ui/button";
import { gameArt, UNIVERSE } from "@/lib/games/art";
import { NEWSLETTER_URL, STORIES_APP_STORE_URL } from "@/lib/links";

const FEATURES = [
  "Pages curl like paper",
  "The art moves while you read",
  "Some pages answer to a tap, a hold or a drag",
] as const;

/** Where the story goes on: the iPhone app Deadrot Stories, with a download button once it has an address. */
export function StoriesApp() {
  return (
    <section
      id="stories"
      className="scope-panel page-gutter overflow-hidden bg-background py-17 text-foreground desk:py-24"
    >
      <div className="grid items-center gap-12 desk:grid-cols-[minmax(0,1fr)_minmax(0,420px)] desk:gap-20">
        <div>
          <Eyebrow className="text-foreground">
            {STORIES_APP_STORE_URL ? "Out now on iPhone" : "Coming to iPhone"}
          </Eyebrow>
          <SectionHeading className="mt-3 desk:text-[clamp(48px,6.4vw,92px)]">Deadrot Stories</SectionHeading>
          <p className="mt-5 max-w-[44ch] text-[21px] leading-normal">
            More of the war, told in pictures. An illustrated story reader made for your iPhone.
          </p>
          <ul className="mt-7 max-w-[44ch] border-t-2 border-foreground/25 text-lg font-bold">
            {FEATURES.map((feature) => (
              <li key={feature} className="border-b-2 border-foreground/25 py-3">
                {feature}
              </li>
            ))}
          </ul>
          <div className="mt-8">
            {STORIES_APP_STORE_URL ? (
              <Button asChild>
                <a href={STORIES_APP_STORE_URL}>Get it on the App Store</a>
              </Button>
            ) : (
              <>
                <Button asChild>
                  <a href={NEWSLETTER_URL}>Join the newsletter</a>
                </Button>
                <p className="mt-4 text-[17px]">It isn't on the App Store yet. The newsletter will say when it is.</p>
              </>
            )}
          </div>
        </div>
        <div className="page-turn relative mx-auto aspect-3/4 w-full max-w-[420px] max-desk:w-[82%]">
          <div className="page-turn-sheet absolute inset-0">
            <Image
              src={gameArt(UNIVERSE, "cover")}
              alt=""
              fill
              sizes="(min-width: 821px) 420px, 82vw"
              className="object-cover"
            />
          </div>
          <div className="page-turn-fold absolute bottom-0 right-0" />
        </div>
      </div>
    </section>
  );
}
