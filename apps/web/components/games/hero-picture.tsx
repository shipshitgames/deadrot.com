import { getImageProps } from "next/image";

import { gameArt } from "@/lib/games/art";

/** Portrait cover on phones, wide art from 821px. Only the visible one loads. */
export function HeroPicture({ slug, eager, className }: { slug: string; eager: boolean; className?: string }) {
  const shared = { alt: "", loading: eager ? "eager" : "lazy", sizes: "100vw" } as const;
  const wide = getImageProps({ ...shared, src: gameArt(slug, "hero"), width: 1664, height: 936 });
  const portrait = getImageProps({
    ...shared,
    src: gameArt(slug, "cover"),
    width: 1032,
    height: 1376,
    fetchPriority: eager ? "high" : undefined,
  });
  return (
    <picture>
      <source media="(min-width: 821px)" srcSet={wide.props.srcSet} sizes="100vw" />
      <img {...portrait.props} alt="" className={className} />
    </picture>
  );
}
