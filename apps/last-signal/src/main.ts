import "./style.css";
interface Snapshot {
  id: string;
  revision: number;
  messages: { text: string; lines: string[] }[];
  choices: string[];
  contact: string;
  ending?: string;
  evidence: string[];
  canRender?: boolean;
  scene: string | null;
}
const el = <T extends HTMLElement = HTMLElement>(selector: string) => document.querySelector<T>(selector)!;
const chat = el("article");
const input = el<HTMLInputElement>("input");
const dialog = el<HTMLDialogElement>("dialog");
const key = "last-signal:01";
let current: Snapshot | undefined;
let busy = false;
function line(parent: HTMLElement, text: string, kind = "") {
  const p = document.createElement("p");
  p.className = kind;
  p.textContent = text;
  parent.append(p);
}
function scene(data: Snapshot) {
  const gate = !!data.scene;
  const color = data.scene === "dark" ? "#87949a" : data.scene === "flare" ? "#ff3e22" : "#ff9354";
  const route = data.evidence.includes("Drain") ? "DRAIN" : "STAIRS";
  el("#feed").innerHTML =
    `<svg role="img" aria-label="${gate ? `Quarantine gate via ${route}` : "Garage B2"}" viewBox="0 0 640 154" width="100%" xmlns="http://www.w3.org/2000/svg">
 <defs><radialGradient id="light"><stop stop-color="${color}"/><stop offset="1" stop-color="#131619"/></radialGradient>
 <pattern id="bars" width="15" height="6" patternUnits="userSpaceOnUse"><path d="M1 0V6" stroke="#181819" stroke-width="5"/></pattern>
 <pattern id="scan" width="2" height="4" patternUnits="userSpaceOnUse"><path d="M0 0H2" stroke="black" opacity=".45"/></pattern></defs>
 <rect width="640" height="154" fill="url(#light)"/>
 <path fill="#101214" d="M0 0H640L390 53H250ZM0 154L248 108H392L640 154Z"/>
 <path stroke="${color}" stroke-width="2" opacity=".5" d="M265 109L95 154M375 109L545 154M0 22L250 58M640 22L390 58"/>
 <path fill="#0b0c0e" d="M60 0H136V154H60ZM187 28H215V129H187ZM504 0H580V154H504ZM425 28H453V129H425Z"/>
 <path stroke="${color}" stroke-width="4" d="M136 7V145M504 7V145M215 44V115M425 44V115"/>
 <path stroke="#ffedd0" stroke-width="5" d="M262 21H378M297 43H343"/>
 ${gate ? '<rect x="248" y="52" width="144" height="58" fill="url(#bars)"/><circle cx="328" cy="79" r="6"/><path d="M319 110L321 86Q328 81 335 86L338 110Z"/>' : '<path d="M234 113V88H276L293 100V113Z"/><circle cx="245" cy="113" r="6"/><circle cx="280" cy="113" r="6"/><path stroke="#eee" stroke-width="3" d="M250 93V105M244 99H256"/>'}
 <rect width="640" height="154" fill="url(#scan)"/>
 <text x="20" y="137" fill="#eee" font-family="monospace" font-size="16">● ${gate ? `GATE / ${route}` : "B2 / SOUTH"}</text></svg>`;
}
function render(data: Snapshot) {
  current = data;
  localStorage.setItem(key, data.id);
  scene(data);
  el("#frame").hidden = !data.canRender;
  if (!data.canRender) el("#still").replaceChildren();
  chat.replaceChildren();
  for (const m of data.messages) {
    if (m.text) line(chat, m.text, "out");
    for (const reply of m.lines) line(chat, reply);
  }
  el("#name").textContent = data.contact;
  el("#status").textContent = data.ending ? "OFFLINE" : "● CONNECTED";
  el("#log").textContent = `Evidence · ${data.evidence.length}`;
  el("#notes").replaceChildren();
  for (const item of data.evidence) line(el("#notes"), item);
  if (!data.evidence.length) line(el("#notes"), "No evidence collected yet.");
  const options = el("#options");
  options.replaceChildren();
  el("form").hidden = !!data.ending;
  if (data.ending) line(chat, `END OF CHAPTER 01 / ${data.ending}`, "end");
  for (const choice of data.ending ? ["Play again"] : data.choices) {
    const button = document.createElement("button");
    button.textContent = choice;
    button.onclick = () => void send(data.ending ? undefined : choice, !!data.ending);
    options.append(button);
  }
  chat.scrollTop = chat.scrollHeight;
}
async function send(text?: string, restart = false) {
  if (busy) return;
  busy = true;
  el("footer").inert = true;
  el("aside").textContent = "";
  el("#status").textContent = "RECEIVING…";
  const id = restart ? undefined : (localStorage.getItem(key) ?? undefined);
  try {
    const response = await fetch("/session", {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify({ id, revision: current?.revision, text }),
    });
    if (response.status === 409 || response.status === 404) {
      if (response.status === 404) localStorage.removeItem(key);
      busy = false;
      return await send();
    }
    if (!response.ok) throw Error();
    render(await response.json());
    input.value = "";
  } catch {
    el("#status").textContent = "NO SIGNAL";
    el("aside").textContent = "Connection lost. Reload to reconnect.";
  } finally {
    busy = false;
    el("footer").inert = false;
  }
}
el("form").onsubmit = (e) => {
  e.preventDefault();
  if (input.value.trim()) void send(input.value);
};
el("#log").onclick = () => dialog.showModal();
el("#close").onclick = () => dialog.close();
el("#restart").onclick = () => {
  if (confirm("Start over and leave this conversation?")) {
    dialog.close();
    void send(undefined, true);
  }
};
void send();

const frameButton = el<HTMLButtonElement>("#frame");
frameButton.onclick = async () => {
  const id = current?.id;
  if (!id) return;
  frameButton.disabled = true;
  frameButton.textContent = "Developing…";
  const still = el("#still");
  try {
    const result = await fetch("/frame", {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify({ id }),
    });
    if (!result.ok) throw Error();
    const img = new Image();
    img.alt = "Reconstruction of Mara approaching the gate";
    img.style.width = "100%";
    const url = URL.createObjectURL(await result.blob());
    try {
      img.src = url;
      await img.decode();
      if (current?.id === id) still.replaceChildren(img);
    } finally {
      URL.revokeObjectURL(url);
    }
  } catch {
    if (current?.id === id) still.textContent = "Feed unavailable. You can continue playing.";
  } finally {
    frameButton.disabled = false;
    frameButton.textContent = "View gate reconstruction";
  }
};
