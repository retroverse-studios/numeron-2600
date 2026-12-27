// What a link holds after the #: one birthday or two, and perhaps a name,
// scrambled as tools/qr.py and the cartridge do it. Three symbols picked by
// chance go first. Then each has the scrambled one before it and the one three
// before added, and goes round at 36. This keeps a link from being read at a
// glance. It is not a lock: whoever has the link can open it.
const N = 36, LETTERS = "ABCDEFGHIJKLMNOPQRSTUVWXYZ- ";
const chance = () => [...crypto.getRandomValues(new Uint8Array(3))].map((v) => v % N);

export function pack(dates, who = "", key = chance()) {
  const out = [...key];
  for (const v of [dates.length - 1, ...[...dates.join("")].map(Number), ...[...who].map((c) => LETTERS.indexOf(c))]) out.push((v + out.at(-1) + out.at(-3)) % N);
  return out.map((v) => v.toString(N)).join("").toUpperCase();
}

export function unpack(text) {              // { dates, who }, or null if it is not a link's
  if (!/^[0-9A-Z]{12,44}$/.test(text)) return null;
  const c = [...text].map((s) => parseInt(s, N)), v = c.slice(3).map((s, i) => (s - c[i + 2] - c[i] + 2 * N) % N);
  const end = 9 + 8 * v[0], digits = v.slice(1, end), letters = v.slice(end);
  if (v[0] > 1 || v.length < end || digits.some((d) => d > 9) || letters.some((l) => l >= LETTERS.length)) return null;
  return { dates: digits.join("").match(/.{8}/g), who: letters.map((l) => LETTERS[l]).join("") };
}
