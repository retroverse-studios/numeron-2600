// The web page's report against the cartridge's Python: sums and words.
//   node tests/test_report.mjs [HOW MANY PEOPLE]
import { execFileSync } from "node:child_process";
import { dirname, join } from "node:path";
import { fileURLToPath } from "node:url";
import { parse, goodName, lifePath, words, together, nameNumbers } from "../site/report/numbers.js";
import { pack as makeLink, unpack } from "../site/report/link.js";
import { put, take, read, merge, pack, MOST } from "../site/report/shelf.js";

const root = join(dirname(fileURLToPath(import.meta.url)), "..");
const cases = JSON.parse(execFileSync("python3", ["tools/web_data.py", "--cases", process.argv[2] || "2000"], { cwd: root, maxBuffer: 1 << 28 }));
const wrong = { sums: [], words: [], pairs: [], names: [] }, same = (a, b) => JSON.stringify(a) === JSON.stringify(b), up = (l) => l.map((t) => t.toUpperCase());
for (const c of cases) {
  const { number, chains } = lifePath(parse(c.date)), p = together(number, lifePath(parse(c.with)).number), n = nameNumbers(c.name);
  if (number !== c.number || !same(chains, c.chains)) wrong.sums.push(c.date);
  for (const v of [0, 1]) if (!same(up(words(v, number)), c.words[v])) wrong.words.push(c.date);
  if (!same([p.sums, p.verdict.toUpperCase(), up(p.words)], [c.sums, c.verdict, c.pair])) wrong.pairs.push(c.date);
  if (!goodName(c.name) || !same([n.three, n.five, up(n.words)], [c.three, c.five, c.nameWords])) wrong.names.push(c.name);
}
let ok = true;
const say = (good, text) => { ok &&= good; console.log((good ? "  ok    " : "  FAIL  ") + text); };
for (const [k, w] of Object.entries(wrong)) say(!w.length, `${k} for ${cases.length} people ${w.slice(0, 3)}`);
say(["19870231", "18991231", "21000101", "19000229", "1987071", "abcdefgh", "20001301"].every((t) => !parse(t)) && parse("20000229"), "days that never were are refused");
say(["", "- -", "ada", "A".repeat(25), "<B>", 5].every((t) => !goodName(t)) && goodName("ADA-MAY L"), "names the cartridge cannot have are refused");

// the links, against tools/qr.py
const made = JSON.parse(execFileSync("python3", ["-c", `
import json, random, sys
sys.path.insert(0, "tools")
import qr
r = random.Random(7)
out = []
for i in range(400):
    dates = ["%d%02d%02d" % (r.randrange(1900, 2100), r.randrange(1, 13), r.randrange(1, 29)) for _ in range(1 + i % 2)]
    who, key = "".join(r.choice(qr.LETTERS) for _ in range(i % 25)), [r.randrange(36) for _ in range(3)]
    out.append([dates, who, key, qr.message("".join(dates), who, key)])
print(json.dumps(out))`], { cwd: root }));
say(made.every(([dates, who, key, text]) => makeLink(dates, who, key) === text && same(unpack(text), { dates, who })), `${made.length} links are scrambled as the cartridge does it, and come back`);
say(new Set(Array.from({ length: 50 }, () => makeLink(["19870714"], "ADA"))).size > 45, "a link is another one each time");
say(["", "19870714", "19870714ADA", "MAIN", "main", "A".repeat(45), "00001AIQ0PG", "0002AIQ0PGK0", made[1][3].slice(0, 15), "<B>19870714AAA"].every((t) => !unpack(t)), "what is not a link is refused");

// the shelf, with a stand-in for the browser's storage
const box = { m: {}, getItem(k) { return this.m[k] ?? null; }, setItem(k, v) { this.m[k] = String(v); } }, valid = (d, r) => d.every(parse) && (!r || !r.who || goodName(r.who));
const a = put(box, "t", { dates: ["19870714"], name: "Ada" }), b = put(box, "t", { dates: ["19620204", "19870714"], name: "" });
say(same(read(box, "t").map((r) => r.id), [b.id, a.id]) && a.id !== b.id, "saved reports are listed, the newest first");
put(box, "t", { ...a, name: "Ada L" });
say(read(box, "t").length === 2 && read(box, "t").find((r) => r.id === a.id).name === "Ada L", "saving again changes the one there");
const file = pack("t", read(box, "t"), (r) => "words for " + r.dates);
say(take(box, "t", a.id) && read(box, "t").length === 1, "one is deleted");
say(same(merge(box, "t", file, valid), { added: 1, had: 1, bad: 0 }) && read(box, "t").length === 2, "the archive brings it back, and nothing twice");
const evil = JSON.stringify({ reports: [{ id: 5, dates: ["19870714"] }, { id: "x", dates: ["99999999"] }, { id: "y", dates: ["19870714"], name: "n".repeat(500), extra: "<b>" }, { id: "z", dates: ["19870714"], who: "<B>" }, null] });
const got = merge(box, "t", evil, valid), y = read(box, "t").find((r) => r.id === "y");
say(got.added === 1 && got.bad === 4 && y.name.length <= MOST && !("extra" in y), "an archive's bad lines are left out");
let threw = 0;
for (const t of ["not a file", "{}", "[]"]) try { merge(box, "t", t, valid); } catch { threw++; }
say(threw === 3, "a file that is not an archive is refused");
box.m.t = "broken{";
say(read(box, "t").length === 0, "storage that cannot be read is an empty shelf");
process.exit(ok ? 0 : 1);
