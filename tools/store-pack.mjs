// Packs "FrameShell tabs" for the Edge and Chrome stores from the text in helium.inc, so both ways to install it are the same extension.
// node tools/store-pack.mjs, from the folder of helium.inc
import fs from 'fs'; import { execFileSync } from 'child_process';
const s = fs.readFileSync('helium.inc', 'utf8').replace(/\r\n/g, '\n');
const raw = (name) => s.slice(s.indexOf('R"js(', s.indexOf(name)) + 5, s.indexOf(')js"', s.indexOf(name)));
const m = JSON.parse(raw('kTabManifest[]') + '"}');
delete m.key;  // the stores give their own
m.icons = Object.fromEntries([16, 48, 128].map(n => [n, `icon${n}.png`]));
m.action.default_icon = m.icons;
const dir = 'store/pack', zip = `store/frameshell-tabs-${m.version}.zip`;
fs.rmSync(dir, { recursive: true, force: true }); fs.mkdirSync(dir); fs.rmSync(zip, { force: true });
fs.writeFileSync(`${dir}/manifest.json`, JSON.stringify(m, null, 2) + '\n');
fs.writeFileSync(`${dir}/tabs.js`, raw('kTabScript[]'));
for (const n of [16, 48, 128]) fs.copyFileSync(`store/icons/icon${n}.png`, `${dir}/icon${n}.png`);
execFileSync('C:/Windows/System32/tar.exe', ['-a', '-cf', `../${zip.slice(6)}`, 'manifest.json', 'tabs.js', 'icon16.png', 'icon48.png', 'icon128.png'], { cwd: dir });
fs.rmSync(dir, { recursive: true });
console.log(zip);
