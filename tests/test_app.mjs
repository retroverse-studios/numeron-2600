// The model's life path against the NUMERON app's own, for every day from 1900 to 2099.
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
process.exit(bad ? 1 : 0);
