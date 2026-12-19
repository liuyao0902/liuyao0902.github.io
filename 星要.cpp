export type AppScreen = 'LOBBY' | 'PLAYING' | 'PAUSED' | 'RESULT';

export type HeroRole = 'sharpshooter' | 'tank' | 'assassin' | 'thrower' | 'support' | 'controller';

export type HeroRarity = 'starter' | 'rare' | 'super_rare' | 'epic' | 'mythic' | 'legendary';

export type AttackPattern =
  | 'spread'
  | 'burst'
  | 'sniper'
  | 'lob'
  | 'cone'
  | 'pierce'
  | 'twin'
  | 'dash_melee'
  | 'bounce'
  | 'boomerang'
  | 'beam'
  | 'orb';

export type SuperKind =
  | 'barrage'
  | 'dash_strike'
  | 'jump_slam'
  | 'heal_aura'
  | 'turret'
  | 'bear_summon'
  | 'invis'
  | 'meteor'
  | 'freeze_nova'
  | 'poison_cloud'
  | 'shield_charge'
  | 'teleport'
  | 'knockback_wave'
  | 'black_hole'
  | 'fire_trail';

export type HeadgearStyle =
  | 'bandana'
  | 'cap'
  | 'helmet'
  | 'hood'
  | 'crown'
  | 'visor'
  | 'beard'
  | 'ears'
  | 'mask'
  | 'goggles'
  | 'flower'
  | 'horns'
  | 'beanie'
  | 'turban';

export interface HeroDef {
  id: string;
  name: string;
  title: string;
  role: HeroRole;
  rarity: HeroRarity;
  maxHp: number;
  speed: number; // world px/s
  damage: number;
  range: number; // world px
  reloadTime: number; // seconds per ammo bar
  projCount: number;
  projSpread: number; // radians
  projSpeed: number;
  projRadius: number;
  attackPattern: AttackPattern;
  attackName: string;
  superKind: SuperKind;
  superName: string;
  superDesc: string;
  superChargePerHit: number; // 0..100
  primaryColor: string;
  secondaryColor: string;
  accentColor: string;
  skinColor: string;
  headgear: HeadgearStyle;
}

export type ModeId =
  | 'gem_grab'
  | 'showdown_solo'
  | 'showdown_duo'
  | 'brawl_ball'
  | 'heist'
  | 'bounty'
  | 'hot_zone'
  | 'knockout'
  | 'boss_fight'
  | 'siege'
  | 'payload'
  | 'wipeout';

export type ArenaTheme = 'desert' | 'stadium' | 'canyon' | 'oasis' | 'mine' | 'temple' | 'ice' | 'volcano';

export interface ModeDef {
  id: ModeId;
  name: string;
  shortDesc: string;
  formatLabel: string; // e.g., 3v3, 10人單人, 5隊雙人, 3v1頭目
  winRule: string;
  theme: ArenaTheme;
  accentColor: string;
  durationSec: number; // 0 = no strict timeout or long
  teamSize: number;
  numTeams: number;
  mapWidth: number;
  mapHeight: number;
  hasRespawn: boolean;
}

export interface TileObstacle {
  x: number;
  y: number;
  w: number;
  h: number;
  kind: 'wall' | 'crate' | 'barrel' | 'cactus' | 'water' | 'bush';
  hp: number;
  maxHp: number;
  breakable: boolean;
}

export interface BrawlerEntity {
  id: string;
  heroId: string;
  name: string;
  team: number; // 0 = player team, 1+ = enemy teams
  isPlayer: boolean;
  isBoss?: boolean;
  x: number;
  y: number;
  vx: number;
  vy: number;
  aimAngle: number;
  radius: number;
  hp: number;
  maxHp: number;
  ammo: number;
  maxAmmo: number;
  reloadTimer: number;
  superCharge: number; // 0..100
  gems: number;
  cubes: number;
  stars: number;
  bolts: number;
  kills: number;
  deaths: number;
  damageDealt: number;
  alive: boolean;
  respawnTimer: number;
  hitFlash: number;
  shieldTimer: number;
  invisTimer: number;
  speedBoostTimer: number;
  freezeTimer: number;
  burnTimer: number;
  dashTimer: number;
  dashVx: number;
  dashVy: number;
  jumpTimer: number;
  jumpStartX: number;
  jumpStartY: number;
  jumpTargetX: number;
  jumpTargetY: number;
  inBush: boolean;
  regenDelay: number;
  fireCooldown: number;
  aiDecisionTimer: number;
  aiTargetAngle: number;
  aiStrafeDir: number;
  bossAttackTimer: number;
  bossPhase: number;
  walkCycle: number;
  gadgetCharges: number;
  gadgetCooldown: number;
  gadgetMaxCooldown: number;
  gadgetKind: string;
  starPowerKind: string;
  gearIds: string[];
  hyperCharge: number; // 0..100
  hyperActiveTimer: number;
  hyperSpeedBonus: number;
  hyperDamageBonus: number;
  hyperShieldBonus: number;
  hyperDuration: number;
}

export interface ProjectileEntity {
  id: string;
  ownerId: string;
  team: number;
  x: number;
  y: number;
  vx: number;
  vy: number;
  radius: number;
  damage: number;
  life: number;
  maxLife: number;
  color: string;
  accentColor: string;
  pierce: boolean;
  lob: boolean;
  bouncesLeft: number;
  isSuper: boolean;
  isBoomerang?: boolean;
  returning?: boolean;
  hitIds: Set<string>;
  splashRadius?: number;
  freezeOnHit?: number;
  burnOnHit?: number;
  knockback?: number;
  superGain: number;
}

export interface SummonEntity {
  id: string;
  ownerId: string;
  team: number;
  kind: 'turret' | 'bear' | 'siege_bot';
  x: number;
  y: number;
  radius: number;
  hp: number;
  maxHp: number;
  speed: number;
  damage: number;
  range: number;
  attackCooldown: number;
  hitFlash: number;
  color: string;
}

export interface PickupEntity {
  id: string;
  kind: 'gem' | 'cube' | 'bolt' | 'heal_pack' | 'star';
  x: number;
  y: number;
  vx: number;
  vy: number;
  bobPhase: number;
}

export interface GroundHazard {
  id: string;
  ownerId: string;
  team: number;
  kind: 'heal' | 'poison' | 'fire' | 'black_hole' | 'meteor_warn' | 'boss_laser';
  x: number;
  y: number;
  radius: number;
  timer: number;
  maxTimer: number;
  tickTimer: number;
  damage: number;
}

export interface Particle {
  x: number;
  y: number;
  vx: number;
  vy: number;
  size: number;
  color: string;
  life: number;
  maxLife: number;
  gravity?: number;
}

export interface FloatingNumber {
  x: number;
  y: number;
  vy: number;
  text: string;
  color: string;
  life: number;
  maxLife: number;
  scale: number;
}

export interface SafeObj {
  team: number;
  x: number;
  y: number;
  radius: number;
  hp: number;
  maxHp: number;
  hitFlash: number;
  turretCooldown: number;
}

export interface HotZoneObj {
  x: number;
  y: number;
  radius: number;
  ownerTeam: number; // -1 none, 0 blue, 1 red, 2 contested
}

export interface BallObj {
  x: number;
  y: number;
  vx: number;
  vy: number;
  radius: number;
  carrierId: string | null;
  superKick: boolean;
}

export interface CartObj {
  team: number;
  x: number;
  y: number;
  startY: number;
  goalY: number;
  progress: number; // 0..1
  speed: number;
}

export interface KillFeedItem {
  id: string;
  killerName: string;
  killerTeam: number;
  victimName: string;
  victimTeam: number;
  life: number;
}

export interface TutorialState {
  active: boolean;
  stepIndex: number; // 0..6 (6 = completed)
  totalSteps: number;
  title: string;
  hint: string;
  hotkey: string;
  completed: boolean;
}

export interface HudSnapshot {
  modeId: ModeId;
  timeRemaining: number;
  team0Score: number;
  team1Score: number;
  aliveTeams: number;
  alivePlayers: number;
  playerRank: number;
  countdownTimer: number; // gem grab / brawl ball countdown
  countdownTeam: number; // -1 none, 0 blue, 1 red
  roundNum: number;
  roundWins0: number;
  roundWins1: number;
  zonePct0: number;
  zonePct1: number;
  bossHpPct: number;
  siegeActiveTeam: number;
  playerHp: number;
  playerMaxHp: number;
  playerAmmo: number;
  playerMaxAmmo: number;
  playerSuper: number;
  playerGems: number;
  playerCubes: number;
  playerStars: number;
  playerAlive: boolean;
  playerRespawn: number;
  hasBall: boolean;
  playerGadgetCharges: number;
  playerGadgetCooldown: number;
  playerGadgetMaxCooldown: number;
  playerGadgetName: string;
  playerHyperCharge: number;
  playerHyperActive: number;
  playerHyperName: string;
  bannerText: string | null;
  bannerColor: string;
  killFeed: KillFeedItem[];
  paused: boolean;
  finished: boolean;
  tutorial?: TutorialState;
}

export interface MatchResult {
  victory: boolean;
  draw: boolean;
  modeId: ModeId;
  heroId: string;
  rank: number; // for showdown
  totalPlayers: number;
  trophiesDelta: number;
  kills: number;
  deaths: number;
  damageDealt: number;
  mvpName: string;
  scoreSummary: string;
  durationSec: number;
}

export interface BrawlRecords {
  totalTrophies: number;
  wins: number;
  losses: number;
  heroTrophies: Record<string, number>;
  favoriteHeroId: string;
  favoriteModeId: ModeId;
  bestShowdownWins: number;
}
4. src/brawl/modes.ts
Ts
import type { ArenaTheme, ModeDef, ModeId } from './types';

export const MODES: ModeDef[] = [
  {
    id: 'gem_grab',
    name: '寶石爭奪戰',
    shortDesc: '中央礦井噴發紫色寶石，先集滿 10 顆並守住 12 秒獲勝！',
    formatLabel: '3v3',
    winRule: '持有 10 顆寶石倒數 12 秒',
    theme: 'mine',
    accentColor: '#a855f7',
    durationSec: 180,
    teamSize: 3,
    numTeams: 2,
    mapWidth: 1320,
    mapHeight: 1620,
    hasRespawn: true,
  },
  {
    id: 'showdown_solo',
    name: '荒野決鬥（單人）',
    shortDesc: '10 人大逃殺！擊碎能量箱強化戰力，毒霧縮圈活到最後！',
    formatLabel: '10 人單人',
    winRule: '存活至最後 1 名玩家',
    theme: 'desert',
    accentColor: '#22c55e',
    durationSec: 0,
    teamSize: 1,
    numTeams: 10,
    mapWidth: 1920,
    mapHeight: 1920,
    hasRespawn: false,
  },
  {
    id: 'showdown_duo',
    name: '荒野決鬥（雙人）',
    shortDesc: '5 隊雙人大亂鬥！與 AI 隊友攜手奪取能量方塊存活到最後！',
    formatLabel: '5 隊雙人',
    winRule: '隊伍存活至最後 1 隊',
    theme: 'canyon',
    accentColor: '#10b981',
    durationSec: 0,
    teamSize: 2,
    numTeams: 5,
    mapWidth: 1920,
    mapHeight: 1920,
    hasRespawn: true,
  },
  {
    id: 'brawl_ball',
    name: '亂鬥足球',
    shortDesc: '搶球盤帶射門！左鍵傳射，大絕可踢出破牆烈焰射門！',
    formatLabel: '3v3',
    winRule: '先攻進 2 球獲勝',
    theme: 'stadium',
    accentColor: '#38bdf8',
    durationSec: 150,
    teamSize: 3,
    numTeams: 2,
    mapWidth: 1260,
    mapHeight: 1560,
    hasRespawn: true,
  },
  {
    id: 'heist',
    name: '金庫攻防',
    shortDesc: '全力轟炸敵方金庫，同時守住自家保險箱不被拆毀！',
    formatLabel: '3v3',
    winRule: '擊毀敵方金庫或血量較高',
    theme: 'volcano',
    accentColor: '#f97316',
    durationSec: 150,
    teamSize: 3,
    numTeams: 2,
    mapWidth: 1320,
    mapHeight: 1620,
    hasRespawn: true,
  },
  {
    id: 'bounty',
    name: '賞金獵人',
    shortDesc: '擊敗對手疊加賞金星數！中央藍星可作為平手決勝關鍵！',
    formatLabel: '3v3',
    winRule: '時間結束時賞金星最多者勝',
    theme: 'temple',
    accentColor: '#06b6d4',
    durationSec: 120,
    teamSize: 3,
    numTeams: 2,
    mapWidth: 1320,
    mapHeight: 1580,
    hasRespawn: true,
  },
  {
    id: 'hot_zone',
    name: '據點搶奪',
    shortDesc: '站進發光據點區域佔領進度，先達到 100% 即刻奪冠！',
    formatLabel: '3v3',
    winRule: '團隊據點進度達 100%',
    theme: 'oasis',
    accentColor: '#f43f5e',
    durationSec: 160,
    teamSize: 3,
    numTeams: 2,
    mapWidth: 1320,
    mapHeight: 1580,
    hasRespawn: true,
  },
  {
    id: 'knockout',
    name: '淘汰賽',
    shortDesc: '三戰兩勝制！每回合陣亡無法復活，考驗操作與團隊集火！',
    formatLabel: '3v3',
    winRule: '先贏得 2 回合全殲對手',
    theme: 'ice',
    accentColor: '#60a5fa',
    durationSec: 90,
    teamSize: 3,
    numTeams: 2,
    mapWidth: 1260,
    mapHeight: 1480,
    hasRespawn: false,
  },
  {
    id: 'boss_fight',
    name: '決戰機器人',
    shortDesc: '聯手 2 位隊友圍剿狂暴巨型機甲 Boss，閃避雷射與轟炸！',
    formatLabel: '3v1 頭目',
    winRule: '擊敗巨型機甲 Boss',
    theme: 'volcano',
    accentColor: '#ef4444',
    durationSec: 180,
    teamSize: 3,
    numTeams: 2,
    mapWidth: 1480,
    mapHeight: 1480,
    hasRespawn: true,
  },
  {
    id: 'siege',
    name: '機器人奪城',
    shortDesc: '搶奪地圖螺絲召喚超巨型攻城機甲，搭配砲塔攻陷敵方核心！',
    formatLabel: '3v3',
    winRule: '摧毀敵方攻城核心',
    theme: 'mine',
    accentColor: '#eab308',
    durationSec: 160,
    teamSize: 3,
    numTeams: 2,
    mapWidth: 1340,
    mapHeight: 1680,
    hasRespawn: true,
  },
  {
    id: 'payload',
    name: '極限推車',
    shortDesc: '靠近自家礦車推進軌道，同時阻攔敵方推進並率先抵達終點！',
    formatLabel: '3v3',
    winRule: '礦車率先抵達軌道終點',
    theme: 'canyon',
    accentColor: '#fb923c',
    durationSec: 160,
    teamSize: 3,
    numTeams: 2,
    mapWidth: 1360,
    mapHeight: 1660,
    hasRespawn: true,
  },
  {
    id: 'wipeout',
    name: '獵殺大作戰',
    shortDesc: '純粹熱血的團隊對決，先取得 10 次擊殺的隊伍立刻獲勝！',
    formatLabel: '3v3',
    winRule: '團隊率先達成 10 次擊殺',
    theme: 'temple',
    accentColor: '#ec4899',
    durationSec: 150,
    teamSize: 3,
    numTeams: 2,
    mapWidth: 1280,
    mapHeight: 1520,
    hasRespawn: true,
  },
];

export const MODE_MAP: Record<ModeId, ModeDef> = Object.fromEntries(
  MODES.map((m) => [m.id, m])
) as Record<ModeId, ModeDef>;

export const TOTAL_MODES = MODES.length;

export const THEME_PALETTES: Record<
  ArenaTheme,
  {
    floorA: string;
    floorB: string;
    border: string;
    wallTop: string;
    wallSide: string;
    bush: string;
    bushHighlight: string;
    crate: string;
    crateStripe: string;
  }
> = {
  desert: {
    floorA: '#e7bd72',
    floorB: '#dba85c',
    border: '#a15a33',
    wallTop: '#c96f3b',
    wallSide: '#8c4420',
    bush: '#2d9e49',
    bushHighlight: '#50c966',
    crate: '#a66d36',
    crateStripe: '#d49a58',
  },
  canyon: {
    floorA: '#d99864',
    floorB: '#cc8650',
    border: '#7d3a24',
    wallTop: '#b85335',
    wallSide: '#782f1b',
    bush: '#2e8b57',
    bushHighlight: '#4ab875',
    crate: '#8f5a30',
    crateStripe: '#c2854d',
  },
  stadium: {
    floorA: '#43a047',
    floorB: '#388e3c',
    border: '#1e3a5f',
    wallTop: '#3b82f6',
    wallSide: '#1d4ed8',
    bush: '#1b5e20',
    bushHighlight: '#4caf50',
    crate: '#d97706',
    crateStripe: '#fde047',
  },
  oasis: {
    floorA: '#ebd08a',
    floorB: '#dfc174',
    border: '#0f766e',
    wallTop: '#14b8a6',
    wallSide: '#0f766e',
    bush: '#15803d',
    bushHighlight: '#4ade80',
    crate: '#92400e',
    crateStripe: '#fbbf24',
  },
  mine: {
    floorA: '#7a7f96',
    floorB: '#6a6f87',
    border: '#312e81',
    wallTop: '#6366f1',
    wallSide: '#3730a3',
    bush: '#0f766e',
    bushHighlight: '#2dd4bf',
    crate: '#7c5333',
    crateStripe: '#c48f5a',
  },
  temple: {
    floorA: '#94c9a9',
    floorB: '#81ba98',
    border: '#365314',
    wallTop: '#78716c',
    wallSide: '#44403c',
    bush: '#166534',
    bushHighlight: '#4ade80',
    crate: '#a16207',
    crateStripe: '#eab308',
  },
  ice: {
    floorA: '#bae6fd',
    floorB: '#9ed9fa',
    border: '#1e40af',
    wallTop: '#3b82f6',
    wallSide: '#1e3a8a',
    bush: '#0284c7',
    bushHighlight: '#7dd3fc',
    crate: '#475569',
    crateStripe: '#94a3b8',
  },
  volcano: {
    floorA: '#57534e',
    floorB: '#44403c',
    border: '#991b1b',
    wallTop: '#b91c1c',
    wallSide: '#7f1d1d',
    bush: '#b45309',
    bushHighlight: '#fb923c',
    crate: '#78350f',
    crateStripe: '#f59e0b',
  },
};
5. src/brawl/audio.ts
Ts
class BrawlSound {
  private ctx: AudioContext | null = null;
  public muted = false;

  private ensure(): AudioContext | null {
    if (this.muted || typeof window === 'undefined') return null;
    if (!this.ctx) {
      const Ctx =
        window.AudioContext ||
        (window as unknown as { webkitAudioContext: typeof AudioContext }).webkitAudioContext;
      if (!Ctx) return null;
      this.ctx = new Ctx();
    }
    if (this.ctx.state === 'suspended') {
      this.ctx.resume().catch(() => {});
    }
    return this.ctx;
  }

  private tone(
    f0: number,
    f1: number,
    dur: number,
    type: OscillatorType,
    vol = 0.06,
    delay = 0
  ) {
    const ctx = this.ensure();
    if (!ctx) return;
    const t = ctx.currentTime + delay;
    const osc = ctx.createOscillator();
    const g = ctx.createGain();
    osc.type = type;
    osc.frequency.setValueAtTime(f0, t);
    if (f1 !== f0) osc.frequency.exponentialRampToValueAtTime(Math.max(30, f1), t + dur);
    g.gain.setValueAtTime(0.0001, t);
    g.gain.linearRampToValueAtTime(vol, t + 0.01);
    g.gain.exponentialRampToValueAtTime(0.0001, t + dur);
    osc.connect(g);
    g.connect(ctx.destination);
    osc.start(t);
    osc.stop(t + dur + 0.02);
  }

  private noise(dur: number, vol = 0.06, lp = 1400) {
    const ctx = this.ensure();
    if (!ctx) return;
    const len = Math.floor(ctx.sampleRate * dur);
    const buf = ctx.createBuffer(1, len, ctx.sampleRate);
    const data = buf.getChannelData(0);
    for (let i = 0; i < len; i++) {
      data[i] = (Math.random() * 2 - 1) * (1 - i / len);
    }
    const src = ctx.createBufferSource();
    src.buffer = buf;
    const filter = ctx.createBiquadFilter();
    filter.type = 'lowpass';
    filter.frequency.value = lp;
    const g = ctx.createGain();
    g.gain.setValueAtTime(vol, ctx.currentTime);
    g.gain.exponentialRampToValueAtTime(0.0001, ctx.currentTime + dur);
    src.connect(filter);
    filter.connect(g);
    g.connect(ctx.destination);
    src.start();
  }

  public shoot(heavy = false) {
    if (heavy) {
      this.noise(0.11, 0.075, 1100);
      this.tone(190, 58, 0.12, 'sawtooth', 0.055);
    } else {
      this.tone(420, 140, 0.075, 'triangle', 0.05);
      this.noise(0.05, 0.03, 1800);
    }
  }

  public hit() {
    this.tone(280, 160, 0.055, 'square', 0.03);
  }

  public kill() {
    this.tone(520, 780, 0.08, 'triangle', 0.07);
    this.tone(780, 1120, 0.12, 'sine', 0.065, 0.06);
  }

  public superUse() {
    this.noise(0.22, 0.1, 1500);
    this.tone(220, 620, 0.18, 'sawtooth', 0.07);
    this.tone(440, 880, 0.22, 'triangle', 0.06, 0.05);
  }

  public gadgetUse() {
    this.tone(660, 990, 0.09, 'sine', 0.075);
    this.tone(880, 1320, 0.11, 'triangle', 0.06, 0.05);
  }

  public hypercharge() {
    this.noise(0.28, 0.11, 2200);
    const notes = [330, 495, 660, 990, 1320];
    notes.forEach((n, i) => {
      this.tone(n, n * 1.15, 0.24, 'sawtooth', 0.055, i * 0.045);
    });
  }

  public pickup() {
    this.tone(580, 880, 0.075, 'sine', 0.06);
    this.tone(880, 1220, 0.09, 'triangle', 0.05, 0.045);
  }

  public goal() {
    const chord = [392, 523.25, 659.25, 783.99];
    chord.forEach((f, i) => this.tone(f, f * 1.02, 0.36, 'sawtooth', 0.055, i * 0.05));
  }

  public victory() {
    [523.25, 659.25, 783.99, 1046.5].forEach((f, i) => {
      this.tone(f, f * 1.01, 0.28, 'triangle', 0.08, i * 0.09);
    });
  }

  public defeat() {
    this.tone(240, 165, 0.24, 'sawtooth', 0.065);
    this.tone(175, 92, 0.38, 'sawtooth', 0.07, 0.16);
  }
}

export const brawlSound = new BrawlSound();
6. src/brawl/storage.ts
Ts
import { DEFAULT_LOADOUT, type HeroLoadoutSelection } from './loadout';
import type { BrawlRecords, ModeId } from './types';

const STORAGE_KEY = 'star_brawl_records_v2';
const LOADOUT_KEY = 'star_brawl_loadouts_v1';

const DEFAULT_RECORDS: BrawlRecords = {
  totalTrophies: 0,
  wins: 0,
  losses: 0,
  heroTrophies: {},
  favoriteHeroId: 'shelly_blaze',
  favoriteModeId: 'gem_grab',
  bestShowdownWins: 0,
};

export function loadBrawlRecords(): BrawlRecords {
  if (typeof window === 'undefined') return { ...DEFAULT_RECORDS };
  try {
    const raw = window.localStorage.getItem(STORAGE_KEY);
    if (!raw) return { ...DEFAULT_RECORDS };
    const parsed = JSON.parse(raw) as Partial<BrawlRecords>;
    return {
      totalTrophies: typeof parsed.totalTrophies === 'number' ? parsed.totalTrophies : 0,
      wins: typeof parsed.wins === 'number' ? parsed.wins : 0,
      losses: typeof parsed.losses === 'number' ? parsed.losses : 0,
      heroTrophies:
        parsed.heroTrophies && typeof parsed.heroTrophies === 'object'
          ? parsed.heroTrophies
          : {},
      favoriteHeroId:
        typeof parsed.favoriteHeroId === 'string' ? parsed.favoriteHeroId : 'shelly_blaze',
      favoriteModeId:
        typeof parsed.favoriteModeId === 'string' ? (parsed.favoriteModeId as ModeId) : 'gem_grab',
      bestShowdownWins:
        typeof parsed.bestShowdownWins === 'number' ? parsed.bestShowdownWins : 0,
    };
  } catch {
    return { ...DEFAULT_RECORDS };
  }
}

export function saveBrawlRecords(records: BrawlRecords): void {
  if (typeof window === 'undefined') return;
  try {
    window.localStorage.setItem(STORAGE_KEY, JSON.stringify(records));
  } catch {

  }
}

export function updateBrawlResult(
  heroId: string,
  modeId: ModeId,
  victory: boolean,
  trophiesDelta: number
): BrawlRecords {
  const prev = loadBrawlRecords();
  const prevHeroT = prev.heroTrophies[heroId] ?? 0;
  const nextHeroT = Math.max(0, prevHeroT + trophiesDelta);
  const deltaActual = nextHeroT - prevHeroT;

  const next: BrawlRecords = {
    ...prev,
    totalTrophies: Math.max(0, prev.totalTrophies + deltaActual),
    wins: victory ? prev.wins + 1 : prev.wins,
    losses: victory ? prev.losses : prev.losses + 1,
    heroTrophies: { ...prev.heroTrophies, [heroId]: nextHeroT },
    favoriteHeroId: heroId,
    favoriteModeId: modeId,
    bestShowdownWins:
      victory && (modeId === 'showdown_solo' || modeId === 'showdown_duo')
        ? prev.bestShowdownWins + 1
        : prev.bestShowdownWins,
  };
  saveBrawlRecords(next);
  return next;
}

export function loadHeroLoadout(heroId: string): HeroLoadoutSelection {
  if (typeof window === 'undefined') return { ...DEFAULT_LOADOUT };
  try {
    const raw = window.localStorage.getItem(LOADOUT_KEY);
    if (!raw) return { ...DEFAULT_LOADOUT };
    const map = JSON.parse(raw) as Record<string, HeroLoadoutSelection>;
    const saved = map[heroId];
    if (!saved) return { ...DEFAULT_LOADOUT };
    return {
      gadgetIndex: saved.gadgetIndex === 1 ? 1 : 0,
      starPowerIndex: saved.starPowerIndex === 1 ? 1 : 0,
      gearIds:
        Array.isArray(saved.gearIds) && saved.gearIds.length === 2
          ? [saved.gearIds[0], saved.gearIds[1]]
          : ['damage', 'shield'],
    };
  } catch {
    return { ...DEFAULT_LOADOUT };
  }
}

export function saveHeroLoadout(heroId: string, loadout: HeroLoadoutSelection): void {
  if (typeof window === 'undefined') return;
  try {
    const raw = window.localStorage.getItem(LOADOUT_KEY);
    const map = raw ? (JSON.parse(raw) as Record<string, HeroLoadoutSelection>) : {};
    map[heroId] = loadout;
    window.localStorage.setItem(LOADOUT_KEY, JSON.stringify(map));
  } catch {

  }
}
