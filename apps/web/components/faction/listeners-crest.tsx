/**
 * The Listeners' crest from the lore: broken rings like a captured signal, with
 * one open eye in the middle. Flat, in the current text colour.
 */
export function ListenersCrest({ className }: { className?: string }) {
  return (
    <svg viewBox="0 0 240 240" fill="none" aria-hidden="true" className={className}>
      <g stroke="currentColor">
        <circle
          cx="120"
          cy="120"
          r="110"
          strokeWidth="9"
          pathLength={360}
          strokeDasharray="78 16 30 10 92 22 44 12 40 16"
        />
        <circle
          cx="120"
          cy="120"
          r="90"
          strokeWidth="14"
          pathLength={360}
          strokeDasharray="40 14 104 20 26 12 88 56"
          transform="rotate(38 120 120)"
        />
        <circle
          cx="120"
          cy="120"
          r="68"
          strokeWidth="7"
          pathLength={360}
          strokeDasharray="120 24 54 14 96 52"
          transform="rotate(200 120 120)"
        />
      </g>
      <path fill="currentColor" d="M62 120 Q120 66 178 120 Q120 174 62 120Z" />
      <circle cx="120" cy="120" r="22" className="fill-background" />
      <path fill="currentColor" d="M120 102 Q130 120 120 138 Q110 120 120 102Z" />
    </svg>
  );
}
