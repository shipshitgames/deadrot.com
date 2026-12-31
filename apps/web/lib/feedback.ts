// Community feedback is intentionally a GitHub "new issue" deep link: no token,
// no API call, no PII collection, nothing to leak. Every helper here is pure so
// the URLs can be unit-tested without a browser. The site never POSTs anywhere —
// the visitor lands on a pre-filled GitHub issue form and submits it themselves.

export const FEEDBACK_REPO = "shipshitgames/deadrot.com";
const GITHUB_ORIGIN = "https://github.com";

export type FeedbackKind = "bug" | "idea" | "praise";

interface KindMeta {
  /** Title prefix, e.g. "[Bug]". */
  prefix: string;
  /** Heading for the free-text section of the issue body. */
  heading: string;
  /** Default GitHub label applied alongside the game's own. */
  label: string;
}

const KINDS: Record<FeedbackKind, KindMeta> = {
  bug: { prefix: "Bug", heading: "What went wrong", label: "bug" },
  idea: { prefix: "Idea", heading: "The idea", label: "enhancement" },
  praise: { prefix: "Praise", heading: "What landed", label: "praise" },
};

export interface FeedbackTarget {
  /** Stable scope slug: a game slug or "site". Shown in the body; a game also gets its label. */
  scope: string;
  /** Human label for the scope, e.g. "Scourge Survivors" or "the deadrot.com site". */
  scopeLabel: string;
  /** Defaults to "bug". */
  kind?: FeedbackKind;
  /** Extra labels beyond the game + kind defaults. */
  labels?: string[];
  /** Defaults to FEEDBACK_REPO. */
  repo?: string;
}

export function feedbackKindPrefix(kind: FeedbackKind): string {
  return KINDS[kind].prefix;
}

function issueBody(target: FeedbackTarget, kind: FeedbackKind): string {
  const { heading } = KINDS[kind];
  // A lightweight template — enough structure to triage, nothing the visitor
  // must fill before submitting. The HTML comment never renders on the issue.
  const lines = [
    `<!-- Thanks for hardening ${target.scopeLabel}. The browser games are early previews, so rough edges are expected. -->`,
    "",
    `**About:** ${target.scope}`,
    "",
    `### ${heading}`,
    "",
    "_Tell us what you saw._",
    "",
    "### Steps to reproduce",
    "",
    "1. ",
    "2. ",
    "",
    "### Browser / device",
    "",
    "_e.g. Chrome 124 on macOS, or iPhone 15 Safari._",
  ];
  return lines.join("\n");
}

/** The repository labels its games `game:<slug>`. The site has no label of its own. */
function scopeLabels(scope?: string): string[] {
  return scope && scope !== "site" ? [`game:${scope}`] : [];
}

/** Deduped, trimmed label list: game + kind default + extras. */
export function feedbackLabels(target: FeedbackTarget): string[] {
  const kind = target.kind ?? "bug";
  const base = [...scopeLabels(target.scope), KINDS[kind].label, ...(target.labels ?? [])];
  return [...new Set(base.map((label) => label.trim()).filter((label) => label.length > 0))];
}

/** Pre-filled GitHub "new issue" URL for a feedback target. */
export function buildFeedbackUrl(target: FeedbackTarget): string {
  const kind = target.kind ?? "bug";
  const repo = target.repo ?? FEEDBACK_REPO;
  const params = new URLSearchParams({
    title: `[${KINDS[kind].prefix}] ${target.scopeLabel}: `,
    body: issueBody(target, kind),
    labels: feedbackLabels(target).join(","),
  });
  return `${GITHUB_ORIGIN}/${repo}/issues/new?${params.toString()}`;
}

/** GitHub issue search for open reports, for one game or the whole project. */
export function knownIssuesUrl(scope?: string, repo: string = FEEDBACK_REPO): string {
  const labels = scopeLabels(scope).map((label) => `label:${JSON.stringify(label)}`);
  const query = ["is:issue", "is:open", ...labels].join(" ");
  return `${GITHUB_ORIGIN}/${repo}/issues?q=${encodeURIComponent(query)}`;
}

export function releaseNotesUrl(repo: string = FEEDBACK_REPO): string {
  return `${GITHUB_ORIGIN}/${repo}/releases`;
}
