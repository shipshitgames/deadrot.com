// `vercel pull` cannot read Sensitive variables. It writes this literal instead,
// and `vercel build` would inline it into NEXT_PUBLIC_* values. Dropping the lines
// leaves those variables to the job environment; server-only values are injected
// by Vercel at runtime.
export function dropSensitivePlaceholders(source) {
  const dropped = [];
  const kept = source.split("\n").filter((line) => {
    const match = line.match(/^\s*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*(["']?)\[SENSITIVE\]\2\s*$/);
    if (match) dropped.push(match[1]);
    return !match;
  });
  return { source: kept.join("\n"), dropped };
}
