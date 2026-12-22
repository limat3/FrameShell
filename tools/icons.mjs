// Makes icons.inc: the bar's icon sets as plain path strings. Run by hand (node tools/icons.mjs) when a set changes; the build only reads the result.
import { writeFileSync } from 'node:fs';
const slots = 'mic micOff volHigh volLow volMute caf wifi bt bri play pause prev next timer dnd tray cpu net launch ai meet wall game search power ram disk temp watt sun partly cloud fog rain snow storm'.split(' ');
const G = 'https://gitlab.gnome.org/GNOME/adwaita-icon-theme/-/raw/master/Adwaita/symbolic/';
// px: the size the whole drawing box gets on the bar. Names are "icon" of the set, or "set:icon"; | gives a second choice.
const sets = {
  macos: { from: 'f7', px: 23, icons: 'mic_fill mic_slash_fill speaker_3_fill speaker_1_fill speaker_slash_fill ph:coffee-fill wifi ph:bluetooth-bold sun_max_fill play_fill pause_fill backward_fill forward_fill timer moon_fill chevron_up ph:cpu-fill arrow_up_arrow_down square_grid_2x2_fill sparkles videocam_fill|video_camera_solid photo_fill gamecontroller_fill search power memorychip|ph:memory-fill ph:hard-drive-fill thermometer bolt_fill sun_max_fill cloud_sun_fill cloud_fill cloud_fog_fill cloud_rain_fill cloud_snow_fill cloud_bolt_fill' },
  hyprland: { from: 'mdi', px: 21, icons: 'microphone microphone-off volume-high volume-medium volume-off coffee wifi bluetooth brightness-6 play pause skip-previous skip-next timer-outline weather-night chevron-up cpu-64-bit swap-vertical view-grid creation video image gamepad-variant magnify power ph:memory-fill harddisk thermometer flash weather-sunny weather-partly-cloudy weather-cloudy weather-fog weather-pouring weather-snowy weather-lightning' },
  arch: { from: 'fa6-solid', px: 16, icons: 'microphone microphone-slash volume-high volume-low volume-xmark mug-hot wifi fa6-brands:bluetooth-b sun play pause backward-step forward-step stopwatch moon chevron-up microchip arrow-right-arrow-left table-cells-large wand-magic-sparkles video image gamepad simple-icons:archlinux power-off memory hard-drive temperature-half bolt sun cloud-sun cloud smog cloud-showers-heavy snowflake cloud-bolt' },
  gnome: { from: 'gnome', px: 17, icons: 'status/microphone-sensitivity-high status/microphone-sensitivity-muted status/audio-volume-high status/audio-volume-low status/audio-volume-muted ph:coffee-fill status/network-wireless-signal-excellent status/bluetooth-active status/display-brightness actions/media-playback-start actions/media-playback-pause actions/media-skip-backward actions/media-skip-forward actions/document-open-recent|status/alarm status/weather-clear-night ui/pan-up ph:cpu-fill status/network-transmit-receive actions/view-app-grid|actions/view-grid ph:sparkle-fill devices/camera-web|devices/camera-video mimetypes/image-x-generic devices/input-gaming actions/system-search|actions/edit-find actions/system-shutdown ph:memory-fill devices/drive-harddisk ph:thermometer-simple-fill ph:lightning-fill status/weather-clear status/weather-few-clouds status/weather-overcast status/weather-fog status/weather-showers status/weather-snow status/weather-storm' },
  phosphor: { from: 'ph', px: 22, icons: 'microphone-bold microphone-slash-bold speaker-high-bold speaker-low-bold speaker-x-bold coffee-bold wifi-high-bold bluetooth-bold sun-bold play-bold pause-bold skip-back-bold skip-forward-bold timer-bold moon-bold caret-up-bold cpu-bold arrows-down-up-bold squares-four-bold sparkle-bold video-camera-bold image-bold game-controller-bold magnifying-glass-bold power-bold memory-bold hard-drive-bold thermometer-bold lightning-bold sun-bold cloud-sun-bold cloud-bold cloud-fog-bold cloud-rain-bold cloud-snow-bold cloud-lightning-bold' },
  lucide: { from: 'lucide', px: 20, icons: 'mic mic-off volume-2 volume-1 volume-x coffee wifi bluetooth sun play pause skip-back skip-forward timer moon chevron-up cpu arrow-down-up layout-grid sparkles video image gamepad-2 search power memory-stick hard-drive thermometer zap sun cloud-sun cloud cloud-fog cloud-rain cloud-snow cloud-lightning' },
  material: { from: 'material-symbols', px: 22, icons: 'mic-rounded mic-off-rounded volume-up-rounded volume-down-rounded volume-off-rounded local-cafe-rounded|coffee-rounded wifi-rounded bluetooth-rounded brightness-5-rounded|light-mode-rounded play-arrow-rounded pause-rounded skip-previous-rounded skip-next-rounded timer-rounded dark-mode-rounded keyboard-arrow-up-rounded memory-rounded swap-vert-rounded grid-view-rounded auto-awesome-rounded|auto-awesome videocam-rounded image-rounded sports-esports-rounded search-rounded power-settings-new-rounded memory-alt-rounded hard-drive-rounded thermostat-rounded bolt-rounded sunny-rounded partly-cloudy-day-rounded cloud foggy-rounded|foggy rainy-rounded|rainy weather-snowy-rounded|weather-snowy thunderstorm-rounded' },
  pixel: { from: 'pixelarticons', px: 24, icons: 'mic mic-off volume-3 volume-1 volume-x coffee wifi bluetooth sun play pause prev|skip-back next|skip-forward clock moon chevron-up cpu sort-vertical grid sparkles video image gamepad search power memory-stick server thermometer zap sun cloud-sun cloud cloud drop snowflake zap' },
};
const want = {}, got = {};
for (const s of Object.values(sets)) s.list = s.icons.split(' ').map(x => x.split('|').map(n => n.includes(':') ? n : s.from + ':' + (s.from === 'f7' ? n.replaceAll('_', '-') : n)));
for (const n of Object.values(sets).flatMap(s => s.list.flat())) { const [p, i] = n.split(':'); (want[p] ??= new Set()).add(i); }
await Promise.all(Object.entries(want).map(async ([p, names]) => {
  if (p === 'gnome') return Promise.all([...names].map(async i => { const r = await fetch(G + i + '-symbolic.svg'); if (!r.ok) return; const t = await r.text(); const v = /viewBox="([^"]+)"/.exec(t)?.[1].split(/[\s,]+/).map(Number) ?? [0, 0, +/width="([\d.]+)/.exec(t)[1], +/height="([\d.]+)/.exec(t)[1]]; got['gnome:' + i] = { body: t, box: v }; }));
  const j = await (await fetch(`https://api.iconify.design/${p}.json?icons=${[...names].join(',')}`)).json();
  for (const i of names) { const a = j.aliases?.[i], d = j.icons[a?.parent ?? i]; if (d) got[p + ':' + i] = { body: d.body, box: [d.left ?? 0, d.top ?? 0, d.width ?? j.width ?? 16, d.height ?? j.height ?? 16] }; }
}));
// any path -> absolute M L C A Z
function norm(d, f) {
  const t = d.match(/[a-zA-Z]|[-+]?(?:\d+\.?\d*|\.\d+)(?:e[-+]?\d+)?/gi) ?? [], n = { M: 2, L: 2, H: 1, V: 1, C: 6, S: 4, Q: 4, T: 2, A: 7, Z: 0 };
  let out = '', i = 0, c = '', x = 0, y = 0, sx = 0, sy = 0, px = 0, py = 0, last = '';
  const raw = d, args = [];  // arc flags may be glued together ("a1 1 0 012 2"): read those by hand
  const re = /([a-zA-Z])([^a-zA-Z]*)/g; let m;
  const num = /^[\s,]*([-+]?(?:\d+\.?\d*|\.\d+)(?:e[-+]?\d+)?)/i, flag = /^[\s,]*([01])/;
  const P = (a, b) => f(a, b).map(v => +v.toFixed(2)).join(' ');
  while ((m = re.exec(raw.replace(/e([-+]?\d)/gi, 'E$1').replace(/(\d)E/g, '$1e')))) {
    c = m[1]; if (c === 'e') throw Error('exponent'); let s = m[2]; const U = c.toUpperCase(), rel = c !== U; let first = true;
    do {
      const a = []; for (let k = 0; k < n[U]; k++) { const q = (U === 'A' && (k === 3 || k === 4) ? flag : num).exec(s); if (!q) throw Error('path ' + d.slice(0, 60)); a.push(+q[1]); s = s.slice(q[0].length); }
      const X = v => rel ? x + v : v, Y = v => rel ? y + v : v; let C = U;
      if (U === 'M') { x = X(a[0]); y = Y(a[1]); if (first) { out += 'M' + P(x, y); sx = x; sy = y; } else out += 'L' + P(x, y); }
      else if (U === 'L') { [x, y] = [X(a[0]), Y(a[1])]; out += 'L' + P(x, y); }
      else if (U === 'H') { x = X(a[0]); out += 'L' + P(x, y); } else if (U === 'V') { y = Y(a[0]); out += 'L' + P(x, y); }
      else if (U === 'Z') { out += 'Z'; x = sx; y = sy; }
      else if (U === 'A') { const e = [X(a[5]), Y(a[6])]; out += `A${+(a[0] * f.s).toFixed(2)} ${+(a[1] * f.s).toFixed(2)} ${a[2]} ${a[3]} ${a[4]} ` + P(...e); [x, y] = e; }
      else {
        let p1, p2, e;
        if (U === 'C') { p1 = [X(a[0]), Y(a[1])]; p2 = [X(a[2]), Y(a[3])]; e = [X(a[4]), Y(a[5])]; }
        else if (U === 'S') { p1 = 'CS'.includes(last) && last ? [2 * x - px, 2 * y - py] : [x, y]; p2 = [X(a[0]), Y(a[1])]; e = [X(a[2]), Y(a[3])]; }
        else { const q = U === 'Q' ? [X(a[0]), Y(a[1])] : 'QT'.includes(last) && last ? [2 * x - px, 2 * y - py] : [x, y]; e = U === 'Q' ? [X(a[2]), Y(a[3])] : [X(a[0]), Y(a[1])]; p1 = [x + 2 / 3 * (q[0] - x), y + 2 / 3 * (q[1] - y)]; p2 = [e[0] + 2 / 3 * (q[0] - e[0]), e[1] + 2 / 3 * (q[1] - e[1])]; px = q[0]; py = q[1]; }
        if (U === 'C' || U === 'S') [px, py] = p2;
        out += 'C' + P(...p1) + ' ' + P(...p2) + ' ' + P(...e); [x, y] = e;
      }
      last = C; first = false;
    } while (n[U] && num.test(s));
  }
  return out;
}
let inc = '// Made by tools/icons.mjs; do not edit. Licences: THIRD-PARTY.md\n// {stroke width (0: filled), even-odd filling, path}: absolute M L C A Z in pixels around the icon\'s centre\n', bad = 0;
for (const [name, s] of Object.entries(sets)) {
  inc += `{  // ${name}\n`;
  s.list.forEach((alts, k) => {
    const id = alts.find(a => got[a]); if (!id) { console.log('MISSING', name, slots[k], alts.join(' ')); bad++; inc += '{0, 0, ""},\n'; return; }
    if (id !== alts[0]) console.log('second choice', name, slots[k], id);
    const { body, box } = got[id], big = id.startsWith("fa6") ? box[3] : Math.max(box[2], box[3]), own = id.startsWith('ph:') ? 21 : id.startsWith('simple-icons:') ? 18 : s.px, z = own / big;
    const f = (x, y) => [(x - box[0] - box[2] / 2) * z, (y - box[1] - box[3] / 2) * z]; f.s = z;
    const at = (e, a) => new RegExp(`\\s${a}="([^"]*)"`).exec(e)?.[1], N = (e, a) => +(at(e, a) ?? 0);
    if (/transform=|<mask|<clipPath|opacity=|<use/.test(body.replace(/<defs[\s\S]*?<\/defs>/g, ''))) console.log('look at', id, body.match(/(transform|opacity)="[^"]*"|<mask|<clipPath|<use/g)?.join(' '));
    let d = ''; const stroke = /stroke="currentColor"/.test(body);
    for (const e of body.replace(/<defs[\s\S]*?<\/defs>/g, '').match(/<(path|circle|ellipse|rect|line|polyline|polygon)\b[^>]*>/g) ?? []) {
      if (/fill="none"/.test(e) && !stroke) continue;
      const tag = /<(\w+)/.exec(e)[1]; let q;
      if (tag === 'path') q = at(e, 'd');
      else if (tag === 'circle' || tag === 'ellipse') { const x = N(e, 'cx'), y = N(e, 'cy'), rx = N(e, 'r') || N(e, 'rx'), ry = N(e, 'r') || N(e, 'ry'); q = `M${x - rx} ${y}A${rx} ${ry} 0 0 1 ${x + rx} ${y}A${rx} ${ry} 0 0 1 ${x - rx} ${y}Z`; }
      else if (tag === 'rect') { const x = N(e, 'x'), y = N(e, 'y'), w = N(e, 'width'), h = N(e, 'height'), r = Math.min(N(e, 'rx') || N(e, 'ry'), w / 2, h / 2); q = r ? `M${x + r} ${y}H${x + w - r}A${r} ${r} 0 0 1 ${x + w} ${y + r}V${y + h - r}A${r} ${r} 0 0 1 ${x + w - r} ${y + h}H${x + r}A${r} ${r} 0 0 1 ${x} ${y + h - r}V${y + r}A${r} ${r} 0 0 1 ${x + r} ${y}Z` : `M${x} ${y}H${x + w}V${y + h}H${x}Z`; }
      else if (tag === 'line') q = `M${N(e, 'x1')} ${N(e, 'y1')}L${N(e, 'x2')} ${N(e, 'y2')}`;
      else q = 'M' + at(e, 'points') + (tag === 'polygon' ? 'Z' : '');
      d += norm(q, f);
    }
    if (!d) { console.log('EMPTY', id); bad++; }
    inc += `{${stroke ? +(2 * z).toFixed(2) + 'f' : 0}, ${/evenodd/.test(body) ? 1 : 0}, "${d}"},  // ${slots[k]}: ${id}\n`;
  });
  inc += '},\n';
}
writeFileSync(new URL('../icons.inc', import.meta.url), inc);
console.log(`${Object.keys(sets).length} sets of ${slots.length}, ${inc.length} bytes, ${bad} missing`);
