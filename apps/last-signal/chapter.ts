type State = {
  phase: "contact" | "cover" | "garage" | "gate" | "finished";
  trust: number;
  promise: boolean;
  evidence: string[];
  alarm: boolean;
  power: boolean;
  wound: boolean;
  ending?: string;
};
const options = {
  answer: ["I’m here. Who are you?", /here|hello|who|hi\b|yes|read|name/i],
  locate: ["Where are you?", /where|location|position/i],
  promise: ["I promise I’ll help find Eli.", /promise|find|eli|brother/i],
  quiet: ["Get down. Keep quiet.", /quiet|hide|down|silent|still|cover/i],
  run: ["Run for the stairs!", /run|sprint|rush/i],
  inspect: ["Search the ambulance.", /search|ambulance|supplies|look|inventory/i],
  badge: ["Take the guard’s badge.", /badge|card|pass/i],
  alarm: ["Set off the car alarm.", /alarm|horn|distract|noise/i],
  power: ["Cut the power.", /power|breaker|electric|lights/i],
  camera: ["Check the security feed.", /monitor|camera|security|feed|cctv/i],
  care: ["Tell me about your wrist.", /wrist|wound|injur|hurt|bite|blood/i],
  stairs: ["Use the stairwell.", /stair|door|exit|upstairs/i],
  drain: ["Open the drain with the jack.", /jack|drain|tunnel|grate/i],
  test: ["What did I promise you?", /promise|eli|remember|test/i],
  open: ["Release the gate.", /release|open|let|unlock/i],
  isolate: ["Seal the gate. Stay with me.", /seal|lock|quarantine|close|isolate/i],
} as const;
type Action = keyof typeof options;
function available(s: State): Action[] {
  const has = (item: string) => s.evidence.includes(item);
  if (s.phase === "finished") return [];
  if (s.phase === "contact") return ["answer", "locate"];
  if (s.phase === "cover") return s.promise ? ["quiet", "run"] : ["promise", "quiet", "run"];
  if (s.phase === "gate") return [...(!has("Voice check") ? ["test" as const] : []), "open", "isolate"];
  const actions: Action[] = [];
  if (!has("Jack")) actions.push("inspect");
  if (s.power && !has("CAM 04")) actions.push("camera");
  if (!s.alarm && s.power) actions.push("alarm");
  if (!has("Pass")) actions.push("badge");
  if (s.power) actions.push("power");
  if (!has("Wrist")) actions.push("care");
  actions.push("stairs", "drain");
  return actions;
}
export default {
  start() {
    const state: State = {
      phase: "contact",
      trust: 0,
      promise: false,
      evidence: [],
      alarm: false,
      power: true,
      wound: false,
    };
    return {
      state,
      lines: [
        "hello??",
        "if anyone can read this please say something",
        "i can hear someone breathing under the ambulance.",
      ],
    };
  },
  choices(s: State) {
    return Object.fromEntries(available(s).map((a) => [a, options[a][0]]));
  },
  requiresConfirmation(_s: State, action: Action) {
    return action === "open" || action === "isolate";
  },
  interpret(text: string, s: State) {
    if (/\b(don’t|don't|never|not|no)\b/i.test(text)) return;
    return available(s).find((a) => options[a][1].test(text));
  },
  framePrompt(s: State) {
    if (s.phase !== "gate" && !s.ending) return;
    const route = s.evidence.includes("Drain") ? "a dripping drainage tunnel" : "a concrete emergency staircase";
    const lighting = s.alarm ? "red car alarm reflections" : s.power ? "amber emergency lights" : "a single flashlight";
    return `Grainy cinematic surveillance still from above a sealed industrial quarantine gate. A lone adult paramedic in silhouette approaches from ${route}, illuminated by ${lighting}. Heavy shadows, black and bone palette, distressed steel, no lettering or overlays.`;
  },
  view(s: State) {
    return {
      ending: s.ending,
      evidence: s.evidence,
      contact: s.phase === "contact" ? "Unknown" : "Mara",
      scene: s.phase === "gate" || s.ending ? (s.alarm ? "flare" : s.power ? "lit" : "dark") : null,
    };
  },
  resolve(s: State, action: Action) {
    if (!available(s).includes(action)) throw Error("Unavailable action");
    function say(...lines: string[]) {
      return { state: s, lines };
    }
    switch (action) {
      case "answer":
      case "locate":
        s.phase = "cover";
        if (action === "answer") s.trust++;
        return say(
          "mara. paramedic. level B2, south garage.",
          "my little brother eli was on the last evac bus. nobody will tell me if it made it.",
          "oh god. the guard just crawled out. his head’s facing the wrong way.",
        );
      case "promise":
        s.promise = true;
        s.trust += 2;
        return say("you mean that?", "okay. i’m holding you to it.", "he’s getting closer.");
      case "quiet":
      case "run":
        s.phase = "garage";
        s.wound = action === "run";
        return say(
          s.wound
            ? "he grabbed my wrist. i got loose but the stair door needs a pass."
            : "he went still by the stair door. there’s a pass on his belt.",
          "i’m behind the ambulance. security screen and a breaker here. car across the aisle, alarm light blinking.",
          "there’s a drain big enough to crawl through. grate weighs a ton.",
        );
      case "inspect":
        s.evidence.push("Jack");
        return say("got the tyre jack. enough to lift that grate.", "there’s a child’s shoe here. same size as eli’s.");
      case "camera":
        s.evidence.push("CAM 04");
        return say(
          "rewound cam 04. something crawled into his collar.",
          "he was already dead when it started moving him.",
          "wait. he’s saying my name in MY voice.",
        );
      case "power":
        s.power = false;
        return say(
          "pitch black. magnetic stair lock just clicked open.",
          "i can hear his boots by the door. the drain’s closer.",
        );
      case "alarm":
        s.alarm = true;
        return say("horn’s going. he went straight for it.", "he dropped his pass. stairs are clear.");
      case "badge":
        if (!s.alarm) {
          s.wound = true;
          return say(
            "he caught my wrist. something went under my sleeve.",
            "i need to get him away from the door first.",
          );
        }
        s.evidence.push("Pass");
        return say("got it. still warm. i can get upstairs now.");
      case "care":
        if (s.trust < 1) {
          s.trust++;
          return say("why do you keep asking?", "sorry. just give me a second.");
        }
        s.evidence.push("Wrist");
        return say(
          s.wound
            ? "there’s a thread under the skin. it moves when you type."
            : "no cuts. both gloves intact. i checked twice.",
        );
      case "stairs":
      case "drain":
        if (action === "stairs" && s.power && !s.evidence.includes("Pass"))
          return say("red light. i need a pass or a way to kill the power.");
        if (action === "drain" && !s.evidence.includes("Jack"))
          return say("too heavy. maybe there’s a tool in the ambulance?");
        if (action === "stairs" && !s.alarm) s.wound = true;
        s.phase = "gate";
        s.evidence.push(action === "stairs" ? "Stairs" : "Drain");
        return say(
          action === "stairs"
            ? s.alarm
              ? "i’m up. he’s still at the car."
              : "he caught my arm on the way up. i can feel something moving."
            : "jack held. i crawled through.",
          "i’m at the quarantine gate. your channel has release authority.",
          "please. open it.",
        );
      case "test":
        s.evidence.push("Voice check");
        return s.wound
          ? say("you promised to open the gate.", "open it.")
          : say(
              s.promise
                ? "you said you’d help me find eli. i wrote it on my glove."
                : "nothing. you never promised me anything.",
            );
      case "isolate":
      case "open":
        s.phase = "finished";
        if (action === "isolate") {
          s.ending = s.wound ? "Contained" : "Left behind";
          return say(
            s.wound
              ? "[Two voices, in unison] we can wait."
              : s.promise
                ? "you promised. please at least find him."
                : "okay. stay on the line until the battery goes.",
          );
        }
        s.ending = s.wound ? "Breach" : "Clear signal";
        return say(
          s.wound ? "[Six new transmitters connected]" : "i see daylight.",
          s.wound
            ? "hello?? hello?? hello??"
            : s.promise
              ? "let’s find eli. together."
              : "you got me out. what’s your name?",
        );
    }
  },
};
