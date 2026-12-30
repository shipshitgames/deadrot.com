import { ClerkProvider } from "@clerk/nextjs";
import type { Metadata } from "next";
import { fontVariables } from "@/app/fonts";
import { SiteFooter } from "@/components/site/site-footer";
import { SiteHeader } from "@/components/site/site-header";
import { authEnabled } from "@/lib/access";
import { DEADROT_THEME } from "@/lib/games/showcase";
import { themeCss } from "@/lib/games/theme-css";
import { DEFAULT_SOCIAL_IMAGE, SITE_DESCRIPTION, SITE_NAME, SITE_URL } from "@/lib/social";
import "./globals.css";

export const metadata: Metadata = {
  metadataBase: new URL(SITE_URL),
  title: {
    default: "Deadrot: eight iPhone games, one war",
    template: "%s - Deadrot",
  },
  description: SITE_DESCRIPTION,
  alternates: {
    canonical: "/",
  },
  openGraph: {
    title: SITE_NAME,
    description: SITE_DESCRIPTION,
    url: "/",
    siteName: SITE_NAME,
    type: "website",
    images: [DEFAULT_SOCIAL_IMAGE],
  },
  twitter: {
    card: "summary_large_image",
    title: SITE_NAME,
    description: SITE_DESCRIPTION,
    images: [DEFAULT_SOCIAL_IMAGE.url],
  },
};

const THEME_CSS = themeCss();

export default function RootLayout({ children }: { children: React.ReactNode }) {
  const page = (
    <html lang="en" className={fontVariables}>
      <head>
        <style>{THEME_CSS}</style>
      </head>
      <body className="theme-fade min-h-screen">
        <SiteHeader />
        {children}
        <SiteFooter />
      </body>
    </html>
  );

  // Keyless builds (CI, dev without secrets) render without auth entirely —
  // proxy.ts no-ops in lockstep via the same authEnabled flag.
  if (!authEnabled) return page;

  return (
    <ClerkProvider
      appearance={{
        variables: {
          colorPrimary: DEADROT_THEME.accent,
          colorBackground: "#1b1b1d",
          colorForeground: DEADROT_THEME.foreground,
          colorMutedForeground: DEADROT_THEME.muted,
          colorInput: DEADROT_THEME.background,
          colorInputForeground: DEADROT_THEME.foreground,
          borderRadius: "0.25rem",
        },
      }}
    >
      {page}
    </ClerkProvider>
  );
}
