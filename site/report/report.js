// report.html: what comes after the # becomes the cartridge's report, and reports are kept on a shelf in the browser.
import { parse, goodName, lifePath, words, together, nameNumbers, giant, wave, CARDS, SYSTEMS } from "./numbers.js";
import * as shelf from "./shelf.js";
import { pack, unpack } from "./link.js";

const KEY = "numeron-2600-reports", $ = (id) => document.getElementById(id);
const MONTHS = "January February March April May June July August September October November December".split(" ");
// the nine colours, and those of the sums, as a television shows them
const NINE = ["#e86060", "#ec8a4a", "#f0c454", "#a0cc5c", "#5cc482", "#54bace", "#6e9cf0", "#a088f0", "#cc6cd0"];
const SUMS = [["Day", "#ec8a4a"], ["Month", "#5cc482"], ["Year", "#6e9cf0"], ["Add up", "#f0c454"]];
const hue = (n) => NINE[(n - 1) % 9];
const said = ([y, m, d]) => `${d} ${MONTHS[m - 1]} ${y}`;
const proper = (who) => who.toLowerCase().replace(/(^|[ -])[a-z]/g, (c) => c.toUpperCase());
const dates = (r) => r.dates.map((t) => said(parse(t))).join(" and ");
const label = (r) => r.name || (r.who ? proper(r.who) : "") || dates(r);
const valid = (list, r) => list.every((t) => typeof t === "string" && parse(t)) && (!r || !r.who || goodName(r.who));
const hash = (r) => "#" + pack(r.dates, r.who);            // scrambled another way each time
const same = (a, b) => String(a.dates) === String(b.dates) && (a.who || "") === (b.who || "");

let box = null, shown = null, voice = 0;     // shown: { id, dates, name, who }
try { box = window.localStorage; } catch { /* a browser may refuse */ }

function el(tag, text, props) {             // text is always text: a name may hold anything
  const e = document.createElement(tag);
  if (text) e.textContent = text;
  return Object.assign(e, props);
}
function tell(text, label, act) {
  const n = $("notice");
  n.replaceChildren(document.createTextNode(text));
  if (label) n.append(Object.assign(el("button", label, { type: "button", className: "btn" }), { onclick: () => { n.hidden = true; act(); } }));
  n.hidden = false;
}

// ---------------------------------------------------------------- the report
function dots(canvas, wide, high, colour) {
  canvas.width = wide;
  canvas.height = high;
  const c = canvas.getContext("2d");
  for (let y = 0; y < high; y++) for (let x = 0; x < wide; x++) { const k = colour(x, y); if (k) { c.fillStyle = k; c.fillRect(x, y, 1, 1); } }
}
function part([number, heading, text, colour]) {
  const p = el("section", "", { className: "part" }), d = el("div"), h = el("h3", heading);
  if (number) { const n = el("span", String(number), { className: "num" }); n.style.color = colour; p.append(n, d); } else { d.style.gridColumn = "1/-1"; p.append(d); }
  h.style.color = colour || "";
  d.append(h, el("p", text));
  return p;
}
const sums = (chains) => chains.map((c, i) => {
  const li = el("li");
  li.style.color = SUMS[i][1];
  li.append(el("span", SUMS[i][0]), el("span", c.replaceAll(">", " > ").replaceAll("+", " + ")));
  return li;
});
const added = (p) => p.sums.map(([a, b, n]) => `${a} + ${b} = ${n}`).join(", ");

// The parts of a report, each a list of [number, heading, words, colour]
const cards = (n, v) => words(v, n).map((t, i) => [0, CARDS[i], t, ["#f0c454", "#6e9cf0", "#cc6cd0"][i]]);
const pair = (p, a, b) => [[0, a === b ? `Two ${a}s` : `${Math.min(a, b)} and ${Math.max(a, b)}`, p.words[0], "#f0c454"], [0, `Together, ${p.number}`, p.words[1], hue(p.number)]];
const named = (n) => ["Name: what you can do", "Heart: what you want", "Face: what others see first"].map((t, i) => [n.three[i], t, n.words[i], n.three[i] ? hue(n.three[i]) : ""]);
function written(r) {
  const [a, b] = r.dates.map((t) => lifePath(parse(t))), out = { lifePath: a.number, sums: a.chains }, plain = (list) => list.map(([number, title, words]) => ({ ...(number ? { number } : {}), title, words }));
  out.fortune = plain(cards(a.number, 0));
  out.straight = plain(cards(a.number, 1));
  if (b) { const p = together(a.number, b.number); out.friend = { lifePath: b.number, sums: b.chains, together: p.number, verdict: p.verdict, parts: plain(pair(p, a.number, b.number)) }; }
  if (r.who) { const n = nameNumbers(r.who); out.name = { parts: plain(named(n)), systems: Object.fromEntries(SYSTEMS.map((s, i) => [s, n.five[i]])) }; }
  return out;
}

function draw() {
  const r = shown;
  $("report").hidden = !r;
  if (!r) return;
  const [a, b] = r.dates.map((t) => lifePath(parse(t))), big = giant(a.number);
  $("kind").textContent = `Life Path ${a.number}` + ([11, 22].includes(a.number) ? ", a master number" : "");
  $("title").textContent = label(r);
  $("when").textContent = label(r) === dates(r) ? "" : dates(r);
  document.title = `${label(r)}: NUMERON for the Atari 2600`;
  $("name").value = r.name || (r.who ? proper(r.who) : "");
  dots($("digit"), big[0].length, 36, (x, y) => big[y][x] && NINE[Math.floor(y / 4)]);
  $("digit").setAttribute("aria-label", `The number ${a.number}`);
  $("sums").replaceChildren(...sums(a.chains));
  $("sharing").hidden = $("copying").hidden = false;
  $("copied").textContent = "";
  $("big").href = "https://numeron.retroverse.studio/app/" + hash(r);
  $("asks").textContent = "It opens the NUMERON app, and takes " + (b ? "both birthdays with it. It will ask for the two names." : r.who ? "the birthday and the name with it." : "the birthday with it. It will ask for your name.");
  $("parts").replaceChildren(...cards(a.number, voice).map(part));
  document.querySelectorAll("[data-voice]").forEach((b) => b.setAttribute("aria-pressed", String(+b.dataset.voice === voice)));
  $("friend").hidden = !b;
  if (b) {
    const p = together(a.number, b.number), third = (y) => (p.kind === "same" ? NINE[Math.floor((y - 28) / 3.6)] : p.kind === "clash" ? "#e86060" : "#5cc482");
    $("verdict").textContent = p.verdict;
    $("verdict").style.color = p.kind === "same" ? "#f0c454" : third(30);
    $("added").textContent = `You are ${a.number} and your friend is ${b.number}. ${added(p)}.`;
    $("theirs").replaceChildren(...sums(b.chains));
    $("both").replaceChildren(...pair(p, a.number, b.number).map(part));
    dots($("waves"), 96, 60, () => "");
    const c = $("waves").getContext("2d"), line = (f, colour) => {
      let last = null;
      for (let x = 0; x < 96; x++) {
        const y = Math.round(f(x)), from = last === null ? y : last < y ? last + 1 : last > y ? last - 1 : y;
        for (let k = Math.min(from, y); k <= Math.max(from, y); k++) { c.fillStyle = colour(k); c.fillRect(x, k, 1, 1); }
        last = y;
      }
    };
    line((x) => 7 - 4 * wave(a.number, x), () => "#f0c454");
    line((x) => 20 - 4 * wave(b.number, x), () => "#6e9cf0");
    line((x) => 44 - 7 * (wave(a.number, x) + wave(b.number, x)), third);
  }
  $("letters").hidden = !r.who;
  if (r.who) {
    const n = nameNumbers(r.who);
    $("who").textContent = "The numbers in " + proper(r.who);
    $("named").replaceChildren(...named(n).map(part));
    $("systems").replaceChildren(...SYSTEMS.map((s, i) => { const d = el("div"), v = el("dd", String(n.five[i])); v.style.color = hue(n.five[i]); d.append(el("dt", s), v); return d; }));
    $("agree").textContent = new Set(n.five).size === 1 ? "They all agree." : "They do not all agree. The Chaldean goes by sound, and the rest by order.";
  }
}

// ---------------------------------------------------------------- the shelf
function stock() {
  const list = box ? shelf.read(box, KEY).filter((r) => r && Array.isArray(r.dates) && valid(r.dates, r)) : [];
  $("none").hidden = list.length > 0;
  $("export").disabled = !list.length;
  $("list").replaceChildren(...list.map((r) => {
    const li = el("li"), d = el("div"), a = el("a", label(r), { href: hash(r) });
    a.onclick = (e) => { e.preventDefault(); open(r); };
    d.append(a, el("small", (label(r) === dates(r) ? "" : dates(r) + ". ") + "Saved " + new Date(r.saved).toLocaleDateString()));
    const b = el("button", "Delete", { type: "button", className: "btn" });
    b.setAttribute("aria-label", "Delete " + label(r));
    b.onclick = () => {
      const gone = shelf.take(box, KEY, r.id);
      if (shown && shown.id === r.id) shown.id = null;
      stock();
      if (gone) tell(`Deleted ${label(r)}.`, "Undo", () => { shelf.back(box, KEY, gone); if (shown && !shown.id && same(shown, r)) shown.id = r.id; stock(); });
    };
    li.append(d, b);
    return li;
  }));
  return list;
}
function open(r) {
  shown = { ...r };
  history.pushState({ dates: r.dates, ...(r.who ? { who: r.who } : {}) }, "", here());
  $("notice").hidden = true;
  draw();
  scrollTo(0, 0);
  $("title").focus({ preventScroll: true });
}
// The address bar does not keep a reading: it is taken out of the link, and the browser
// remembers it for this page's back button and for loading it again.
const here = () => location.pathname + location.search;
function arrive() {
  const t = location.hash.slice(1), got = unpack(t);
  if (t && !got && !/^[0-9A-Z]{8,}$/.test(t)) return;           // a place on this page
  if (got) history.replaceState({ dates: got.dates, ...(goodName(got.who) ? { who: got.who } : {}) }, "", here());
  const r = got || !t ? history.state : null;
  shown = null;
  $("notice").hidden = true;
  if (r && Array.isArray(r.dates) && valid(r.dates, r)) shown = (box && shelf.read(box, KEY).find((s) => s && Array.isArray(s.dates) && valid(s.dates, s) && same(s, r))) || { id: null, name: "", ...r };
  else if (t) tell("That link does not hold a reading. Part of it may be missing.");
  draw();
}

$("keep").onsubmit = (e) => {
  e.preventDefault();
  try {
    shown = shelf.put(box, KEY, { ...shown, name: $("name").value });
    draw();
    stock();
    tell("Saved on this device.");
  } catch { tell("This browser will not store anything for this page, so the report cannot be saved. You can still print it, or copy the link."); }
};
$("print").onclick = () => print();
document.querySelectorAll("[data-voice]").forEach((b) => { b.onclick = () => { voice = +b.dataset.voice; draw(); }; });
$("dates").onsubmit = (e) => {
  e.preventDefault();
  const list = [$("one").value, $("two").value].filter(Boolean).map((t) => t.replaceAll("-", ""));
  if (!list.length || !valid(list)) return tell("Those dates are outside the cartridge's, which go from 1900 to 2099.");
  const who = $("called").value.normalize("NFD").replace(/[\u0300-\u036f'.\u2019]/g, "").toUpperCase().trim();
  if (who && !goodName(who)) return tell("The cartridge knows the letters A to Z, a dash and a space, and a name of 24 at most.");
  open({ id: null, dates: list, name: "", ...(who ? { who } : {}) });
};
$("export").onclick = () => {
  const list = stock(), a = el("a", "", { download: `numeron-reports-${new Date().toISOString().slice(0, 10)}.json` });
  a.href = URL.createObjectURL(new Blob([shelf.pack(KEY, list, written)], { type: "application/json" }));
  a.click();
  setTimeout(() => URL.revokeObjectURL(a.href), 10000);
};
$("import").onclick = () => $("file").click();
$("file").onchange = async () => {
  const f = $("file").files[0];
  $("file").value = "";
  if (!f) return;
  try {
    const n = shelf.merge(box, KEY, await f.text(), valid);
    stock();
    tell(`${n.added} added` + (n.had ? `, ${n.had} already here` : "") + (n.bad ? `, ${n.bad} could not be read` : "") + ".");
  } catch { tell("That file is not an archive from this page, or the browser will not store it. Nothing was changed."); }
};
addEventListener("hashchange", arrive);
addEventListener("popstate", arrive);
arrive();
stock();

$("copy").addEventListener("click", () => {
  const link = location.origin + location.pathname + new URL($("big").href).hash;
  const say = (t) => { $("copied").textContent = t; };
  if (!navigator.clipboard) return say("Copy this: " + link);
  navigator.clipboard.writeText(link).then(() => say("Copied."), () => say("Copy this: " + link));
});
