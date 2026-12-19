<!DOCTYPE html>
<html lang="zh-TW">
<head>
  <meta charset="UTF-8" />
  <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no" />
  <title>星耀亂鬥 STAR BRAWL</title>
  <style>
    * { box-sizing: border-box; margin: 0; padding: 0; user-select: none; }
    body { background: #0f172a; color: #f8fafc; font-family: sans-serif; overflow: hidden; width: 100vw; height: 100vh; }
    canvas { display: block; width: 100%; height: 100%; cursor: crosshair; }
    #lobby, #resultModal { position: absolute; inset: 0; background: rgba(9, 13, 22, 0.94); display: flex; flex-direction: column; align-items: center; justify-content: center; padding: 16px; z-index: 10; gap: 12px; }
    #resultModal, #hud { display: none; }
    .header { width: 100%; max-width: 1000px; display: flex; justify-content: space-between; align-items: center; }
    .title { font-size: 26px; font-weight: 900; color: #facc15; }
    .trophy-box { background: #1e293b; border: 2px solid #eab308; padding: 6px 14px; border-radius: 99px; font-weight: 800; color: #fde047; }
    .main-grid { display: grid; grid-template-columns: 1fr 1fr; gap: 14px; width: 100%; max-width: 1000px; flex: 1; overflow: hidden; }
    .panel { background: #1e293b; border: 1px solid #334155; border-radius: 12px; padding: 12px; display: flex; flex-direction: column; overflow: hidden; }
    .panel h2 { font-size: 15px; margin-bottom: 8px; color: #94a3b8; }
    .scroll-list { overflow-y: auto; display: grid; grid-template-columns: repeat(auto-fill, minmax(135px, 1fr)); gap: 8px; }
    .card { background: #0f172a; border: 2px solid #334155; border-radius: 8px; padding: 8px; cursor: pointer; font-size: 12px; }
    .card.active { border-color: #facc15; background: #292524; }
    .btn-play { background: #facc15; color: #0f172a; border: none; padding: 12px 32px; font-size: 18px; font-weight: 900; border-radius: 10px; cursor: pointer; }
    #hud { position: absolute; inset: 0; pointer-events: none; flex-direction: column; justify-content: space-between; padding: 14px; }
    .hud-top, .hud-bottom { display: flex; justify-content: space-between; align-items: center; }
    .score-board { background: rgba(15, 23, 42, 0.85); border: 2px solid #475569; padding: 8px 16px; border-radius: 10px; font-weight: 800; display: flex; gap: 14px; }
    .btn-quit { pointer-events: auto; background: #ef4444; color: #fff; border: none; padding: 8px 14px; border-radius: 8px; font-weight: 700; cursor: pointer; }
    .skill-bars { display: flex; gap: 10px; }
    .skill-orb { width: 60px; height: 60px; border-radius: 50%; background: #1e293b; border: 3px solid #64748b; display: flex; flex-direction: column; align-items: center; justify-content: center; font-weight: 900; font-size: 11px; }
    .skill-orb.ready { border-color: #facc15; color: #fef08a; box-shadow: 0 0 12px #facc15; }
  </style>
</head>
<body>
<canvas id="gameCanvas"></canvas>

<div id="lobby">
  <div class="header">
    <div class="title">★ 星耀亂鬥 STAR BRAWL</div>
    <div class="trophy-box">🏆 總獎盃：<span id="totalTrophies">0</span></div>
  </div>
  <div class="main-grid">
    <div class="panel"><h2>選擇英雄</h2><div class="scroll-list" id="heroList"></div></div>
    <div class="panel"><h2>選擇模式 (12種)</h2><div class="scroll-list" id="modeList"></div></div>
  </div>
  <div class="header" style="background:#1e293b;padding:10px 18px;border-radius:12px;">
    <div id="selectedSummary" style="font-weight:800;font-size:14px;"></div>
    <button class="btn-play" id="startBtn">開始對戰！</button>
  </div>
</div>

<div id="hud">
  <div class="hud-top">
    <div class="score-board">
      <span id="hudModeName" style="color:#facc15;"></span>
      <span id="hudScoreText"></span>
      <span id="hudTimer">02:30</span>
    </div>
    <button class="btn-quit" id="quitBtn">退出</button>
  </div>
  <div style="font-size:12px;background:rgba(0,0,0,0.6);padding:6px 10px;border-radius:6px;width:fit-content;">WASD移動 | 左鍵射擊 | 空白鍵大絕 | E威能 | F配件</div>
  <div class="hud-bottom">
    <div></div>
    <div class="skill-bars">
      <div class="skill-orb" id="orbGadget"><span>配件[F]</span><span id="gadgetTxt">3</span></div>
      <div class="skill-orb" id="orbHyper"><span>威能[E]</span><span id="hyperTxt">0%</span></div>
      <div class="skill-orb" id="orbSuper"><span>大絕[空白]</span><span id="superTxt">0%</span></div>
    </div>
  </div>
</div>

<div id="resultModal">
  <h1 id="resTitle" style="font-size:40px;"></h1>
  <div id="resDetails" style="background:#1e293b;padding:20px 32px;border-radius:12px;text-align:center;line-height:1.8;"></div>
  <button class="btn-play" id="backLobbyBtn">返回大廳</button>
</div>

<script>
var KEY = 'star_brawl_v4';
function getRec() { try { return JSON.parse(localStorage.getItem(KEY)) || { t: 0, h: 'shelly', m: 'gem_grab' }; } catch (e) { return { t: 0, h: 'shelly', m: 'gem_grab' }; } }
function saveRec(rec) { try { localStorage.setItem(KEY, JSON.stringify(rec)); } catch (e) {} }

var MODES = [
  { id: 'gem_grab', name: '寶石爭奪戰', rule: '先集滿10顆寶石', bg: '#6a6f87', dur: 150, teams: 2, size: 3, w: 1300, h: 1500, resp: true },
  { id: 'showdown', name: '荒野決鬥(10人)', rule: '存活到最後1人', bg: '#dba85c', dur: 180, teams: 10, size: 1, w: 1700, h: 1700, resp: false },
  { id: 'showdown_duo', name: '荒野決鬥(雙人)', rule: '存活到最後1隊', bg: '#cc8650', dur: 180, teams: 5, size: 2, w: 1700, h: 1700, resp: false },
  { id: 'brawl_ball', name: '亂鬥足球', rule: '攻進2球獲勝', bg: '#388e3c', dur: 150, teams: 2, size: 3, w: 1200, h: 1500, resp: true },
  { id: 'heist', name: '金庫攻防', rule: '摧毀敵方金庫', bg: '#44403c', dur: 150, teams: 2, size: 3, w: 1300, h: 1500, resp: true },
  { id: 'bounty', name: '賞金獵人', rule: '擊殺賞金最多勝', bg: '#81ba98', dur: 120, teams: 2, size: 3, w: 1300, h: 1500, resp: true },
  { id: 'hot_zone', name: '據點搶奪', rule: '佔領進度達100%', bg: '#dfc174', dur: 150, teams: 2, size: 3, w: 1300, h: 1500, resp: true },
  { id: 'knockout', name: '淘汰賽', rule: '全殲敵方隊伍', bg: '#9ed9fa', dur: 90, teams: 2, size: 3, w: 1200, h: 1400, resp: false },
  { id: 'boss_fight', name: '決戰機器人', rule: '擊敗巨型Boss', bg: '#57534e', dur: 180, teams: 2, size: 3, w: 1400, h: 1400, resp: true },
  { id: 'siege', name: '機器人奪城', rule: '摧毀敵方核心', bg: '#7a7f96', dur: 150, teams: 2, size: 3, w: 1300, h: 1600, resp: true },
  { id: 'payload', name: '極限推車', rule: '護送礦車到終點', bg: '#d99864', dur: 150, teams: 2, size: 3, w: 1300, h: 1600, resp: true },
  { id: 'wipeout', name: '獵殺大作戰', rule: '率先達成10擊殺', bg: '#94c9a9', dur: 150, teams: 2, size: 3, w: 1250, h: 1450, resp: true }
];

var HEROES = [
  { id: 'shelly', name: '雪莉·烈焰', hp: 5200, spd: 255, dmg: 480, rng: 430, cnt: 5, spr: 0.42, pSpd: 760, sup: 'barrage', col: '#a855f7' },
  { id: 'colt', name: '柯爾特·神槍', hp: 4200, spd: 270, dmg: 440, rng: 640, cnt: 4, spr: 0.06, pSpd: 940, sup: 'barrage', col: '#ef4444' },
  { id: 'bull', name: '公牛·泰坦', hp: 7800, spd: 265, dmg: 620, rng: 310, cnt: 5, spr: 0.55, pSpd: 720, sup: 'dash', col: '#1e293b' },
  { id: 'piper', name: '佩佩·蒼穹', hp: 3600, spd: 250, dmg: 1650, rng: 820, cnt: 1, spr: 0, pSpd: 1150, sup: 'dash', col: '#38bdf8' },
  { id: 'poco', name: '波可·星樂', hp: 5600, spd: 255, dmg: 880, rng: 480, cnt: 3, spr: 0.48, pSpd: 680, sup: 'heal', col: '#facc15' },
  { id: 'leon', name: '里昂·幻影', hp: 4600, spd: 300, dmg: 540, rng: 560, cnt: 4, spr: 0.18, pSpd: 880, sup: 'invis', col: '#22c55e' },
  { id: 'spike', name: '史派克·新星', hp: 3900, spd: 255, dmg: 760, rng: 580, cnt: 3, spr: 0.35, pSpd: 760, sup: 'nova', col: '#10b981' },
  { id: 'crow', name: '黑鴉·劇毒', hp: 3800, spd: 305, dmg: 460, rng: 600, cnt: 3, spr: 0.26, pSpd: 900, sup: 'nova', col: '#475569' },
  { id: 'amber', name: '琥珀·炎舞', hp: 4700, spd: 265, dmg: 390, rng: 540, cnt: 3, spr: 0.22, pSpd: 800, sup: 'nova', col: '#f97316' },
  { id: 'tara', name: '塔拉·虛空', hp: 4900, spd: 260, dmg: 560, rng: 520, cnt: 3, spr: 0.24, pSpd: 820, sup: 'nova', col: '#c026d3' }
];

var rec = getRec();
function renderLobby() {
  document.getElementById('totalTrophies').textContent = rec.t;
  var hl = document.getElementById('heroList'), ml = document.getElementById('modeList');
  hl.innerHTML = ''; ml.innerHTML = '';
  for (var i = 0; i < HEROES.length; i++) {
    (function(h) {
      var d = document.createElement('div');
      d.className = 'card' + (h.id === rec.h ? ' active' : '');
      d.innerHTML = '<b style="color:' + h.col + '">' + h.name + '</b><br>HP:' + h.hp + ' 攻:' + h.dmg + 'x' + h.cnt;
      d.onclick = function() { rec.h = h.id; saveRec(rec); renderLobby(); };
      hl.appendChild(d);
    })(HEROES.at(i));
  }
  for (var j = 0; j < MODES.length; j++) {
    (function(m) {
      var d = document.createElement('div');
      d.className = 'card' + (m.id === rec.m ? ' active' : '');
      d.innerHTML = '<b>' + m.name + '</b><br><span style="color:#94a3b8">' + m.rule + '</span>';
      d.onclick = function() { rec.m = m.id; saveRec(rec); renderLobby(); };
      ml.appendChild(d);
    })(MODES.at(j));
  }
  var ch = HEROES.find(function(x) { return x.id === rec.h; }) || HEROES.at(0);
  var cm = MODES.find(function(x) { return x.id === rec.m; }) || MODES.at(0);
  document.getElementById('selectedSummary').textContent = '英雄：' + ch.name + ' ｜ 模式：' + cm.name;
}
renderLobby();

var cv = document.getElementById('gameCanvas'), ctx = cv.getContext('2d');
var W = cv.width = window.innerWidth, H = cv.height = window.innerHeight;
window.onresize = function() { W = cv.width = window.innerWidth; H = cv.height = window.innerHeight; };

var g = null, keys = {}, mouse = { x: W / 2, y: H / 2, down: false };
window.onkeydown = function(e) {
  keys[e.code] = true;
  if (!g || !g.run) return;
  if (e.code === 'Space') { e.preventDefault(); useSuper(g.p); }
  if (e.code === 'KeyE' && g.p.hyp >= 100) { g.p.hyp = 0; g.p.hypT = 6; }
  if (e.code === 'KeyF' && g.p.gad > 0) { g.p.gad--; g.p.hp = Math.min(g.p.mhp, g.p.hp + 1500); g.p.ammo = 3; }
};
window.onkeyup = function(e) { keys[e.code] = false; };
cv.onmousemove = function(e) { mouse.x = e.clientX; mouse.y = e.clientY; };
請謹慎使用程式碼。
cv.onmousedown = function(e) { if (g && g.run) { if (e.button === 0) mouse.down = true; if (e.button === 2) useSuper(g.p); } };
cv.onmouseup = function() { mouse.down = false; };
cv.oncontextmenu = function(e) { e.preventDefault(); };
function startMatch() {
var h = HEROES.find(function(x) { return x.id === rec.h; }) || HEROES.at(0);
var m = MODES.find(function(x) { return x.id === rec.m; }) || MODES.at(0);
document.getElementById('lobby').style.display = 'none';
document.getElementById('resultModal').style.display = 'none';
document.getElementById('hud').style.display = 'flex';
document.getElementById('hudModeName').textContent = m.name;
var obs = new Array(), ents = new Array();
for (var i = 0; i < 28; i++) obs.push({ x: 150 + Math.random() * (m.w - 300), y: 180 + Math.random() * (m.h - 360), w: 60, h: 60, brk: i % 2 === 0, hp: 1500 });
function mk(id, hd, tm, isP, x, y, boss) {
return { id: id, hd: hd, name: isP ? '你' : (boss ? '巨型Boss' : 'AI-' + id), tm: tm, isP: isP, boss: !!boss, x: x, y: y, ang: 0, r: boss ? 42 : 22, hp: boss ? 40000 : hd.hp, mhp: boss ? 40000 : hd.hp, ammo: 3, rel: 0, sup: 0, hyp: 0, hypT: 0, gad: 3, gems: 0, kills: 0, deaths: 0, dmg: 0, alive: true, resp: 0, inv: 0, cd: 0 };
}
var p = mk('p0', h, 0, true, m.w / 2, m.h - 140, false);
ents.push(p);
if (m.id === 'boss_fight') {
ents.push(mk('a1', HEROES.at(1), 0, false, m.w / 2 - 120, m.h - 140, false));
ents.push(mk('a2', HEROES.at(4), 0, false, m.w / 2 + 120, m.h - 140, false));
ents.push(mk('boss', HEROES.at(2), 1, false, m.w / 2, 200, true));
} else if (m.id.indexOf('showdown') === 0) {
for (var t = 0; t < m.teams; t++) for (var s = 0; s < m.size; s++) {
if (t === 0 && s === 0) continue;
var a = (t / m.teams) * Math.PI * 2;
ents.push(mk(t + '_' + s, HEROES.at((t + s) % HEROES.length), t, false, m.w / 2 + Math.cos(a) * 550, m.h / 2 + Math.sin(a) * 550, false));
}
} else {
for (var a1 = 1; a1 < m.size; a1++) ents.push(mk('a' + a1, HEROES.at(a1), 0, false, m.w / 2 + (a1 === 1 ? -140 : 140), m.h - 140, false));
for (var e1 = 0; e1 < m.size; e1++) ents.push(mk('e' + e1, HEROES.at((e1 + 3) % HEROES.length), 1, false, m.w / 2 + (e1 - 1) * 140, 140, false));
}
var safes = (m.id === 'heist' || m.id === 'siege') ? [{ tm: 0, x: m.w / 2, y: m.h - 100, hp: 25000 }, { tm: 1, x: m.w / 2, y: 100, hp: 25000 }] : new Array();
var ball = m.id === 'brawl_ball' ? { x: m.w / 2, y: m.h / 2, vx: 0, vy: 0 } : null;
g = { run: true, m: m, obs: obs, ents: ents, p: p, projs: new Array(), picks: new Array(), safes: safes, ball: ball, time: m.dur, spT: 2, s0: 0, s1: 0, z0: 0, z1: 0, cartY: m.h * 0.65 };
}
function shoot(b, sup) {
var hd = b.hd, cnt = sup ? hd.cnt + 4 : hd.cnt, spr = sup ? hd.spr * 1.4 : hd.spr;
for (var i = 0; i < cnt; i++) {
var off = cnt === 1 ? 0 : ((i / (cnt - 1)) - 0.5) * spr;
var a = b.ang + off;
g.projs.push({ oid: b.id, tm: b.tm, x: b.x + Math.cos(a) * 24, y: b.y + Math.sin(a) * 24, vx: Math.cos(a) * hd.pSpd, vy: Math.sin(a) * hd.pSpd, dmg: Math.round(hd.dmg * (b.hypT > 0 ? 1.25 : 1) * (sup ? 1.3 : 1)), life: hd.rng / hd.pSpd, col: sup ? '#facc15' : (b.tm === 0 ? '#38bdf8' : '#f87171') });
}
b.inv = 0;
}
function useSuper(b) {
if (!b.alive || b.sup < 100) return;
b.sup = 0;
if (b.hd.sup === 'heal') b.hp = Math.min(b.mhp, b.hp + 2500);
else if (b.hd.sup === 'invis') b.inv = 5;
else if (b.hd.sup === 'dash') { b.x = Math.max(40, Math.min(g.m.w - 40, b.x + Math.cos(b.ang) * 220)); b.y = Math.max(40, Math.min(g.m.h - 40, b.y + Math.sin(b.ang) * 220)); shoot(b, true); }
else shoot(b, true);
}
function update(dt) {
var m = g.m, p = g.p;
g.time -= dt; g.spT -= dt;
if (g.spT <= 0) {
g.spT = 4;
if (m.id === 'gem_grab') g.picks.push({ k: 'gem', x: m.w / 2 + (Math.random() - 0.5) * 60, y: m.h / 2 + (Math.random() - 0.5) * 60 });
else if (m.id.indexOf('showdown') === 0) g.picks.push({ k: 'cube', x: 150 + Math.random() * (m.w - 300), y: 150 + Math.random() * (m.h - 300) });
}
var cx = p.x - W / 2, cy = p.y - H / 2;
for (var idx = 0; idx < g.ents.length; idx++) {
var b = g.ents.at(idx);
if (!b.alive) {
if (m.resp) { b.resp -= dt; if (b.resp <= 0) { b.alive = true; b.hp = b.mhp; b.x = m.w / 2; b.y = b.tm === 0 ? m.h - 140 : 140; } }
continue;
}
if (b.ammo < 3) { b.rel += dt; if (b.rel >= 1.1) { b.ammo++; b.rel = 0; } }
if (b.cd > 0) b.cd -= dt;
if (b.inv > 0) b.inv -= dt;
if (b.hypT > 0) b.hypT -= dt;
var spd = b.hd.spd * (b.hypT > 0 ? 1.25 : 1);
if (b.isP) {
var dx = (keys['KeyD'] || keys['ArrowRight'] ? 1 : 0) - (keys['KeyA'] || keys['ArrowLeft'] ? 1 : 0);
var dy = (keys['KeyS'] || keys['ArrowDown'] ? 1 : 0) - (keys['KeyW'] || keys['ArrowUp'] ? 1 : 0);
if (dx || dy) { var l = Math.hypot(dx, dy); b.x += (dx / l) * spd * dt; b.y += (dy / l) * spd * dt; }
b.ang = Math.atan2((mouse.y + cy) - b.y, (mouse.x + cx) - b.x);
if (mouse.down && b.ammo >= 1 && b.cd <= 0) { b.ammo--; b.cd = 0.25; shoot(b, false); }
} else {
var tgt = null, md = 9999;
for (var o = 0; o < g.ents.length; o++) {
var other = g.ents.at(o);
if (other.alive && other.tm !== b.tm && other.inv <= 0) { var d = Math.hypot(other.x - b.x, other.y - b.y); if (d < md) { md = d; tgt = other; } }
}
if (tgt) {
b.ang = Math.atan2(tgt.y - b.y, tgt.x - b.x);
if (md > b.hd.rng * 0.7) { b.x += Math.cos(b.ang) * spd * 0.8 * dt; b.y += Math.sin(b.ang) * spd * 0.8 * dt; }
if (md < b.hd.rng && b.ammo >= 1 && b.cd <= 0) { b.ammo--; b.cd = 0.5; if (b.sup >= 100) useSuper(b); else shoot(b, false); }
}
}
b.x = Math.max(24, Math.min(m.w - 24, b.x)); b.y = Math.max(24, Math.min(m.h - 24, b.y));
for (var i = g.picks.length - 1; i >= 0; i--) {
var pk = g.picks.at(i);
if (Math.hypot(b.x - pk.x, b.y - pk.y) < b.r + 14) {
if (pk.k === 'gem') { b.gems++; if (b.tm === 0) g.s0++; else g.s1++; }
else { b.mhp += 400; b.hp += 400; }
g.picks.splice(i, 1);
}
}
}
for (var i = g.projs.length - 1; i >= 0; i--) {
var pr = g.projs.at(i);
pr.x += pr.vx * dt; pr.y += pr.vy * dt; pr.life -= dt;
if (pr.life <= 0) { g.projs.splice(i, 1); continue; }
var hit = false;
for (var j = g.obs.length - 1; j >= 0; j--) {
var ob = g.obs.at(j);
if (pr.x > ob.x && pr.x < ob.x + ob.w && pr.y > ob.y && pr.y < ob.y + ob.h) {
hit = true; if (ob.brk) { ob.hp -= pr.dmg; if (ob.hp <= 0) g.obs.splice(j, 1); } break;
}
}
if (hit) { g.projs.splice(i, 1); continue; }
for (var s = 0; s < g.safes.length; s++) {
var sf = g.safes.at(s);
if (sf.tm !== pr.tm && sf.hp > 0 && Math.hypot(pr.x - sf.x, pr.y - sf.y) < 45) { sf.hp = Math.max(0, sf.hp - pr.dmg); pr.life = 0; }
}
if (pr.life <= 0) { g.projs.splice(i, 1); continue; }
for (var k = 0; k < g.ents.length; k++) {
var tg = g.ents.at(k);
if (tg.alive && tg.tm !== pr.tm && Math.hypot(pr.x - tg.x, pr.y - tg.y) < tg.r + 8) {
tg.hp -= pr.dmg;
var ow = g.ents.find(function(e) { return e.id === pr.oid; });
if (ow) { ow.dmg += pr.dmg; ow.sup = Math.min(100, ow.sup + 20); ow.hyp = Math.min(100, ow.hyp + 10); }
if (tg.hp <= 0) {
tg.hp = 0; tg.alive = false; tg.resp = 3.5; tg.deaths++;
if (ow) { ow.kills++; if (m.id === 'wipeout' || m.id === 'bounty') { if (ow.tm === 0) g.s0++; else g.s1++; } }
for (var gm = 0; gm < tg.gems; gm++) g.picks.push({ k: 'gem', x: tg.x + (Math.random() - 0.5) * 30, y: tg.y + (Math.random() - 0.5) * 30 });
if (tg.tm === 0) g.s0 = Math.max(0, g.s0 - tg.gems); else g.s1 = Math.max(0, g.s1 - tg.gems);
tg.gems = 0;
}
g.projs.splice(i, 1); break;
}
}
}
if (g.ball) {
var bl = g.ball; bl.x += bl.vx * dt; bl.y += bl.vy * dt; bl.vx *= 0.94; bl.vy *= 0.94;
for (var bi = 0; bi < g.ents.length; bi++) {
var b2 = g.ents.at(bi);
if (b2.alive) { var d = Math.hypot(bl.x - b2.x, bl.y - b2.y); if (d < b2.r + 16 && d > 0) { bl.vx = ((bl.x - b2.x) / d) * 400; bl.vy = ((bl.y - b2.y) / d) * 400; } }
}
if (bl.y < 40 && Math.abs(bl.x - m.w / 2) < 150) { g.s0++; bl.x = m.w / 2; bl.y = m.h / 2; bl.vx = bl.vy = 0; }
if (bl.y > m.h - 40 && Math.abs(bl.x - m.w / 2) < 150) { g.s1++; bl.x = m.w / 2; bl.y = m.h / 2; bl.vx = bl.vy = 0; }
}
if (m.id === 'hot_zone') {
for (var zi = 0; zi < g.ents.length; zi++) {
var zb = g.ents.at(zi);
if (zb.alive && Math.hypot(zb.x - m.w / 2, zb.y - m.h / 2) < 150) { if (zb.tm === 0) g.z0 = Math.min(100, g.z0 + 8 * dt); else g.z1 = Math.min(100, g.z1 + 8 * dt); }
}
g.s0 = Math.floor(g.z0); g.s1 = Math.floor(g.z1);
}
if (m.id === 'payload') {
for (var ci = 0; ci < g.ents.length; ci++) {
var cb = g.ents.at(ci);
if (cb.alive && Math.hypot(cb.x - m.w / 2, cb.y - g.cartY) < 140) g.cartY += (cb.tm === 0 ? -45 : 35) * dt;
}
g.s0 = Math.max(0, Math.min(100, Math.round(((m.h * 0.65 - g.cartY) / (m.h * 0.5)) * 100)));
}
var win = null;
if ((m.id === 'gem_grab' || m.id === 'wipeout') && (g.s0 >= 10 || g.s1 >= 10)) win = g.s0 >= 10;
else if (m.id === 'brawl_ball' && (g.s0 >= 2 || g.s1 >= 2)) win = g.s0 >= 2;
else if (m.id === 'hot_zone' && (g.z0 >= 100 || g.z1 >= 100)) win = g.z0 >= 100;
else if (m.id === 'payload' && g.cartY <= m.h * 0.15) win = true;
else if ((m.id === 'heist' || m.id === 'siege') && (g.safes.at(0).hp <= 0 || g.safes.at(1).hp <= 0)) win = g.safes.at(1).hp <= 0;
else if (m.id === 'boss_fight' && !g.ents.find(function(e) { return e.boss; }).alive) win = true;
else if (m.id === 'knockout' || m.id.indexOf('showdown') === 0) {
var tms = {}; for (var ti = 0; ti < g.ents.length; ti++) if (g.ents.at(ti).alive) tms[g.ents.at(ti).tm] = true;
if (!tms[0]) win = false; else if (Object.keys(tms).length === 1) win = true;
}
if (win === null && g.time <= 0) win = g.s0 >= g.s1;
if (win !== null) {
g.run = false;
var dl = win ? 8 : -4; rec.t = Math.max(0, rec.t + dl); saveRec(rec);
document.getElementById('hud').style.display = 'none';
document.getElementById('resultModal').style.display = 'flex';
document.getElementById('resTitle').textContent = win ? '🎉 勝利！' : '💀 戰敗！';
document.getElementById('resDetails').innerHTML = '擊殺：' + p.kills + ' ｜ 陣亡：' + p.deaths + '
總傷害：' + p.dmg + '
獎盃變化：' + (dl > 0 ? '+' + dl : dl) + ' 🏆';
return;
}
var sec = Math.max(0, Math.ceil(g.time));
document.getElementById('hudTimer').textContent = Math.floor(sec / 60) + ':' + ('0' + (sec % 60)).slice(-2);
document.getElementById('hudScoreText').textContent = m.id.indexOf('showdown') === 0 ? ('存活：' + g.ents.filter(function(e) { return e.alive; }).length) : ('藍 ' + g.s0 + ' : ' + g.s1 + ' 紅');
document.getElementById('superTxt').textContent = Math.floor(p.sup) + '%';
document.getElementById('orbSuper').className = 'skill-orb' + (p.sup >= 100 ? ' ready' : '');
document.getElementById('hyperTxt').textContent = p.hypT > 0 ? p.hypT.toFixed(1) + 's' : Math.floor(p.hyp) + '%';
document.getElementById('orbHyper').className = 'skill-orb' + (p.hyp >= 100 || p.hypT > 0 ? ' ready' : '');
document.getElementById('gadgetTxt').textContent = p.gad;
}
function draw() {
ctx.fillStyle = '#090d16'; ctx.fillRect(0, 0, W, H);
if (!g) return;
var m = g.m, cx = g.p.x - W / 2, cy = g.p.y - H / 2;
ctx.save(); ctx.translate(-cx, -cy);
ctx.fillStyle = m.bg; ctx.fillRect(0, 0, m.w, m.h);
ctx.strokeStyle = '#ef4444'; ctx.lineWidth = 6; ctx.strokeRect(0, 0, m.w, m.h);
if (m.id === 'hot_zone') { ctx.strokeStyle = '#f43f5e'; ctx.beginPath(); ctx.arc(m.w / 2, m.h / 2, 150, 0, Math.PI * 2); ctx.stroke(); }
if (m.id === 'payload') { ctx.fillStyle = '#fb923c'; ctx.fillRect(m.w / 2 - 25, g.cartY - 20, 50, 40); }
for (var oi = 0; oi < g.obs.length; oi++) { var o = g.obs.at(oi); ctx.fillStyle = o.brk ? '#a16207' : '#334155'; ctx.fillRect(o.x, o.y, o.w, o.h); }
for (var si = 0; si < g.safes.length; si++) { var s = g.safes.at(si); if (s.hp > 0) { ctx.fillStyle = s.tm === 0 ? '#0284c7' : '#dc2626'; ctx.beginPath(); ctx.arc(s.x, s.y, 40, 0, Math.PI * 2); ctx.fill(); ctx.fillStyle = '#fff'; ctx.fillText(s.hp, s.x - 18, s.y); } }
for (var pi = 0; pi < g.picks.length; pi++) { var k = g.picks.at(pi); ctx.fillStyle = k.k === 'gem' ? '#c084fc' : '#4ade80'; ctx.beginPath(); ctx.arc(k.x, k.y, 10, 0, Math.PI * 2); ctx.fill(); }
if (g.ball) { ctx.fillStyle = '#fff'; ctx.beginPath(); ctx.arc(g.ball.x, g.ball.y, 15, 0, Math.PI * 2); ctx.fill(); }
for (var ei = 0; ei < g.ents.length; ei++) {
var b = g.ents.at(ei);
if (!b.alive || (b.inv > 0 && b.tm !== 0)) continue;
ctx.globalAlpha = b.inv > 0 ? 0.4 : 1;
ctx.fillStyle = b.hd.col; ctx.beginPath(); ctx.arc(b.x, b.y, b.r, 0, Math.PI * 2); ctx.fill();
ctx.strokeStyle = b.tm === 0 ? '#38bdf8' : '#f87171'; ctx.lineWidth = 3; ctx.stroke();
ctx.fillStyle = '#000'; ctx.fillRect(b.x - 24, b.y - b.r - 14, 48, 6);
ctx.fillStyle = '#4ade80'; ctx.fillRect(b.x - 24, b.y - b.r - 14, 48 * (b.hp / b.mhp), 6);
ctx.fillStyle = '#fff'; ctx.font = '12px sans-serif'; ctx.textAlign = 'center'; ctx.fillText(b.name, b.x, b.y - b.r - 18);
ctx.globalAlpha = 1;
}
for (var pri = 0; pri < g.projs.length; pri++) { var pr = g.projs.at(pri); ctx.fillStyle = pr.col; ctx.beginPath(); ctx.arc(pr.x, pr.y, 6, 0, Math.PI * 2); ctx.fill(); }
ctx.restore();
}
var lt = performance.now();
function loop(now) { var dt = Math.min(0.05, (now - lt) / 1000); lt = now; if (g && g.run) update(dt); draw(); requestAnimationFrame(loop); }
requestAnimationFrame(loop);
document.getElementById('startBtn').onclick = startMatch;
document.getElementById('quitBtn').onclick = function() { g.run = false; document.getElementById('hud').style.display = 'none'; document.getElementById('lobby').style.display = 'flex'; renderLobby(); };
document.getElementById('backLobbyBtn').onclick = function() { document.getElementById('resultModal').style.display = 'none'; document.getElementById('lobby').style.display = 'flex'; renderLobby(); };
