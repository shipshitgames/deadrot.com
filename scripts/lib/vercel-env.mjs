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

// Replaces variables in a pulled env file, so a value stored in Vercel can't win over
// the one this release sets.
export function setVariables(source, values) {
  const kept = source.split("\n").filter((line) => {
    const name = line.match(/^\s*([A-Za-z_][A-Za-z0-9_]*)\s*=/)?.[1];
    return !name || !Object.hasOwn(values, name);
  });
  while (kept.at(-1) === "") kept.pop();
  return `${[...kept, ...Object.entries(values).map(([name, value]) => `${name}="${value}"`)].join("\n")}\n`;
}
