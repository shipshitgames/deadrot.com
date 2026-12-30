import type { Metadata } from "next";
import { shareImage, UNIVERSE } from "@/lib/games/art";

export const SITE_NAME = "Deadrot";
export const SITE_URL = "https://deadrot.com";
export const SITE_DESCRIPTION =
  "Eight iPhone games set in one war against the Scourge, made in public by Ship Shit Games. Watch them played and read the story behind them.";

export interface SocialImage {
  url: string;
  width: number;
  height: number;
  alt: string;
}

export const DEFAULT_SOCIAL_IMAGE: SocialImage = {
  url: shareImage(UNIVERSE),
  width: 1200,
  height: 630,
  alt: "Deadrot: fighters from four of its games at a breach",
} as const;

export interface SocialMetadataInput {
  title: string;
  description: string;
  path: string;
  openGraphTitle?: string;
  image?: SocialImage;
}

export function createSocialMetadata({
  title,
  description,
  path,
  openGraphTitle,
  image = DEFAULT_SOCIAL_IMAGE,
}: SocialMetadataInput): Metadata {
  const socialTitle = openGraphTitle ?? `${title} - ${SITE_NAME}`;

  return {
    title,
    description,
    alternates: {
      canonical: path,
    },
    openGraph: {
      title: socialTitle,
      description,
      url: path,
      siteName: SITE_NAME,
      type: "website",
      images: [image],
    },
    twitter: {
      card: "summary_large_image",
      title: socialTitle,
      description,
      images: [image.url],
    },
  };
}

export function createEntitySocialMetadata({
  title,
  description,
  path,
  kind,
}: SocialMetadataInput & { kind: "Bestiary" | "Dossier" | "Faction" }): Metadata {
  return createSocialMetadata({
    title,
    description,
    path,
    openGraphTitle: `${title} - Deadrot ${kind}`,
  });
}
