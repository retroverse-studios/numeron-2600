// The model against the NUMERON app's own code: the life path of every day from 1900 to 2099,
// and 20,000 made-up names in all five systems.
//   node tests/test_app.mjs
// The app's TypeScript is stripped of its types by Node and read from ../numeron.
import { execFileSync } from 'node:child_process';
import { registerHooks } from 'node:module';
import { dirname, join } from 'node:path';
import { fileURLToPath } from 'node:url';

registerHooks({                         // the app's files import each other as .js
  resolve(name, context, next) {
    return next(name.startsWith('.') && name.endsWith('.js') && context.parentURL?.includes('/packages/core/src/')
      ? name.replace(/\.js$/, '.ts') : name, context);
  },
});
const root = join(dirname(fileURLToPath(import.meta.url)), '..');
const { lifePath } = await import(join(root, '../numeron/packages/core/src/systems/pythagorean.ts'));
const lines = execFileSync('python3', ['-c', `
import datetime, sys
sys.path.insert(0, 'tools')
from model import life_path
d = datetime.date(1900, 1, 1)
while d.year < 2100:
    print(d, life_path(d.year, d.month, d.day)[0])
    d += datetime.timedelta(1)
`], { cwd: root, encoding: 'utf8', maxBuffer: 1 << 24 }).trim().split('\n');
let bad = 0;
for (const line of lines) {
  const [date, n] = line.split(' ');
  if (lifePath(date).value !== Number(n) && bad++ < 5) console.log(`FAIL ${date}: the model says ${n}, the app ${lifePath(date).value}`);
}
console.log(`${lines.length} days, ${bad} different`);

const load = (n) => import(join(root, `../numeron/packages/core/src/systems/${n}.ts`));
const systems = await Promise.all(['pythagorean', 'chaldean', 'kabbalistic', 'loshu', 'abjad'].map(load));
const names = execFileSync('python3', ['-c', `
import random, sys
sys.path.insert(0, 'tools')
from model import name_numbers
rnd = random.Random(2600)
for i in range(20000):
    n = rnd.randint(1, 24)
    name = ''.join(rnd.choice(('ABCDEFGHIJKLMNOPQRSTUVWXYZ -', 'AEIOU', 'BCDFGHJKLMNPQRSTVWXYZ', 'ETAOINSHR LDU')[i % 4]) for _ in range(n))
    if any(c.isalpha() for c in name):
        a, b = name_numbers(name)
        print(name, *a, *b, sep=',')
`], { cwd: root, encoding: 'utf8', maxBuffer: 1 << 24 }).trim().split('\n');
let wrong = 0;
for (const line of names) {
  const [name, ...want] = line.split(',');
  const p = systems[0];
  const got = [p.expression(name), p.soulUrge(name), p.personality(name), ...systems.map((s) => s.expression(name))].map((r) => r.value);
  if (got.join() !== want.join() && wrong++ < 5) console.log(`FAIL ${name}: the model says ${want}, the app ${got}`);
}
console.log(`${names.length} names, ${wrong} different`);
process.exit(bad || wrong ? 1 : 0);
