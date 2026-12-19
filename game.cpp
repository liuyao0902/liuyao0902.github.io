import { Home, BookOpen, Play, RotateCcw } from 'lucide-react';
import { useCallback, useEffect, useRef, useState } from 'react';
import { brawlSound } from './brawl/audio';
import { BrawlEngine } from './brawl/engine';
import { HERO_MAP } from './brawl/heroes';
import { type HeroLoadoutSelection } from './brawl/loadout';
import {
  loadBrawlRecords,
  loadHeroLoadout,
  saveHeroLoadout,
  updateBrawlResult,
} from './brawl/storage';
import type {
  AppScreen,
  BrawlRecords,
  HudSnapshot,
  MatchResult,
  ModeId,
} from './brawl/types';
import { GameHUD } from './components/brawl/GameHUD';
import { HeroRosterModal } from './components/brawl/HeroRosterModal';
import { ModePickerModal } from './components/brawl/ModePickerModal';
import { ResultModal } from './components/brawl/ResultModal';
import { TitleLobby } from './components/brawl/TitleLobby';
import { TutorialModal } from './components/brawl/TutorialModal';

export default function App() {
  const [records, setRecords] = useState<BrawlRecords>(() => loadBrawlRecords());
  const [screen, setScreen] = useState<AppScreen>('LOBBY');
  const [heroId, setHeroId] = useState<string>(() =>
    HERO_MAP[records.favoriteHeroId] ? records.favoriteHeroId : 'shelly_blaze'
  );
  const [modeId, setModeId] = useState<ModeId>(() => records.favoriteModeId || 'gem_grab');
  const [loadout, setLoadout] = useState<HeroLoadoutSelection>(() =>
    loadHeroLoadout(HERO_MAP[records.favoriteHeroId] ? records.favoriteHeroId : 'shelly_blaze')
  );
  const [muted, setMuted] = useState(false);
  const [showHeroes, setShowHeroes] = useState(false);
  const [showModes, setShowModes] = useState(false);
  const [showTutorial, setShowTutorial] = useState(false);
  const [isTutorialRun, setIsTutorialRun] = useState(false);
  const [hud, setHud] = useState<HudSnapshot | null>(null);
  const [result, setResult] = useState<MatchResult | null>(null);
  const [matchKey, setMatchKey] = useState(0);

  const canvasRef = useRef<HTMLCanvasElement | null>(null);
  const engineRef = useRef<BrawlEngine | null>(null);

  const handleSelectHero = useCallback((nextId: string) => {
    setHeroId(nextId);
    setLoadout(loadHeroLoadout(nextId));
  }, []);

  const handleChangeLoadout = useCallback(
    (next: HeroLoadoutSelection) => {
      setLoadout(next);
      saveHeroLoadout(heroId, next);
    },
    [heroId]
  );

  const handleToggleMute = useCallback(() => {
    setMuted((prev) => {
      brawlSound.muted = !prev;
      return !prev;
    });
  }, []);

  const handleStartMatch = useCallback(() => {
    setShowHeroes(false);
    setShowModes(false);
    setShowTutorial(false);
    setIsTutorialRun(false);
    setResult(null);
    setHud(null);
    setMatchKey((k) => k + 1);
    setScreen('PLAYING');
  }, []);

  const handleStartTutorial = useCallback(() => {
    setShowHeroes(false);
    setShowModes(false);
    setShowTutorial(false);
    setIsTutorialRun(true);
    setResult(null);
    setHud(null);
    setMatchKey((k) => k + 1);
    setScreen('PLAYING');
  }, []);

  const handleTogglePause = useCallback(() => {
    setScreen((prev) => {
      if (prev === 'PLAYING') {
        engineRef.current?.setPaused(true);
        return 'PAUSED';
      }
      if (prev === 'PAUSED') {
        engineRef.current?.setPaused(false);
        return 'PLAYING';
      }
      return prev;
    });
  }, []);

  // Mount/destroy isolated 60fps Canvas Engine
  useEffect(() => {
    if (screen !== 'PLAYING' && screen !== 'PAUSED' && screen !== 'RESULT') {
      engineRef.current?.destroy();
      engineRef.current = null;
      return;
    }
    if (engineRef.current && matchKey === (engineRef.current as unknown as { __mk?: number }).__mk) {
      return;
    }
    engineRef.current?.destroy();
    const canvas = canvasRef.current;
    if (!canvas) return;

    const eng = new BrawlEngine(
      canvas,
      modeId,
      heroId,
      loadout,
      {
        onHudUpdate: (nextHud) => setHud(nextHud),
        onMatchEnd: (res) => {
          setResult(res);
          setRecords(updateBrawlResult(res.heroId, res.modeId, res.victory, res.trophiesDelta));
          setScreen('RESULT');
        },
      },
      isTutorialRun
    );
    (eng as unknown as { __mk?: number }).__mk = matchKey;
    engineRef.current = eng;
    eng.start();

    return () => {
      eng.destroy();
      if (engineRef.current === eng) engineRef.current = null;
    };
    // Only recreate engine when a brand-new match starts
    // eslint-disable-next-line react-hooks/exhaustive-deps
  }, [matchKey]);

  // Global keyboard shortcuts (Esc pause, Enter quick start)
  useEffect(() => {
    const onKey = (e: KeyboardEvent) => {
      if (e.key === 'Escape') {
        if (showTutorial) {
          setShowTutorial(false);
          return;
        }
        if (showHeroes) {
          setShowHeroes(false);
          return;
        }
        if (showModes) {
          setShowModes(false);
          return;
        }
        if (screen === 'PLAYING' || screen === 'PAUSED') {
          handleTogglePause();
        }
        return;
      }
      if (showHeroes || showModes || showTutorial) return;
      if (screen === 'LOBBY' && e.key === 'Enter') {
        e.preventDefault();
        handleStartMatch();
      }
    };
    window.addEventListener('keydown', onKey);
    return () => window.removeEventListener('keydown', onKey);
  }, [screen, showHeroes, showModes, showTutorial, handleTogglePause, handleStartMatch]);

  const handleBackLobby = useCallback(() => {
    engineRef.current?.destroy();
    engineRef.current = null;
    setHud(null);
    setResult(null);
    setScreen('LOBBY');
  }, []);

  if (screen === 'LOBBY') {
    return (
      <>
        <TitleLobby
          heroId={heroId}
          modeId={modeId}
          loadout={loadout}
          records={records}
          muted={muted}
          onOpenHeroes={() => setShowHeroes(true)}
          onOpenModes={() => setShowModes(true)}
          onOpenTutorial={() => setShowTutorial(true)}
          onStartTraining={handleStartTutorial}
          onStart={handleStartMatch}
          onToggleMute={handleToggleMute}
        />
        {showHeroes && (
          <HeroRosterModal
            selectedHeroId={heroId}
            loadout={loadout}
            heroTrophies={records.heroTrophies}
            onSelectHero={handleSelectHero}
            onChangeLoadout={handleChangeLoadout}
            onClose={() => setShowHeroes(false)}
          />
        )}
        {showModes && (
          <ModePickerModal
            selectedModeId={modeId}
            onSelectMode={setModeId}
            onClose={() => setShowModes(false)}
          />
        )}
        {showTutorial && (
          <TutorialModal
            onStartTraining={handleStartTutorial}
            onClose={() => setShowTutorial(false)}
          />
        )}
      </>
    );
  }

  return (
    <div className="relative h-screen w-screen overflow-hidden bg-[#0e1a2b]">
      {/* Isolated 60fps Game Viewport */}
      <canvas
        ref={canvasRef}
        className="block h-full w-full cursor-crosshair"
      />

      {/* Low-occlusion Perimeter HUD */}
      {hud && screen !== 'RESULT' && (
        <GameHUD
          hud={hud}
          muted={muted}
          onTogglePause={handleTogglePause}
          onToggleMute={handleToggleMute}
          onTriggerSuper={() => engineRef.current?.triggerSuper()}
          onTriggerGadget={() => engineRef.current?.triggerGadget()}
          onTriggerHyper={() => engineRef.current?.triggerHypercharge()}
          onExitTutorial={handleBackLobby}
          onStartRealMatch={handleStartMatch}
        />
      )}

      {/* Pause Modal */}
      {screen === 'PAUSED' && (
        <div className="fixed inset-0 z-40 flex items-center justify-center bg-black/70 p-4">
          <div
            role="dialog"
            aria-modal="true"
            className="brawl-outline anim-pop-in flex w-full max-w-xs flex-col gap-3 rounded-2xl bg-[#122238] p-6 text-center text-white"
          >
            <h2 className="text-2xl font-black brawl-text-stroke-sm">遊戲暫停</h2>
            <button
              type="button"
              onClick={handleTogglePause}
              className="brawl-btn inline-flex items-center justify-center gap-2 rounded-xl bg-amber-400 py-3 text-sm font-black text-slate-950 cursor-pointer"
            >
              <Play className="w-4 h-4 fill-current" />
              <span>繼續對戰</span>
            </button>
            <button
              type="button"
              onClick={() => setShowTutorial(true)}
              className="brawl-btn inline-flex items-center justify-center gap-2 rounded-xl bg-emerald-400 py-2.5 text-sm font-black text-slate-950 cursor-pointer"
            >
              <BookOpen className="w-4 h-4" />
              <span>操作教學</span>
            </button>
            <button
              type="button"
              onClick={isTutorialRun ? handleStartTutorial : handleStartMatch}
              className="brawl-btn inline-flex items-center justify-center gap-2 rounded-xl bg-sky-500 py-2.5 text-sm font-black text-slate-950 cursor-pointer"
            >
              <RotateCcw className="w-4 h-4" />
              <span>重新開始</span>
            </button>
            <button
              type="button"
              onClick={handleBackLobby}
              className="brawl-btn inline-flex items-center justify-center gap-2 rounded-xl bg-[#20395b] py-2.5 text-sm font-black text-white cursor-pointer"
            >
              <Home className="w-4 h-4" />
              <span>返回大廳</span>
            </button>
          </div>
        </div>
      )}

      {showTutorial && (
        <TutorialModal
          onStartTraining={handleStartTutorial}
          onClose={() => setShowTutorial(false)}
        />
      )}

      {/* Result Modal */}
      {screen === 'RESULT' && result && (
        <ResultModal
          result={result}
          onReplay={handleStartMatch}
          onPickHero={() => {
            handleBackLobby();
            setShowHeroes(true);
          }}
          onBackLobby={handleBackLobby}
        />
      )}
    </div>
  );
}
2. src/brawl/loadout.ts
Ts
import type { HeroDef, HeroRole } from './types';

export type GadgetEffectKind =
  | 'dash'
  | 'heal'
  | 'shield'
  | 'reload'
  | 'knockback'
  | 'speed'
  | 'freeze_pulse'
  | 'volley';

export interface GadgetDef {
  id: string;
  name: string;
  desc: string;
  kind: GadgetEffectKind;
  cooldown: number; // seconds
  charges: number; // per match
}

export type StarPowerEffectKind =
  | 'damage_up'
  | 'speed_up'
  | 'reload_up'
  | 'hp_up'
  | 'lifesteal'
  | 'super_charge'
  | 'bush_regen'
  | 'chill_hit';

export interface StarPowerDef {
  id: string;
  name: string;
  desc: string;
  kind: StarPowerEffectKind;
}

export interface HyperchargeDef {
  name: string;
  desc: string;
  speedBonus: number; // e.g. 0.26 = +26%
  damageBonus: number; // e.g. 0.25 = +25%
  shieldBonus: number; // damage reduction fraction e.g. 0.25
  durationSec: number;
}

export type GearId = 'speed' | 'health' | 'damage' | 'shield' | 'gadget_cd' | 'super_plus';

export interface GearDef {
  id: GearId;
  name: string;
  desc: string;
  color: string;
}

export interface HeroLoadoutSelection {
  gadgetIndex: 0 | 1;
  starPowerIndex: 0 | 1;
  gearIds: [GearId, GearId];
}

export const GEARS: GearDef[] = [
  { id: 'damage', name: '傷害裝備', desc: '生命低於 55% 時傷害提升 18%', color: '#f43f5e' },
  { id: 'speed', name: '疾速裝備', desc: '草叢內移動速度額外提升 22%', color: '#38bdf8' },
  { id: 'health', name: '回復裝備', desc: '脫戰回血速度提升 40%', color: '#4ade80' },
  { id: 'shield', name: '護盾裝備', desc: '最大生命額外增加 550 點', color: '#a78bfa' },
  { id: 'gadget_cd', name: '配件冷卻', desc: '武裝配件冷卻縮短 30%', color: '#facc15' },
  { id: 'super_plus', name: '充能強化', desc: '超級技能與極限威能充能 +15%', color: '#c084fc' },
];

export const GEAR_MAP: Record<GearId, GearDef> = Object.fromEntries(
  GEARS.map((g) => [g.id, g])
) as Record<GearId, GearDef>;

const ROLE_GADGETS: Record<HeroRole, [GadgetDef, GadgetDef]> = {
  sharpshooter: [
    { id: 'ss_dash', name: '戰術翻滾', desc: '朝瞄準方向瞬間衝刺並填裝 1 發彈藥', kind: 'dash', cooldown: 6.5, charges: 3 },
    { id: 'ss_reload', name: '極速裝填', desc: '立刻回滿全部彈藥並短暫加速', kind: 'reload', cooldown: 7.5, charges: 3 },
  ],
  tank: [
    { id: 'tk_heal', name: '鋼鐵急救', desc: '立即恢復 1600 點生命值', kind: 'heal', cooldown: 7.0, charges: 3 },
    { id: 'tk_kb', name: '震盪重踏', desc: '震退周圍所有敵人並造成 700 傷害', kind: 'knockback', cooldown: 6.5, charges: 3 },
  ],
  assassin: [
    { id: 'as_dash', name: '暗影閃步', desc: '疾速衝刺切入戰場或脫離危險', kind: 'dash', cooldown: 5.5, charges: 3 },
    { id: 'as_shield', name: '暗夜護甲', desc: '獲得強效減傷護盾持續 2.8 秒', kind: 'shield', cooldown: 7.0, charges: 3 },
  ],
  thrower: [
    { id: 'th_kb', name: '緊急擊飛', desc: '在腳下引爆衝擊波炸開貼身敵人', kind: 'knockback', cooldown: 6.0, charges: 3 },
    { id: 'th_volley', name: '爆裂彈幕', desc: '朝周圍扇形放射 5 發飛彈壓制對手', kind: 'volley', cooldown: 7.0, charges: 3 },
  ],
  support: [
    { id: 'sp_heal', name: '活力音脈', desc: '立即恢復自己與周圍隊友 1500 生命', kind: 'heal', cooldown: 6.5, charges: 3 },
    { id: 'sp_speed', name: '疾風光環', desc: '移動速度大幅提升 3.2 秒', kind: 'speed', cooldown: 6.5, charges: 3 },
  ],
  controller: [
    { id: 'ct_freeze', name: '冰霜脈衝', desc: '凍結周圍近身敵人 1.4 秒並造成傷害', kind: 'freeze_pulse', cooldown: 7.5, charges: 3 },
    { id: 'ct_volley', name: '散射信標', desc: '向四周發射能量彈干擾敵軍陣型', kind: 'volley', cooldown: 7.0, charges: 3 },
  ],
};

const ROLE_STAR_POWERS: Record<HeroRole, [StarPowerDef, StarPowerDef]> = {
  sharpshooter: [
    { id: 'ss_sp_dmg', name: '精準要害', desc: '普通攻擊與絕招傷害提升 15%', kind: 'damage_up' },
    { id: 'ss_sp_rel', name: '快手彈夾', desc: '裝彈速度永久提升 22%', kind: 'reload_up' },
  ],
  tank: [
    { id: 'tk_sp_hp', name: '重裝鍛體', desc: '最大生命值永久提升 14%', kind: 'hp_up' },
    { id: 'tk_sp_spd', name: '蠻力奔馳', desc: '移動速度提升 13%', kind: 'speed_up' },
  ],
  assassin: [
    { id: 'as_sp_life', name: '嗜血利刃', desc: '每次命中敵人吸收 20% 傷害為生命', kind: 'lifesteal' },
    { id: 'as_sp_sup', name: '暗影充能', desc: '超級技能充能效率提升 25%', kind: 'super_charge' },
  ],
  thrower: [
    { id: 'th_sp_dmg', name: '高能火藥', desc: '投擲與爆炸傷害提升 16%', kind: 'damage_up' },
    { id: 'th_sp_chill', name: '震盪粉塵', desc: '命中敵人時造成短暫減速凍傷效果', kind: 'chill_hit' },
  ],
  support: [
    { id: 'sp_sp_bush', name: '自然庇護', desc: '躲在草叢中脫戰回血速度大幅加快', kind: 'bush_regen' },
    { id: 'sp_sp_life', name: '共振回復', desc: '命中敵人時同步回復 18% 造成傷害', kind: 'lifesteal' },
  ],
  controller: [
    { id: 'ct_sp_chill', name: '極寒壓制', desc: '攻擊命中敵人附帶輕微凍結緩速', kind: 'chill_hit' },
    { id: 'ct_sp_sup', name: '戰場統御', desc: '超級技能與極限威能充能提升 25%', kind: 'super_charge' },
  ],
};

const ROLE_HYPERCHARGE_NAMES: Record<HeroRole, { name: string; desc: string }> = {
  sharpshooter: {
    name: '超限貫穿彈幕',
    desc: '移速 +26% · 傷害 +28% · 護盾 +22%，強化絕招散射威力',
  },
  tank: {
    name: '不屈鋼鐵泰坦',
    desc: '移速 +24% · 傷害 +22% · 護盾 +30%，瞬間填滿護盾並震退',
  },
  assassin: {
    name: '紫焰暗影獵殺',
    desc: '移速 +32% · 傷害 +26% · 護盾 +20%，暴衝連擊毀滅後排',
  },
  thrower: {
    name: '裂變終極轟炸',
    desc: '移速 +24% · 傷害 +28% · 護盾 +20%，大幅擴張爆破威力',
  },
  support: {
    name: '星耀奇蹟領域',
    desc: '移速 +26% · 傷害 +20% · 護盾 +25%，立刻治療 1200 生命',
  },
  controller: {
    name: '暴走禁區脈衝',
    desc: '移速 +25% · 傷害 +25% · 護盾 +24%，絕招範圍全面強化',
  },
};

export function getHeroGadgets(hero: HeroDef): [GadgetDef, GadgetDef] {
  return ROLE_GADGETS[hero.role];
}

export function getHeroStarPowers(hero: HeroDef): [StarPowerDef, StarPowerDef] {
  return ROLE_STAR_POWERS[hero.role];
}

export function getHeroHypercharge(hero: HeroDef): HyperchargeDef {
  const hc = ROLE_HYPERCHARGE_NAMES[hero.role];
  const shieldMap: Record<HeroRole, number> = {
    sharpshooter: 0.22,
    tank: 0.3,
    assassin: 0.2,
    thrower: 0.2,
    support: 0.25,
    controller: 0.24,
  };
  const spdMap: Record<HeroRole, number> = {
    sharpshooter: 0.26,
    tank: 0.24,
    assassin: 0.32,
    thrower: 0.24,
    support: 0.26,
    controller: 0.25,
  };
  const dmgMap: Record<HeroRole, number> = {
    sharpshooter: 0.28,
    tank: 0.22,
    assassin: 0.26,
    thrower: 0.28,
    support: 0.2,
    controller: 0.25,
  };
  return {
    name: `${hero.name}·${hc.name}`,
    desc: hc.desc,
    speedBonus: spdMap[hero.role],
    damageBonus: dmgMap[hero.role],
    shieldBonus: shieldMap[hero.role],
    durationSec: 6.0,
  };
}

export const DEFAULT_LOADOUT: HeroLoadoutSelection = {
  gadgetIndex: 0,
  starPowerIndex: 0,
  gearIds: ['damage', 'shield'],
};
