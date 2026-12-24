// The cartridge's sums, in the browser. tools/model.py and tools/pairs.py are
// the same in Python, and tests/test_report.mjs compares the two.
import T from "./data.js";

export const CARDS = T.cards, SYSTEMS = T.systems;
const MASTERS = [11, 22, 33], add = (list) => list.reduce((a, b) => a + b, 0);

// "19870714" as [year, month, day], or null if the cartridge has no such day
export function parse(t) {
  const m = /^(\d{4})(\d\d)(\d\d)$/.exec(t);
  if (!m) return null;
  const [y, mo, d] = m.slice(1).map(Number);
  if (y < 1900 || y > 2099 || mo < 1 || mo > 12 || d < 1 || d > new Date(Date.UTC(y, mo, 0)).getUTCDate()) return null;
  return [y, mo, d];
}
// A name as the cartridge has it: up to 24 letters, dashes and spaces, and one letter at least
export const goodName = (s) => typeof s === "string" && /^[A-Z -]{1,24}$/.test(s) && /[A-Z]/.test(s);

export function reduce(n, stop = []) {      // every total from n down to one digit
  const out = [n];
  while (n > 9 && !stop.includes(n)) out.push(n = add([...String(n)].map(Number)));
  return out;
}
export function lifePath([y, m, d]) {       // the number, and the four sums as they are written
  const day = reduce(d), month = reduce(m), year = [y, ...reduce(add([...String(y)].map(Number)))];
  const three = [day, month, year].map((c) => c.at(-1)), last = reduce(add(three), MASTERS);
  return { number: last.at(-1), chains: [day.join(">"), month.join(">"), year.join(">"), three.join("+") + ">" + last.join(">")] };
}
export const words = (voice, n) => T.words[voice][T.numbers.indexOf(n)];    // one for each card

export function together(a, b) {            // two numbers added, each step as [a, b, a + b]
  const out = [[a, b, a + b]];
  for (let n = a + b; n > 9 && !MASTERS.includes(n); n = out.at(-1)[2]) out.push([Math.floor(n / 10), n % 10, Math.floor(n / 10) + n % 10]);
  const lo = Math.min(a, b), hi = Math.max(a, b), n = out.at(-1)[2];
  const clash = T.clash.some(([x, y]) => x === lo && y === hi);
  return { number: n, sums: out, kind: a === b ? "same" : clash ? "clash" : "neither",
    verdict: a === b ? "Two of a kind!" : clash ? "These numbers clash" : "No clash here",
    words: [T.pairs[T.numbers.indexOf(hi)][T.numbers.indexOf(lo)], T.together[T.every.indexOf(n)]] };
}

export function nameNumbers(name) {
  const all = [...name].filter((c) => c >= "A" && c <= "Z").map((c) => c.charCodeAt(0) - 65);
  const isVowel = (i) => [0, 4, 8, 14, 20].includes(i), plain = (i) => i % 9 + 1;
  const total = (list, worth = plain) => reduce(add(list.map(worth)), MASTERS).at(-1);
  const three = [total(all), total(all.filter(isVowel)), total(all.filter((i) => !isVowel(i)))];
  const other = total(all, (i) => plain(i) * 10 ** Math.floor(i / 9));
  return { three, five: [three[0], total(all, (i) => +T.chaldean[i]), other, three[0], other],
    words: three.map((n, card) => n ? T.nameWords[card][T.every.indexOf(n)] : card === 1 ? T.noVowels : T.noConsonants) };
}

// The giant number, 36 rows of 32 dots a digit
export const giant = (n) => T.giant[0].map((_, r) => [...String(n)].flatMap((d) => [...T.giant[+d][r]].flatMap((h) => [8, 4, 2, 1].map((b) => (parseInt(h, 16) & b ? 1 : 0)))));
// A wave with as many ups and downs as the number, though 11 has two and 22 has four
export const wave = (n, x) => Math.sin(2 * Math.PI * x * ({ 11: 2, 22: 4 }[n] || n) / 96);
