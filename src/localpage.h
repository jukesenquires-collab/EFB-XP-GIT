// Local Connect's semantic browser client. It renders shared EFB-XP state, not a stream of tablet pixels.
#pragma once

namespace xpt {

inline const char* const kLocalPage[] = {
R"XPT(<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
<meta name="theme-color" content="#101827">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="mobile-web-app-capable" content="yes">
<link rel="apple-touch-icon" href="data:image/png;base64,%XPT_ICON%">
<link rel="icon" type="image/png" href="data:image/png;base64,%XPT_ICON%">
<title>EFB-XP Remote</title>
<style>
:root { color-scheme: dark; --bg: #0b111c; --panel: #121d2c; --panel2: #182538; --line: #2a3a50; --text: #edf3fa; --muted: #9aabc0; --accent: #6ea3ff; --good: #55d6a0; --warn: #ffbf69; }
* { box-sizing: border-box; }
body { margin: 0; background: var(--bg); color: var(--text); font: 16px/1.5 system-ui, -apple-system, "Segoe UI", sans-serif; }
button, input { font: inherit; }
button { min-height: 46px; border: 0; border-radius: 12px; padding: 10px 16px; color: #07101e; background: var(--accent); font-weight: 700; cursor: pointer; touch-action: manipulation; }
button.secondary { background: var(--panel2); color: var(--text); border: 1px solid var(--line); }
button:disabled { opacity: .48; cursor: not-allowed; }
a { color: var(--accent); }
header { position: sticky; top: 0; z-index: 2; display: flex; align-items: center; justify-content: space-between; gap: 16px; padding: max(14px, env(safe-area-inset-top)) max(20px, env(safe-area-inset-right)) 14px max(20px, env(safe-area-inset-left)); background: rgba(11,17,28,.94); border-bottom: 1px solid var(--line); backdrop-filter: blur(12px); }
.brand { display: flex; align-items: center; gap: 12px; font-size: 18px; font-weight: 750; letter-spacing: .01em; }
.brand img { width: 36px; height: 36px; object-fit: contain; }
.connection { display: inline-flex; align-items: center; gap: 8px; color: var(--muted); font-size: 14px; white-space: nowrap; }
.dot { width: 9px; height: 9px; border-radius: 50%; background: var(--warn); }
.connection[data-state="connected"] .dot { background: var(--good); }
main { width: min(1120px, 100%); margin: 0 auto; padding: 26px max(18px, env(safe-area-inset-right)) max(42px, env(safe-area-inset-bottom)) max(18px, env(safe-area-inset-left)); }
.intro { margin-bottom: 22px; }
h1 { margin: 0; font-size: clamp(24px, 4vw, 34px); line-height: 1.15; }
.intro p, .subtle { color: var(--muted); }
.intro p { margin: 8px 0 0; }
.grid { display: grid; grid-template-columns: minmax(0, 1fr) minmax(0, 1fr); gap: 18px; align-items: start; }
.card { min-width: 0; padding: 20px; border: 1px solid var(--line); border-radius: 18px; background: var(--panel); box-shadow: 0 10px 30px rgba(0,0,0,.12); }
.card h2 { margin: 0 0 4px; font-size: 20px; }
.card-head { display: flex; align-items: start; justify-content: space-between; gap: 12px; margin-bottom: 18px; }
.eyebrow { color: var(--muted); font-size: 12px; font-weight: 750; letter-spacing: .1em; text-transform: uppercase; }
.metrics { display: grid; grid-template-columns: repeat(4, minmax(0, 1fr)); gap: 10px; }
.metric { min-width: 0; padding: 12px; border: 1px solid var(--line); border-radius: 12px; background: var(--panel2); }
.metric span { display: block; color: var(--muted); font-size: 12px; }
.metric strong { display: block; overflow-wrap: anywhere; margin-top: 4px; font-size: 17px; }
.route { margin: 16px 0 0; padding: 12px; border-radius: 12px; background: var(--panel2); overflow-wrap: anywhere; }
.route strong { display: block; margin-bottom: 4px; }
.actions { display: flex; flex-wrap: wrap; gap: 10px; margin-top: 16px; }
.plan { margin-top: 14px; padding: 14px; border: 1px solid var(--line); border-radius: 14px; background: var(--panel2); }
.plan h3 { margin: 0 0 8px; font-size: 17px; }
.plan dl { display: grid; grid-template-columns: minmax(90px, .7fr) 1.3fr; gap: 5px 12px; margin: 0; }
.plan dt { color: var(--muted); }
.plan dd { min-width: 0; margin: 0; overflow-wrap: anywhere; }
.plan details { margin-top: 12px; }
.plan summary { color: var(--accent); cursor: pointer; }
.brief-list { display: grid; gap: 8px; margin-top: 10px; }
.brief-item { padding: 10px; border-radius: 10px; background: rgba(11,17,28,.7); }
.brief-item strong { display: block; margin-bottom: 3px; }
.brief-item p, pre { margin: 0; color: var(--muted); white-space: pre-wrap; overflow-wrap: anywhere; font: inherit; }
.status-line { min-height: 24px; margin: 10px 0 0; color: var(--muted); }
#gate { position: fixed; inset: 0; z-index: 5; display: grid; place-items: center; padding: 24px; background: var(--bg); }
#gate[hidden], #app[hidden], #pair-form[hidden], #retry[hidden] { display: none; }
.gate-card { width: min(430px, 100%); padding: 28px; border: 1px solid var(--line); border-radius: 20px; background: var(--panel); }
.gate-card h1 { margin-bottom: 8px; font-size: 24px; }
.gate-card p { color: var(--muted); }
#pair-form { display: flex; gap: 10px; margin-top: 18px; }
#code { flex: 1; min-width: 0; border: 1px solid var(--line); border-radius: 12px; padding: 10px; background: var(--bg); color: var(--text); text-align: center; font: 700 24px ui-monospace, monospace; letter-spacing: .22em; }
.error { color: var(--warn) !important; }
@media (max-width: 760px) {
  header { padding-left: max(14px, env(safe-area-inset-left)); padding-right: max(14px, env(safe-area-inset-right)); }
  main { padding-top: 20px; }
  .grid { grid-template-columns: 1fr; }
  .metrics { grid-template-columns: repeat(2, minmax(0, 1fr)); }
  .card { padding: 16px; }
  #pair-form { flex-direction: column; }
  #code { min-height: 52px; }
}
</style>
</head>
<body>
<div id="gate">
  <section class="gate-card" aria-labelledby="gate-title">
    <h1 id="gate-title">Connecting to EFB-XP</h1>
    <p id="gate-message" role="status" aria-live="polite">Establishing a secure connection to the simulator...</p>
    <form id="pair-form" hidden>
      <label for="code" class="subtle">Enter the 6-digit code shown in X-Plane</label>
      <input id="code" inputmode="numeric" autocomplete="one-time-code" maxlength="6" pattern="[0-9]{6}" aria-label="Pairing code" required>
      <button type="submit">Pair device</button>
    </form>
    <button id="retry" class="secondary" type="button" hidden>Reload and try again</button>
  </section>
</div>
<div id="app" hidden>
  <header>
    <div class="brand"><img alt="" src="data:image/png;base64,%XPT_LOGO%">EFB-XP <span class="subtle">Remote</span></div>
    <div class="connection" id="connection" data-state="connecting" role="status" aria-live="polite"><span class="dot"></span><span id="connection-label">Connecting</span></div>
  </header>
  <main>
    <div class="intro">
      <h1>Flight overview</h1>
      <p>Live simulator data and Dispatch information, shared with the EFB-XP session in X-Plane.</p>
    </div>
    <div class="grid">
      <section class="card" aria-labelledby="flight-title">
        <div class="card-head"><div><div class="eyebrow">Simulator</div><h2 id="flight-title">Flight status</h2></div><span class="subtle" id="sim-state">Waiting for simulator</span></div>
        <div class="metrics">
          <div class="metric"><span>Aircraft</span><strong id="aircraft">—</strong></div>
          <div class="metric"><span>Altitude</span><strong id="altitude">—</strong></div>
          <div class="metric"><span>Ground speed</span><strong id="speed">—</strong></div>
          <div class="metric"><span>Heading</span><strong id="heading">—</strong></div>
          <div class="metric"><span>Vertical speed</span><strong id="vertical-speed">—</strong></div>
          <div class="metric"><span>Height AGL</span><strong id="agl">—</strong></div>
          <div class="metric"><span>Latitude</span><strong id="latitude">—</strong></div>
          <div class="metric"><span>Longitude</span><strong id="longitude">—</strong></div>
        </div>
        <div class="route"><strong>Active route</strong><span id="active-route">No flight plan imported</span></div>
      </section>
      <section class="card" aria-labelledby="dispatch-title">
        <div class="card-head"><div><div class="eyebrow">Dispatch</div><h2 id="dispatch-title">SimBrief OFP</h2></div></div>
        <p class="subtle" id="dispatch-status" aria-live="polite">Waiting for simulator state.</p>
        <div id="active-plan"></div>
        <div id="preview-plan"></div>
        <div class="actions"><button id="fetch-plan" type="button">Fetch latest OFP</button></div>
        <p class="status-line" id="action-status" role="status" aria-live="polite"></p>
      </section>
    </div>
    <p class="subtle">This remote client currently covers flight overview and Dispatch. Other EFB-XP apps remain available in the cockpit and popup.</p>
  </main>
</div>
)XPT",
R"XPT(<script>
(function () {
  'use strict';
  var PAGE_VERSION = 5, SEMANTIC_VERSION = 1, TOKEN_KEY = 'efbxp.remote.token';
  var socket = null, retryTimer = 0, retryDelay = 1000, shouldReconnect = true, state = null;
  var $ = function (id) { return document.getElementById(id); };
  var gate = $('gate'), app = $('app'), gateMsg = $('gate-message'), pairForm = $('pair-form'), code = $('code');
  var connection = $('connection'), connectionLabel = $('connection-label');
  function toBytes(values) { return new Uint8Array(values); }
  function encodeVar(out, n) { while (n >= 128) { out.push((n & 127) | 128); n = Math.floor(n / 128); } out.push(n); }
  function encodeString(out, value) { var bytes = new TextEncoder().encode(value); encodeVar(out, bytes.length); for (var i = 0; i < bytes.length; i++) out.push(bytes[i]); }
  function send(values) { if (socket && socket.readyState === WebSocket.OPEN) socket.send(toBytes(values)); }
  function messageText(bytes, offset) {
    var n = 0, shift = 0, b;
    do { if (offset >= bytes.length || shift > 28) return ''; b = bytes[offset++]; n |= (b & 127) << shift; shift += 7; } while (b & 128);
    return new TextDecoder().decode(bytes.subarray(offset, Math.min(bytes.length, offset + n)));
  }
  function deviceKind() {
    var ua = navigator.userAgent || '';
    if (/iPhone|iPod/.test(ua)) return 'iPhone';
    if (/iPad/.test(ua) || (/Macintosh/.test(ua) && navigator.maxTouchPoints > 1)) return 'iPad';
    if (/Android/.test(ua)) return /Mobile/.test(ua) ? 'Android phone' : 'Android tablet';
    return 'Computer';
  }
  function setConnection(value, label) { connection.dataset.state = value; connectionLabel.textContent = label; }
  function showGate(message, pairing, error) {
    gate.hidden = false; app.hidden = true; gateMsg.textContent = message;
    gateMsg.className = error ? 'error' : '';
    pairForm.hidden = !pairing;
    $('retry').hidden = !error;
    if (pairing) { code.value = ''; window.setTimeout(function () { code.focus(); }, 40); }
  }
  function request(action) {
    if (!socket || socket.readyState !== WebSocket.OPEN) { $('action-status').textContent = 'Not connected. Reconnect before sending an action.'; return; }
    var out = [65]; encodeVar(out, SEMANTIC_VERSION); encodeString(out, action); send(out);
    $('action-status').textContent = 'Sending request to EFB-XP...';
  }
  function safeText(id, value, fallback) { $(id).textContent = value === null || value === undefined || value === '' ? (fallback || '—') : String(value); }
  function number(value, suffix, digits) {
    if (typeof value !== 'number' || !Number.isFinite(value)) return '—';
    return new Intl.NumberFormat(undefined, { maximumFractionDigits: digits === undefined ? 0 : digits }).format(value) + (suffix || '');
  }
  function addBrief(parent, title, text) {
    var item = document.createElement('div'), head = document.createElement('strong'), body = document.createElement('p');
    item.className = 'brief-item'; head.textContent = title || 'Briefing'; body.textContent = text || '';
    item.appendChild(head); item.appendChild(body); parent.appendChild(item);
  }
  function renderPlan(container, plan, preview) {
    container.replaceChildren();
    if (!plan) return;
    var box = document.createElement('section'), title = document.createElement('h3'), dl = document.createElement('dl');
    box.className = 'plan';
    title.textContent = preview ? 'OFP preview — review before import' : 'Imported operational flight plan';
    box.appendChild(title);
    var rows = [
      ['Flight', [plan.callsign, plan.aircraft].filter(Boolean).join(' · ')],
      ['Route', [plan.origin, plan.destination, plan.alternate ? 'ALT ' + plan.alternate : ''].filter(Boolean).join(' → ')],
      ['Runways', [plan.originRunway, plan.destinationRunway].filter(Boolean).join(' / ')],
      ['Route string', plan.route], ['Cruise', plan.cruise], ['Distance', plan.distanceNm ? plan.distanceNm + ' nm' : ''],
      ['Estimated time', plan.ete], ['Block fuel', plan.blockFuel], ['Trip fuel', plan.tripFuel], ['Imported', plan.importedAt]
    ];
    rows.forEach(function (row) {
      if (!row[1]) return;
      var dt = document.createElement('dt'), dd = document.createElement('dd');
      dt.textContent = row[0]; dd.textContent = row[1]; dl.appendChild(dt); dl.appendChild(dd);
    });
    box.appendChild(dl);
    var detail = document.createElement('details'), summary = document.createElement('summary');
    summary.textContent = 'Dispatch briefing details'; detail.appendChild(summary);
    if (plan.pdfUrl) {
      try {
        var pdf = new URL(plan.pdfUrl);
        if (pdf.protocol === 'https:') {
          var link = document.createElement('a'); link.href = pdf.href; link.target = '_blank'; link.rel = 'noopener noreferrer'; link.textContent = 'Open SimBrief OFP PDF'; detail.appendChild(link);
        }
      } catch (e) {}
    }
    (plan.weather || []).forEach(function (entry) { addBrief(detail, entry.heading, entry.text); });
    (plan.notams || []).forEach(function (entry) { addBrief(detail, entry.heading, entry.text); });
    if (plan.atcPlan) addBrief(detail, 'Filed ATC flight plan', plan.atcPlan);
    if (plan.ofpText) {
      var pre = document.createElement('pre'); pre.textContent = plan.ofpText;
      var ofp = document.createElement('details'), ofpSummary = document.createElement('summary');
      ofpSummary.textContent = 'Operational flight plan text'; ofp.appendChild(ofpSummary); ofp.appendChild(pre); detail.appendChild(ofp);
    }
    box.appendChild(detail);
    if (preview) {
      var actions = document.createElement('div'), accept = document.createElement('button'), dismiss = document.createElement('button');
      actions.className = 'actions'; accept.type = dismiss.type = 'button'; accept.textContent = 'Import this reviewed OFP'; dismiss.textContent = 'Dismiss preview'; dismiss.className = 'secondary';
      accept.addEventListener('click', function () { request('dispatch.accept'); });
      dismiss.addEventListener('click', function () { request('dispatch.dismiss'); });
      actions.appendChild(accept); actions.appendChild(dismiss); box.appendChild(actions);
    }
    container.appendChild(box);
  }
  function render(next) {
    state = next; gate.hidden = true; app.hidden = false;
    setConnection('connected', 'Connected · live state');
    var sim = next.simulator || {}, dispatch = next.dispatch || {};
    safeText('sim-state', sim.available ? (sim.onGround ? 'On ground' : 'In flight') : 'Simulator position unavailable');
    safeText('aircraft', sim.aircraft);
    safeText('altitude', sim.available ? number(sim.altitudeFt, ' ft') : '—');
    safeText('speed', sim.available ? number(sim.groundSpeedKt, ' kt') : '—');
    safeText('heading', sim.available ? number(sim.headingTrue, '°') : '—');
    safeText('vertical-speed', sim.available ? number(sim.verticalSpeedFpm, ' fpm') : '—');
    safeText('agl', sim.available ? number(sim.aglFt, ' ft') : '—');
    safeText('latitude', sim.available ? number(sim.latitude, '°', 4) : '—');
    safeText('longitude', sim.available ? number(sim.longitude, '°', 4) : '—');
    var plan = dispatch.plan || null, preview = dispatch.preview || null;
    safeText('active-route', plan ? [plan.origin, plan.destination].filter(Boolean).join(' → ') : 'No flight plan imported');
    safeText('dispatch-status', dispatch.status || (dispatch.configured ? 'No imported OFP yet.' : 'Add a SimBrief ID in EFB-XP Settings to enable Dispatch.'));
    renderPlan($('active-plan'), plan, false);
    if (preview && !dispatch.previewOpen) {
      $('preview-plan').replaceChildren();
      var deferred = document.createElement('section'), note = document.createElement('p'), review = document.createElement('button');
      deferred.className = 'plan'; note.textContent = 'A SimBrief OFP is waiting for review.';
      review.type = 'button'; review.textContent = 'Review pending OFP';
      review.addEventListener('click', function () { request('dispatch.review'); });
      deferred.appendChild(note); deferred.appendChild(review); $('preview-plan').appendChild(deferred);
    } else renderPlan($('preview-plan'), preview, true);
    $('fetch-plan').disabled = !dispatch.configured || !!dispatch.busy;
    $('fetch-plan').textContent = dispatch.busy ? 'Fetching latest OFP…' : 'Fetch latest OFP';
    if (!preview) $('action-status').textContent = '';
  }
  function handleJson(text) {
    var message;
    try { message = JSON.parse(text); } catch (e) { $('action-status').textContent = 'Received an unreadable state update.'; return; }
    if (message.type === 'state' && message.protocolVersion === SEMANTIC_VERSION) render(message);
    else if (message.type === 'ack') $('action-status').textContent = 'Request queued in EFB-XP.';
    else if (message.type === 'error') {
      $('action-status').textContent = message.code === 'rate_limited'
        ? 'Rate limited: ' + (message.message || 'Please wait before sending another action.')
        : (message.message || 'The remote request was not accepted.');
      if (message.code === 'protocol_version') showGate(message.message || 'Update this page to continue.', false, true);
    }
  }
  function subscribe() { send([83, SEMANTIC_VERSION]); }
  function handleHello(bytes) {
    var status = bytes[1], text = bytes.length > 2 ? messageText(bytes, 2) : '';
    if (status === 1) {
      if (text) { try { localStorage.setItem(TOKEN_KEY, text); } catch (e) {} }
      subscribe(); retryDelay = 1000; showGate('Connected. Loading EFB-XP state...', false);
    } else if (status === 0 || status === 4) {
      setConnection('connecting', 'Pairing required');
      showGate(status === 4 ? 'The code was incorrect. Tries left: ' + text : 'Enter the 6-digit pairing code shown in X-Plane under Settings → Local Connect.', true, status === 4);
    } else {
      shouldReconnect = false; showGate(text || 'This device was not connected.', false, true);
    }
  }
  function connect() {
    if (!shouldReconnect) return;
    window.clearTimeout(retryTimer);
    setConnection('connecting', 'Connecting');
    if (socket) { try { socket.onclose = null; socket.close(); } catch (e) {} }
    var next;
    try { next = new WebSocket('wss://' + location.host + '/ws'); }
    catch (e) { scheduleReconnect(); return; }
    next.binaryType = 'arraybuffer'; socket = next;
    next.onopen = function () {
      var token = ''; try { token = localStorage.getItem(TOKEN_KEY) || ''; } catch (e) {}
      var kind = deviceKind(), out = [72, PAGE_VERSION];
      encodeString(out, token); encodeString(out, 'EFB-XP on ' + kind); encodeString(out, kind);
      next.send(toBytes(out));
    };
    next.onmessage = function (event) {
      if (typeof event.data === 'string') { handleJson(event.data); return; }
      var bytes = new Uint8Array(event.data);
      if (bytes[0] === 104) handleHello(bytes);
    };
    next.onclose = function () {
      if (socket !== next) return;
      socket = null;
      if (!shouldReconnect) return;
      setConnection('connecting', 'Reconnecting');
      showGate('Connection lost. Reconnecting to EFB-XP...', false);
      scheduleReconnect();
    };
    next.onerror = function () { try { next.close(); } catch (e) {} };
  }
  function scheduleReconnect() {
    if (!shouldReconnect || retryTimer) return;
    retryTimer = window.setTimeout(function () { retryTimer = 0; connect(); }, retryDelay);
    retryDelay = Math.min(15000, retryDelay * 2);
  }
  pairForm.addEventListener('submit', function (event) {
    event.preventDefault();
    var value = code.value.replace(/\D/g, '').slice(0, 6);
    if (value.length !== 6) { code.setCustomValidity('Enter all six digits.'); code.reportValidity(); return; }
    code.setCustomValidity('');
    var out = [80]; encodeString(out, value); send(out);
  });
  code.addEventListener('input', function () { code.value = code.value.replace(/\D/g, '').slice(0, 6); code.setCustomValidity(''); });
  $('fetch-plan').addEventListener('click', function () { request('dispatch.fetch'); });
  $('retry').addEventListener('click', function () { window.location.reload(); });
  document.addEventListener('visibilitychange', function () { if (!document.hidden && (!socket || socket.readyState > WebSocket.OPEN)) connect(); });
  connect();
}());
</script>
</body>
</html>
)XPT"
};

} // namespace xpt
