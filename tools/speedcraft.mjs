// node tools/speedcraft.mjs <folder of the my-video-speed repo>   ->   speedcraft.inc, the extension settings.exe carries
import fs from "node:fs";
const root = process.argv[2], files = [];
const walk = d => { for (const e of fs.readdirSync(`${root}/${d}`, { withFileTypes: true })) {
  const p = d ? `${d}/${e.name}` : e.name;
  if (e.isDirectory()) walk(p); else files.push(p);
} };
for (const d of ["content", "icons", "options", "popup", "shared"]) walk(d);
files.push("background.js", "manifest.json");
const out = ["// SpeedCraft (video speed control) as files, written by tools/speedcraft.mjs. Do not edit."];
files.forEach((f, i) => out.push(`static const unsigned char kSc${i}[] = {${[...fs.readFileSync(`${root}/${f}`)].join(",")}};`));
out.push("static const struct { PCWSTR name; const unsigned char* data; DWORD size; } kSpeedCraft[] = {",
  ...files.map((f, i) => `    {L"${f.replace(/\//g, "\\\\")}", kSc${i}, sizeof(kSc${i})},`), "};");
fs.writeFileSync("speedcraft.inc", out.join("\n") + "\n");
console.log(files.length, "files");
