// Plays the built EBOOT.PBP in PPSSPP through the console buttons, up to a real win: node tests/e2e.mjs
// It emulates a PSP-1000, the model with the least memory, and runs from its own copy in build/e2e, so your PPSSPP settings and saves are not touched.
import {spawn} from 'child_process'; import fs from 'fs'; import path from 'path'; import {fileURLToPath} from 'url';

const root = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..'), out = path.join(root, 'build/e2e'), PORT = 38815;
const BASE = 0x08804000;                                   // PPSSPP loads a relocatable program here
const LOGO = 0, LANGUAGE = 1, MENU = 2, GAME = 3, PAUSE = 4, WIN = 5, ABOUT = 6;
const sleep = ms => new Promise(r => setTimeout(r, ms));

function emulator() {
  if (process.env.PPSSPP) return process.env.PPSSPP;
  const winget = path.join(process.env.LOCALAPPDATA || '', 'Microsoft/WinGet/Packages');
  const found = fs.existsSync(winget) ? fs.readdirSync(winget).filter(n => n.startsWith('PPSSPPTeam.PPSSPP')).map(n => path.join(winget, n)) : [];
  for (const p of [...found, 'C:/Program Files/PPSSPP']) if (fs.existsSync(path.join(p, 'PPSSPPWindows64.exe'))) return p;
  throw Error('PPSSPP not found: winget install PPSSPPTeam.PPSSPP, or set the PPSSPP variable to its folder');
}

const symbols = Object.fromEntries(fs.readFileSync(path.join(root, 'build/symbols.txt'), 'latin1').split('\n').map(l => l.trim().split(' ')).filter(p => p.length === 3).map(p => [p[2], BASE + parseInt(p[0], 16)]));
let ws, ticket = 0, passes = 0, fails = 0, child; const waiting = new Map();
const check = (ok, what) => { ok ? passes++ : fails++; console.log((ok ? 'PASS ' : 'FAIL ') + what); };
const ask = (event, data = {}) => new Promise((ok, no) => { const t = String(++ticket); waiting.set(t, {ok, no, event}); ws.send(JSON.stringify({event, ticket: t, ...data})); });
const read = async (name, size) => { if (!symbols[name]) throw Error('no symbol ' + name); return Buffer.from((await ask('memory.read', {address: symbols[name], size})).base64, 'base64'); };
const int = async name => (await read(name, 4)).readInt32LE(0);
const mode = () => int('gameMode'), moves = () => int('_ZN10GameEngine9moveCountE'), clock = () => int('_ZN10GameEngine9elapsedMsE');
const press = async (button, after = 120) => { await ask('input.buttons.press', {button, duration: 3}); await sleep(after); };
const until = async (want, ms = 5000) => { for (const end = Date.now() + ms; Date.now() < end; await sleep(20)) if (await want()) return true; return false; };
async function board() {                                   // tile number in every cell, 0 is empty
  const b = await read('_ZN10GameEngine5TilesE', 256), cells = Array(16).fill(-1);
  for (let i = 0; i < 16; i++) cells[b.readInt32LE(i*16 + 4)*4 + b.readInt32LE(i*16)] = i; return cells;
}
async function shot(name) {                                // the emulator gives pictures only while it is stopped
  ws.send('{"event":"cpu.stepping"}'); while (!(await ask('cpu.status')).stepping) await sleep(3);
  const r = await ask('gpu.buffer.screenshot', {type: 'uri'}); fs.writeFileSync(path.join(out, name + '.png'), Buffer.from(r.uri.split(',')[1], 'base64'));
  ws.send('{"event":"cpu.resume"}'); while ((await ask('cpu.status')).stepping) await sleep(3);
}

const WAYS = [['left', 1, 0], ['right', -1, 0], ['up', 0, 1], ['down', 0, -1]];
function solve(start) {                                    // greedy best-first search: not the shortest way, but a quick one
  const far = c => c.reduce((n, t, i) => t ? n + Math.abs((t - 1 & 3) - (i & 3)) + Math.abs((t - 1 >> 2) - (i >> 2)) : n, 0);
  const buckets = [], seen = new Set([start.join()]), add = n => (buckets[n.f] ||= []).push(n); add({c: start, g: 0, f: far(start)*4});
  for (;;) {
    const n = buckets.find(b => b?.length).pop(); if (!far(n.c)) { const keys = []; for (let k = n; k.from; k = k.from) keys.unshift(k.key); return keys; }
    const e = n.c.indexOf(0);
    for (const [key, dx, dy] of WAYS) {
      const x = (e & 3) + dx, y = (e >> 2) + dy; if (x < 0 || x > 3 || y < 0 || y > 3) continue;
      const c = [...n.c]; c[e] = c[y*4 + x]; c[y*4 + x] = 0; const id = c.join(); if (seen.has(id)) continue;
      seen.add(id); add({c, g: n.g + 1, f: n.g + 1 + far(c)*4, from: n, key});
    }
  }
}

async function start() {
  const from = emulator(), system = path.join(out, 'memstick/PSP/SYSTEM'), game = path.join(out, 'memstick/PSP/GAME/15Puzzle');
  fs.rmSync(out, {recursive: true, force: true}); fs.mkdirSync(system, {recursive: true}); fs.cpSync(path.join(root, 'build/15Puzzle'), game, {recursive: true});
  fs.copyFileSync(path.join(from, 'PPSSPPWindows64.exe'), path.join(out, 'PPSSPPWindows64.exe')); fs.cpSync(path.join(from, 'assets'), path.join(out, 'assets'), {recursive: true});
  fs.writeFileSync(path.join(system, 'ppsspp.ini'), `[General]\nFirstRun = False\nCheckForNewVersion = False\nAutoRun = True\nRemoteDebuggerOnStartup = True\nRemoteISOPort = ${PORT}\nPauseOnLostFocus = False\nWindowWidth = 480\nWindowHeight = 272\n[Graphics]\nInternalResolution = 1\n[Sound]\nGameVolume = 0\n[SystemParam]\nPSPModel = 0\n`);
  child = spawn(path.join(out, 'PPSSPPWindows64.exe'), [path.join(game, 'EBOOT.PBP')], {cwd: out, stdio: 'ignore'});
  for (let i = 0; !ws; i++) {
    if (i > 150 || child.exitCode !== null) throw Error('PPSSPP did not start');
    await new Promise(done => { const s = new WebSocket(`ws://127.0.0.1:${PORT}/debugger`, 'debugger.ppsspp.org'); s.onopen = () => { ws = s; done(); }; s.onerror = done; }); await sleep(100);
  }
  ws.onmessage = m => { const d = JSON.parse(m.data), w = waiting.get(d.ticket); if (d.event === 'log' && d.level <= 2) console.log('LOG', d.message.trim()); if (w && (d.event === w.event || d.event === 'error')) { waiting.delete(d.ticket); d.event === 'error' ? w.no(Error(d.message)) : w.ok(d); } };
}

const limit = setTimeout(() => { console.log('FAIL the test took longer than two minutes'); child?.kill(); process.exit(1); }, 120000);
try {
  await start();
  check(await until(async () => { try { return await mode() === LANGUAGE; } catch { return false; } }, 20000), 'the logo gives way to the language list');
  await sleep(4000); await shot('1-language-ru');          // the emulator's own message is gone by now
  await press('down'); await shot('2-language-en'); await press('up'); await press('cross'); check(await mode() === MENU, 'main menu'); await shot('3-menu');
  for (const b of ['cross', 'circle']) { await press('down'); await press('cross'); check(await mode() === ABOUT, 'About opens'); if (b === 'cross') await shot('4-about'); await press(b); check(await mode() === MENU, `${b} leaves About`); await press('up'); }

  await press('cross'); let b = await board(); check(await mode() === GAME && b.every(t => t >= 0) && await moves() === 0, 'new game: ' + b.join(' ')); await shot('5-game');
  await sleep(1200); check(await clock() === 0, 'the clock waits for the first move');
  const e = b.indexOf(0), [key, dx, dy] = WAYS.find(([, x, y]) => (e & 3) + x >= 0 && (e & 3) + x < 4 && (e >> 2) + y >= 0 && (e >> 2) + y < 4), from = e + dx + dy*4;
  await press(key, 300); const b2 = await board(); check(b2[e] === b[from] && b2[from] === 0 && await moves() === 1, `${key} moves tile ${b[from]}`);
  await sleep(1000); await press('start'); const t = await clock(); check(await mode() === PAUSE && t > 900, 'pause'); await shot('6-pause');
  await sleep(1500); check(await clock() === t, 'the clock stands in pause'); await press('cross'); check(await mode() === GAME && (await board()).join() === b2.join(), 'continue: the same board');
  await press('circle'); await press('down'); await press('cross'); b = await board(); check(await mode() === GAME && await moves() === 0 && b.join() !== b2.join(), 'restart: a new board');

  const keys = solve(b); let lost = 0; console.log(`solving in ${keys.length} moves`);
  for (let i = 0; i < keys.length; i++) {
    await press(keys[i], 0); if (!await until(async () => await moves() === i + 1, 1000)) { lost++; break; }
    if (i === keys.length >> 1) await shot('7-half');
  }
  check(!lost, 'every press is one move'); check(await until(async () => await mode() === WIN), 'win'); check(await moves() === keys.length, `${keys.length} moves are counted`); await sleep(200); await shot('8-win');
  await press('circle'); check(await mode() === GAME && await moves() === 0, 'a new game after the win');
} catch (e) { check(false, e.stack); }
clearTimeout(limit); ws?.close(); if (child?.exitCode === null) { const gone = new Promise(r => child.once('exit', r)); child.kill(); await gone; }
console.log(fails ? `FAILED ${fails}` : `ALL PASSED ${passes}`); process.exit(fails ? 1 : 0);
