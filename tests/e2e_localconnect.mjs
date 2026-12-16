// Local Connect, end to end: a real browser opens the semantic client, pairs, reads live state, and sends a Dispatch action.
//   node tests/e2e_localconnect.mjs <local_host> <chrome> <out-dir>
import { spawn } from 'node:child_process';
import { mkdtempSync, writeFileSync, mkdirSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';

const [hostBin, chromeBin, outDir] = process.argv.slice(2);
mkdirSync(outDir, { recursive: true });
const sleep = (ms) => new Promise((r) => setTimeout(r, ms));
let failures = 0;
const check = (ok, what) => { if (!ok) { console.log('FAIL: ' + what); ++failures; } else console.log('ok: ' + what); };

const port = 18543, dbg = 9333;
const hostLines = [];
const host = spawn(hostBin, [mkdtempSync(join(tmpdir(), 'xpt-lc-data-')), String(port)], {
  env: { ...process.env, XPT_LC_TRACE: '1' }
});
host.stdout.on('data', (d) => { for (const l of String(d).split('\n')) if (l) hostLines.push(l); });
const hostSaid = async (re, ms = 15000) => { const t0 = Date.now(); while (Date.now() - t0 < ms) { const l = hostLines.find((x) => re.test(x)); if (l) return l; await sleep(50); } return null; };

const chrome = spawn(chromeBin, ['--headless=new', '--no-sandbox', '--disable-gpu', '--ignore-certificate-errors',
  '--remote-debugging-port=' + dbg, '--window-size=800,480', '--user-data-dir=' + mkdtempSync(join(tmpdir(), 'xpt-lc-chrome-')), 'about:blank'], { stdio: 'ignore' });
const done = (code) => { try { chrome.kill(); } catch (e) {} try { host.kill(); } catch (e) {} process.exit(code); };

try {
  check(await hostSaid(/^address: https:\/\/127\.0\.0\.1:/), 'the host is serving');
  let target = null;
  for (let i = 0; i < 100 && !target; ++i) { try { const l = await (await fetch(`http://127.0.0.1:${dbg}/json`)).json(); target = l.find((t) => t.type === 'page'); } catch (e) {} if (!target) await sleep(100); }
  if (!target) { console.log('FAIL: the browser did not start'); done(1); }
  const ws = new WebSocket(target.webSocketDebuggerUrl);
  await new Promise((r) => ws.addEventListener('open', r));
  let nextId = 1;
  const waiting = new Map(), problems = [];
  ws.addEventListener('message', (e) => {
    const m = JSON.parse(e.data);
    if (m.id && waiting.has(m.id)) { waiting.get(m.id)(m.result || m); waiting.delete(m.id); }
    if (m.method === 'Runtime.exceptionThrown') problems.push('exception: ' + (m.params.exceptionDetails.exception?.description || m.params.exceptionDetails.text));
    if (m.method === 'Log.entryAdded' && m.params.entry.level === 'error' && !/favicon/.test(m.params.entry.url || '') && !/favicon/.test(m.params.entry.text || '')) problems.push('log: ' + m.params.entry.text + ' ' + (m.params.entry.url || ''));
  });
  const cdp = (method, params = {}) => new Promise((r) => { const id = nextId++; waiting.set(id, r); ws.send(JSON.stringify({ id, method, params })); });
  const js = async (expr) => (await cdp('Runtime.evaluate', { expression: expr, returnByValue: true })).result?.value;
  const shot = async (name) => { const r = await cdp('Page.captureScreenshot', { format: 'png' }); writeFileSync(join(outDir, name + '.png'), Buffer.from(r.data, 'base64')); };
  const phase = () => js("(function(){var a=document.getElementById('app'),p=document.getElementById('pair-form');return !a.hidden?3:(!p.hidden?1:2)})()");
  const until = async (fn, ms = 20000) => { const t0 = Date.now(); while (Date.now() - t0 < ms) { if (await fn()) return true; await sleep(100); } return false; };
  const type = (digits) => js(`(function(){var c=document.getElementById('code');c.value=${JSON.stringify(digits)};c.dispatchEvent(new Event('input',{bubbles:true}));document.getElementById('pair-form').requestSubmit();})()`);
  const touch = async (x, y) => { await cdp('Input.dispatchTouchEvent', { type: 'touchStart', touchPoints: [{ x, y }] }); await sleep(90); await cdp('Input.dispatchTouchEvent', { type: 'touchEnd', touchPoints: [] }); };
  const touchElement = async (id) => {
    const r = await js(`(function(){var r=document.getElementById(${JSON.stringify(id)}).getBoundingClientRect();return {x:r.left+r.width/2,y:r.top+r.height/2}})()`);
    await touch(r.x, r.y);
  };

  await cdp('Runtime.enable'); await cdp('Log.enable'); await cdp('Page.enable');
  await cdp('Emulation.setDeviceMetricsOverride', { width: 390, height: 844, deviceScaleFactor: 2, mobile: true });
  await cdp('Emulation.setTouchEmulationEnabled', { enabled: true });
  await cdp('Page.navigate', { url: `https://127.0.0.1:${port}/` });

  check(await until(async () => (await phase()) === 1), 'the page loads over HTTPS, connects, and asks for the pairing code');
  const pair = await hostSaid(/^pair: \d{6} /);
  check(pair, 'the code is shown on the computer');
  await sleep(200);
  await shot('1_pairing');
  const code = pair.split(' ')[1], wrong = code === '111111' ? '222222' : '111111';
  await type(wrong);
  check(await until(async () => /Tries left: 4/.test(await js("document.getElementById('gate-message').textContent"))) && !hostLines.some((l) => /^devices: 1/.test(l)), 'a wrong code pairs nothing, and says how many tries are left');
  await shot('2_wrong_code');
  await type(code);
  check(await until(async () => (await phase()) === 3), 'the right code: semantic simulator state is displayed');
  check(await hostSaid(/^devices: 1/), 'the computer lists the device as connected');
  await shot('3_remote_overview');
  check(await until(async () => await js("document.getElementById('aircraft').textContent") === 'A321'), 'the client renders current aircraft and flight data');
  check(await js("document.getElementById('latitude').textContent") !== '—', 'live position is shown as semantic text');
  check(await js("document.getElementById('tablet-view').hidden && document.getElementById('tablet-canvas').getBoundingClientRect().width === 0 && document.querySelector('#active-plan') !== null"), 'the semantic overview keeps the full-tablet canvas hidden');
  check(await js("getComputedStyle(document.querySelector('.grid')).gridTemplateColumns.split(' ').length") === 1, 'the interface adapts to a narrow touchscreen');
  check(Boolean(await js("localStorage.getItem('efbxp.remote.token')")), 'the device keeps its pairing token');
  await js("document.getElementById('fetch-plan').click()");
  check(await hostSaid(/^remote action: dispatch\.fetch$/), 'a Dispatch request reaches the simulator host');
  await cdp('Emulation.setDeviceMetricsOverride', { width: 1100, height: 800, deviceScaleFactor: 1, mobile: false });
  check(await js("getComputedStyle(document.querySelector('.grid')).gridTemplateColumns.split(' ').length") === 2, 'the layout expands for a wide browser');
  await shot('4_remote_wide');
  await js("document.getElementById('open-tablet').click()");
  check(await until(async () => await js("new URLSearchParams(location.search).get('view') === 'tablet' && !document.getElementById('tablet-view').hidden")),
    'the overview can switch to the full-tablet view without pairing again');
  check(await until(async () => await js("document.getElementById('tablet-canvas').width > 0 && document.getElementById('tablet-status').textContent === 'Connected · full tablet'")),
    'the full tablet receives and draws the existing picture stream');
  await shot('5_remote_tablet');
  await cdp('Emulation.setDeviceMetricsOverride', { width: 390, height: 844, deviceScaleFactor: 2, mobile: true });
  const touchPoint = await js("(function(){var r=document.getElementById('tablet-canvas').getBoundingClientRect();return {x:r.left+r.width/2,y:r.top+r.height/2}})()");
  const touchesBefore = hostLines.filter((l) => /^in: 1 /.test(l)).length;
  await touch(touchPoint.x, touchPoint.y);
  check(await until(async () => hostLines.filter((l) => /^in: 1 /.test(l)).length > touchesBefore), 'touch input reaches the simulator tablet');
  await cdp('Emulation.setDeviceMetricsOverride', { width: 1100, height: 800, deviceScaleFactor: 1, mobile: false });
  const tabletPoint = await js("(function(){var r=document.getElementById('tablet-canvas').getBoundingClientRect();return {x:r.left+r.width/2,y:r.top+r.height/2}})()");
  await cdp('Input.dispatchMouseEvent', { type: 'mouseMoved', x: tabletPoint.x, y: tabletPoint.y });
  await cdp('Input.dispatchMouseEvent', { type: 'mousePressed', x: tabletPoint.x, y: tabletPoint.y, button: 'left', clickCount: 1 });
  await cdp('Input.dispatchMouseEvent', { type: 'mouseReleased', x: tabletPoint.x, y: tabletPoint.y, button: 'left', clickCount: 1 });
  check(await hostSaid(/^in: 1 /), 'mouse clicks reach the simulator tablet input queue');
  await js("document.getElementById('tablet-canvas').dispatchEvent(new KeyboardEvent('keydown',{key:'a',bubbles:true}))");
  check(await hostSaid(/^in: 5 /), 'keyboard text reaches the simulator tablet input queue');
  await js("document.getElementById('tablet-close').click()");
  check(await until(async () => await js("!new URLSearchParams(location.search).has('view') && document.getElementById('tablet-view').hidden")),
    'the full-tablet view can return to the semantic overview');
  // reload: straight back in, no code
  const pairsBefore = hostLines.filter((l) => /^pair: /.test(l)).length;
  await cdp('Page.navigate', { url: `https://127.0.0.1:${port}/` });
  check(await until(async () => (await phase()) === 3), 'reloaded: the paired device comes straight back to live state');
  check(hostLines.filter((l) => /^pair: /.test(l)).length === pairsBefore, 'and is not asked for a code again');
  check(problems.length === 0, 'no errors on the page' + (problems.length ? ': ' + problems.slice(0, 4).join(' | ') : ''));
} catch (e) { console.log('FAIL: ' + (e && e.stack || e)); ++failures; }
console.log(failures ? `e2e_localconnect: ${failures} failed` : 'e2e_localconnect: ok');
done(failures ? 1 : 0);
