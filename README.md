
<!DOCTYPE html>
<html lang="zh-Hant">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>神秘猜心術</title>

<link href="https://fonts.googleapis.com/css2?family=Noto+Serif+TC:wght@400;500;600;700;900&display=swap" rel="stylesheet">

<style>
* {
    margin: 0;
    padding: 0;
    box-sizing: border-box;
}

:root {
    --gold: #e4c17e;
    --light-gold: #ffe9b6;
    --purple: #60428b;
    --dark-purple: #211832;
    --text-light: #d4c5df;
}

body {
    font-family: 'Noto Serif TC', serif;
    background: radial-gradient(ellipse at center, #35265d, #17132f 65%, #0c0b1d);
    color: #f8e9c5;
    min-height: 100vh;
    overflow-x: hidden;
}

body::before {
    content: "";
    position: fixed;
    inset: 0;
    pointer-events: none;
    z-index: -1;
    background-image:
        radial-gradient(2px 2px at 10% 20%, #fff2c2 50%, transparent),
        radial-gradient(2px 2px at 80% 30%, #fff2c2 50%, transparent),
        radial-gradient(1px 1px at 40% 70%, #fff2c2 50%, transparent),
        radial-gradient(2px 2px at 90% 85%, #fff2c2 50%, transparent);
    background-size: 250px 250px;
}

button, input, select {
    font-family: inherit;
}

/* =========================
   第一頁：規則說明
========================= */

.intro-page {
    min-height: 100vh;
    display: flex;
    justify-content: center;
    align-items: center;
    padding: 35px 20px;
    background: radial-gradient(ellipse at center, #49336c, #17132f 75%);
}

.intro-content {
    width: 100%;
    max-width: 760px;
    padding: 45px 50px;
    text-align: center;
    background: linear-gradient(145deg, #302344, #1c172d);
    border: 2px solid #b7955c;
    border-radius: 25px;
    box-shadow: 0 0 35px #a17bd044, 0 20px 60px #0008;
}

.intro-icon {
    font-size: 75px;
    margin-bottom: 15px;
}

.intro-subtitle {
    color: var(--gold);
    font-size: 12px;
    letter-spacing: 6px;
}

.intro-content h1 {
    color: var(--light-gold);
    font-size: 43px;
    letter-spacing: 8px;
    margin: 15px 0;
}

.intro-description {
    color: var(--text-light);
    line-height: 2.2;
    font-size: 14px;
    margin-bottom: 30px;
}

.intro-rules {
    display: flex;
    flex-direction: column;
    gap: 15px;
    margin-bottom: 35px;
    text-align: left;
}

.intro-rule {
    display: flex;
    align-items: center;
    gap: 20px;
    padding: 20px;
    background: #ffffff09;
    border: 1px solid #a68b5d77;
    border-radius: 15px;
}

.intro-rule-icon {
    font-size: 38px;
    min-width: 50px;
    text-align: center;
}

.intro-rule h3 {
    color: var(--gold);
    font-size: 17px;
    margin-bottom: 7px;
}

.intro-rule p {
    color: var(--text-light);
    font-size: 13px;
    line-height: 1.9;
}

.start-button {
    display: inline-block;
    padding: 15px 45px;
    border-radius: 35px;
    border: 1px solid #f5dfaa;
    background: linear-gradient(135deg, #d7b36e, #9b713e, #6e4c2b);
    color: #fff5dc;
    font-size: 17px;
    letter-spacing: 2px;
    cursor: pointer;
    transition: .3s;
}

.start-button:hover {
    transform: translateY(-4px);
    box-shadow: 0 0 25px #e8c78388;
}

.intro-footer {
    color: #a99ab9;
    font-size: 12px;
    margin-top: 28px;
}

/* =========================
   第二頁：遊戲主畫面
========================= */

.game-page {
    display: none;
    min-height: 100vh;
}

.game-container {
    width: min(1100px, 92%);
    margin: auto;
    padding: 35px 0 50px;
}

header {
    text-align: center;
    margin-bottom: 30px;
}

.header-subtitle {
    color: var(--gold);
    font-size: 12px;
    letter-spacing: 6px;
    margin-bottom: 10px;
}

header h1 {
    font-size: clamp(32px, 5vw, 45px);
    color: var(--light-gold);
    letter-spacing: 8px;
    text-shadow: 0 0 20px #d6a84c77;
}

header p {
    color: var(--text-light);
    font-size: 14px;
    margin-top: 12px;
    letter-spacing: 2px;
}

/* 遊戲資訊 */

.game-status {
    display: flex;
    justify-content: center;
    flex-wrap: wrap;
    gap: 15px;
    margin-bottom: 25px;
}

.status-item {
    padding: 11px 22px;
    border: 1px solid #94754d;
    background: #ffffff0a;
    border-radius: 30px;
    color: var(--gold);
    font-size: 14px;
}

/* 遊戲舞台 */

.stage {
    display: grid;
    grid-template-columns: 1fr 1fr;
    gap: 25px;
    align-items: center;
    padding: 30px;
    background: linear-gradient(135deg, #ffffff0c, #ffffff03);
    border: 1px solid #b7955c66;
    border-radius: 24px;
    box-shadow: 0 15px 60px #0006;
}

/* 媒婆角色 */

.fortune-teller {
    text-align: center;
}

.character-frame {
    width: 100%;
    max-width: 340px;
    height: 370px;
    margin: auto;
    position: relative;
    overflow: hidden;
    border: 2px solid #b99a62;
    border-radius: 170px 170px 35px 35px;
    background:
        radial-gradient(circle at 50% 35%, #8460a5, #38264f 65%, #20152f);
    box-shadow: 0 0 35px #b68bd755;
    display: flex;
    justify-content: center;
    align-items: center;
}

.character-icon {
    font-size: 175px;
    position: absolute;
    top: 25px;
    filter: drop-shadow(0 5px 15px #000);
    z-index: 1;
}

/* 水晶球置於媒婆懷中 */

.held-crystal {
    position: absolute;
    width: 120px;
    height: 120px;
    left: 50%;
    bottom: 28px;
    transform: translateX(-50%);
    z-index: 3;
    border-radius: 50%;
    border: 4px solid #d4b36d;
    background: radial-gradient(
        circle at 35% 25%,
        #ffffff,
        #c9b8ff 10%,
        #8062d6 30%,
        #40318b 70%,
        #17143c
    );
    box-shadow:
        0 0 20px #9e7bff,
        0 0 45px #7655dd99,
        inset -10px -10px 25px #080725;
    display: flex;
    justify-content: center;
    align-items: center;
    font-size: 45px;
}

.character-name {
    color: var(--gold);
    font-size: 22px;
    margin-top: 18px;
    letter-spacing: 4px;
}

.character-desc {
    font-size: 13px;
    color: #bdb0d2;
    margin-top: 8px;
}

/* 對話區 */

.question-box {
    padding: 30px;
    border-radius: 18px;
    border: 1px solid #b99a62;
    background: #171329cc;
    text-align: center;
    min-height: 270px;
    display: flex;
    flex-direction: column;
    justify-content: center;
}

.question-label {
    color: var(--gold);
    font-size: 13px;
    letter-spacing: 3px;
    margin-bottom: 20px;
}

.question-box h2 {
    font-size: 21px;
    line-height: 1.9;
    color: #fff0ce;
}

.question-hint {
    color: #ad9bbb;
    font-size: 13px;
    margin-top: 12px;
}

/* 按鈕 */

.answer-buttons {
    display: flex;
    justify-content: center;
    gap: 15px;
    margin-top: 25px;
    flex-wrap: wrap;
}

.answer-btn {
    min-width: 115px;
    padding: 13px 25px;
    border-radius: 30px;
    border: 1px solid #e3c17b;
    background: linear-gradient(135deg, #72539e, #382653);
    color: #fff1d2;
    font-size: 16px;
    cursor: pointer;
    transition: .3s;
}

.answer-btn:hover {
    background: linear-gradient(135deg, #b08c55, #76522d);
    transform: translateY(-3px);
}

/* 玩家提問 */

.player-question {
    margin-top: 25px;
    padding: 25px;
    background: #ffffff08;
    border: 1px solid #92794e88;
    border-radius: 18px;
}

.section-title {
    color: var(--gold);
    font-size: 19px;
    text-align: center;
    letter-spacing: 3px;
    margin-bottom: 20px;
}

.question-input, .question-select {
    width: 100%;
    padding: 14px 18px;
    border: 1px solid #92794e;
    background: #171329;
    border-radius: 10px;
    color: white;
    font-size: 14px;
    outline: none;
}

.question-select option {
    background: #211832;
    color: white;
}

.question-input:focus, .question-select:focus {
    border-color: var(--gold);
}

.ask-btn {
    display: block;
    margin: 18px auto 0;
    padding: 12px 35px;
    background: linear-gradient(135deg, #b48b4e, #76552d);
    border: 1px solid #e3c17b;
    border-radius: 25px;
    color: #fff4d8;
    font-size: 15px;
    cursor: pointer;
}

.ask-btn:hover {
    filter: brightness(1.2);
}

.hidden {
    display: none !important;
}

/* 結果區 */

.result-box {
    margin-top: 25px;
    padding: 25px;
    background: #2b2041;
    border: 1px solid var(--gold);
    border-radius: 18px;
    text-align: center;
}

.result-box h2 {
    color: var(--light-gold);
    margin-bottom: 15px;
}

.result-box p {
    line-height: 2;
    color: var(--text-light);
}

.result-box select {
    margin-top: 15px;
}

.result-box button {
    margin: 12px 5px 0;
}

.rules {
    margin-top: 30px;
    padding: 25px;
    border: 1px solid #92794e88;
    border-radius: 18px;
    background: #ffffff08;
}

.rules h3 {
    text-align: center;
    color: var(--gold);
    letter-spacing: 4px;
    margin-bottom: 20px;
}

.rule-list {
    display: grid;
    grid-template-columns: repeat(3, 1fr);
    gap: 18px;
}

.rule-card {
    text-align: center;
    padding: 18px 12px;
    background: #ffffff08;
    border-radius: 12px;
}

.rule-card .icon {
    font-size: 30px;
    margin-bottom: 10px;
}

.rule-card h4 {
    color: #e8c783;
    margin-bottom: 8px;
}

.rule-card p {
    font-size: 13px;
    line-height: 1.8;
    color: #c0b4d0;
}

footer {
    text-align: center;
    margin-top: 30px;
    font-size: 12px;
    color: #8f819f;
    letter-spacing: 2px;
}

/* 手機版 */

@media (max-width: 700px) {
    .intro-content {
        padding: 30px 20px;
    }

    .intro-content h1 {
        font-size: 32px;
        letter-spacing: 5px;
    }

    .intro-rule {
        gap: 12px;
        padding: 15px;
    }

    .intro-rule h3 {
        font-size: 14px;
    }

    .intro-rule p {
        font-size: 12px;
    }

    .stage {
        grid-template-columns: 1fr;
        padding: 20px;
    }

    .character-frame {
        height: 330px;
        max-width: 280px;
    }

    .character-icon {
        font-size: 150px;
    }

    .held-crystal {
        width: 110px;
        height: 110px;
    }

    .rule-list {
        grid-template-columns: 1fr;
    }

    .question-box h2 {
        font-size: 18px;
    }

    .game-status {
        gap: 8px;
    }

    .status-item {
        font-size: 12px;
        padding: 9px 13px;
    }
}
</style>
</head>

<body>

<!-- 第一頁：遊戲規則 -->

<section class="intro-page" id="introPage">

    <div class="intro-content">

        <div class="intro-icon">🔮</div>

        <p class="intro-subtitle">THE MYSTIC GUESSING GAME</p>

        <h1>神秘猜心術</h1>

        <p class="intro-description">
            你能看透別人的心思嗎？<br>
            一場智慧與直覺的神秘對決即將開始。
        </p>

        <div class="intro-rules">

            <div class="intro-rule">
                <div class="intro-rule-icon">🔮</div>
                <div>
                    <h3>第一回合｜媒婆猜人物</h3>
                    <p>玩家先想好一位歷史或知名人物，媒婆透過是非題猜出答案。</p>
                </div>
            </div>

            <div class="intro-rule">
                <div class="intro-rule-icon">🧠</div>
                <div>
                    <h3>第二回合｜玩家猜人物</h3>
                    <p>換媒婆想好一位人物，玩家透過是非題猜出媒婆心中的答案。</p>
                </div>
            </div>

            <div class="intro-rule">
                <div class="intro-rule-icon">🏆</div>
                <div>
                    <h3>勝負判定</h3>
                    <p>比較雙方猜中人物所使用的問題次數，問題較少的一方獲勝！</p>
                </div>
            </div>

        </div>

        <button class="start-button" onclick="startGame()">
            我知道了，開始遊戲 ✦
        </button>

        <p class="intro-footer">
            ✧ 命運即將轉動，準備好接受挑戰了嗎？ ✧
        </p>

    </div>
</section>


<!-- 第二頁：遊戲主畫面 -->

<section class="game-page" id="gamePage">

    <div class="game-container">

        <header>
            <div class="header-subtitle">✦ THE MYSTIC GUESSING GAME ✦</div>
            <h1>神秘猜心術</h1>
            <p>你能猜透我的心思嗎？</p>
        </header>

        <div class="game-status">
            <div class="status-item" id="roundStatus">第一回合：媒婆猜人物</div>
            <div class="status-item" id="questionCount">提問次數：0 次</div>
            <div class="status-item" id="scoreStatus">目前比分：0 : 0</div>
        </div>

        <section class="stage">

            <div class="fortune-teller">

                <div class="character-frame">

                    <div class="character-icon">🧙🏻‍♀️</div>

                    <div class="held-crystal">
                        ✧
                    </div>

                </div>

                <div class="character-name">神秘媒婆</div>

                <div class="character-desc">
                    讓我透過水晶球，看穿你的心思……
                </div>

            </div>

            <div class="question-box">

                <div class="question-label" id="questionLabel">
                    ✦ MEDIUM'S QUESTION ✦
                </div>

                <h2 id="questionText">
                    讓我看看你的心中所想……
                </h2>

                <p class="question-hint" id="questionHint">
                    請在心中想好一位人物，再回答我的問題。
                </p>

                <div class="answer-buttons" id="answerButtons">

                    <button class="answer-btn" onclick="answerRoundOne(true)">
                        是的
                    </button>

                    <button class="answer-btn" onclick="answerRoundOne(false)">
                        不是
                    </button>

                </div>

            </div>

        </section>


        <!-- 玩家第二回合提問區 -->

        <section class="player-question hidden" id="playerQuestion">

            <h3 class="section-title">✧ 換你來考考媒婆 ✧</h3>

            <p style="text-align:center;color:#c7bad7;margin-bottom:15px;font-size:13px;">
                選擇一個問題，看看媒婆心中的人物是誰。
            </p>

            <select class="question-select" id="playerQuestionSelect">
                <option value="">請選擇你的問題……</option>
            </select>

            <button class="ask-btn" onclick="askRoundTwo()">
                送出問題 ✦
            </button>

        </section>


        <!-- 猜測區 -->

        <section class="result-box hidden" id="guessBox">

            <h2 id="guessTitle">🔮 媒婆的預測</h2>

            <p id="guessDescription"></p>

            <select class="question-select" id="guessSelect">
                <option value="">請選擇人物……</option>
            </select>

            <button class="ask-btn" onclick="submitGuess()">
                確認猜測 ✦
            </button>

        </section>


        <!-- 第一回合猜測回覆 -->

        <section class="result-box hidden" id="feedbackBox">

            <h2>媒婆猜對了嗎？</h2>

            <p id="feedbackText">
                請確認媒婆是否猜中你心中的人物。
            </p>

            <button class="answer-btn" onclick="roundOneCorrect(true)">
                猜對了！
            </button>

            <button class="answer-btn" onclick="roundOneCorrect(false)">
                猜錯了
            </button>

        </section>


        <!-- 結果 -->

        <section class="result-box hidden" id="finalBox">

            <h2>🏆 命運對決結果 🏆</h2>

            <p id="finalText"></p>

            <button class="ask-btn" onclick="restartGame()">
                再玩一次 ✦
            </button>

        </section>


        <!-- 規則 -->

        <section class="rules">

            <h3>✦ 遊戲規則 ✦</h3>

            <div class="rule-list">

                <div class="rule-card">
                    <div class="icon">🔮</div>
                    <h4>第一回合</h4>
                    <p>玩家想好人物，由媒婆透過是非題猜出答案。</p>
                </div>

                <div class="rule-card">
                    <div class="icon">🧠</div>
                    <h4>第二回合</h4>
                    <p>媒婆想好人物，玩家透過提問猜出答案。</p>
                </div>

                <div class="rule-card">
                    <div class="icon">🏆</div>
                    <h4>勝負判定</h4>
                    <p>比較雙方成功猜中人物所使用的問題次數。</p>
                </div>

            </div>

        </section>

        <footer>
            ✦ 命運已經開始轉動，準備好接受挑戰了嗎？ ✦
        </footer>

    </div>

</section>


<script>

/* =========================
   人物資料庫
========================= */

const people = [
    {
        name: "孔子",
        historical: true,
        ancient: true,
        chinese: true,
        woman: false,
        scientist: false,
        artist: false,
        ruler: false,
        writer: true,
        asia: true
    },
    {
        name: "秦始皇",
        historical: true,
        ancient: true,
        chinese: true,
        woman: false,
        scientist: false,
        artist: false,
        ruler: true,
        writer: false,
        asia: true
    },
    {
        name: "武則天",
        historical: true,
        ancient: true,
        chinese: true,
        woman: true,
        scientist: false,
        artist: false,
        ruler: true,
        writer: false,
        asia: true
    },
    {
        name: "李白",
        historical: true,
        ancient: true,
        chinese: true,
        woman: false,
        scientist: false,
        artist: true,
        ruler: false,
        writer: true,
        asia: true
    },
    {
        name: "愛因斯坦",
        historical: true,
        ancient: false,
        chinese: false,
        woman: false,
        scientist: true,
        artist: false,
        ruler: false,
        writer: false,
        asia: false
    },
    {
        name: "牛頓",
        historical: true,
        ancient: false,
        chinese: false,
        woman: false,
        scientist: true,
        artist: false,
        ruler: false,
        writer: false,
        asia: false
    },
    {
        name: "居里夫人",
        historical: true,
        ancient: false,
        chinese: false,
        woman: true,
        scientist: true,
        artist: false,
        ruler: false,
        writer: false,
        asia: false
    },
    {
        name: "莎士比亞",
        historical: true,
        ancient: false,
        chinese: false,
        woman: false,
        scientist: false,
        artist: true,
        ruler: false,
        writer: true,
        asia: false
    },
    {
        name: "拿破崙",
        historical: true,
        ancient: false,
        chinese: false,
        woman: false,
        scientist: false,
        artist: false,
        ruler: true,
        writer: false,
        asia: false
    },
    {
        name: "林肯",
        historical: true,
        ancient: false,
        chinese: false,
        woman: false,
        scientist: false,
        artist: false,
        ruler: true,
        writer: false,
        asia: false
    },
    {
        name: "孫中山",
        historical: true,
        ancient: false,
        chinese: true,
        woman: false,
        scientist: false,
        artist: false,
        ruler: true,
        writer: false,
        asia: true
    },
    {
        name: "梵谷",
        historical: true,
        ancient: false,
        chinese: false,
        woman: false,
        scientist: false,
        artist: true,
        ruler: false,
        writer: false,
        asia: false
    }
];


/* =========================
   問題資料庫
========================= */

const questions = [
    { key: "historical", text: "你想的人物是歷史人物嗎？" },
    { key: "ancient", text: "你想的人物是古代人物嗎？" },
    { key: "chinese", text: "你想的人物是中國人嗎？" },
    { key: "woman", text: "你想的人物是女性嗎？" },
    { key: "scientist", text: "你想的人物是科學家嗎？" },
    { key: "artist", text: "你想的人物是藝術家嗎？" },
    { key: "ruler", text: "你想的人物曾經是統治者嗎？" },
    { key: "writer", text: "你想的人物是作家或文學家嗎？" },
    { key: "asia", text: "你想的人物來自亞洲嗎？" }
];


/* =========================
   遊戲變數
========================= */

let round = 1;

let candidates = [...people];

let usedQuestions = [];

let roundOneCount = 0;
let roundTwoCount = 0;

let secretPerson = null;

let currentGuess = null;


/* =========================
   畫面切換
========================= */

function startGame() {

    document.getElementById("introPage").style.display = "none";

    document.getElementById("gamePage").style.display = "block";

    resetRoundOne();

}


/* =========================
   第一回合
   媒婆猜玩家人物
========================= */

function resetRoundOne() {

    round = 1;

    candidates = [...people];

    usedQuestions = [];

    roundOneCount = 0;

    roundTwoCount = 0;

    document.getElementById("roundStatus").textContent =
        "第一回合：媒婆猜人物";

    document.getElementById("questionCount").textContent =
        "提問次數：0 次";

    document.getElementById("playerQuestion").classList.add("hidden");

    document.getElementById("guessBox").classList.add("hidden");

    document.getElementById("feedbackBox").classList.add("hidden");

    document.getElementById("finalBox").classList.add("hidden");

    document.getElementById("answerButtons").classList.remove("hidden");

    document.getElementById("questionLabel").textContent =
        "✦ MEDIUM'S QUESTION ✦";

    document.getElementById("questionHint").textContent =
        "請在心中想好一位人物，再回答我的問題。";

    document.getElementById("questionText").textContent =
        "準備好了嗎？請先在心中想好一位人物。";

    updateScore();

    nextQuestion();
}


/* 選擇最能縮小範圍的問題 */

function nextQuestion() {

    if (candidates.length === 0) {

        document.getElementById("questionText").textContent =
            "哎呀！水晶球的訊息有些混亂，答案不在我的人物資料庫中。";

        document.getElementById("questionHint").textContent =
            "請重新開始，選擇資料庫中的人物。";

        document.getElementById("answerButtons").classList.add("hidden");

        return;
    }

    const available = questions.filter(q =>
        !usedQuestions.includes(q.key)
    );

    if (candidates.length === 1 || available.length === 0) {

        showMediatorGuess();

        return;
    }

    let bestQuestion = null;

    let bestScore = Infinity;

    available.forEach(q => {

        const yesCount = candidates.filter(p => p[q.key]).length;

        const noCount = candidates.length - yesCount;

        if (yesCount === 0 || noCount === 0) return;

        const score = Math.abs(yesCount - noCount);

        if (score < bestScore) {

            bestScore = score;

            bestQuestion = q;

        }

    });

    if (!bestQuestion) {

        showMediatorGuess();

        return;
    }

    window.currentQuestion = bestQuestion;

    document.getElementById("questionText").textContent =
        bestQuestion.text;

    document.getElementById("questionHint").textContent =
        "請誠實回答，讓我一步步找出答案。";

    document.getElementById("answerButtons").classList.remove("hidden");

    document.getElementById("questionLabel").textContent =
        "✦ 媒婆正在占卜 ✦";

}


/* 玩家回答 */

function answerRoundOne(answer) {

    const q = window.currentQuestion;

    if (!q) return;

    roundOneCount++;

    usedQuestions.push(q.key);

    candidates = candidates.filter(p => p[q.key] === answer);

    document.getElementById("questionCount").textContent =
        "提問次數：" + roundOneCount + " 次";

    updateScore();

    document.getElementById("answerButtons").classList.add("hidden");

    if (candidates.length === 0) {

        document.getElementById("questionText").textContent =
            "奇怪，水晶球似乎收到了矛盾的訊息！";

        document.getElementById("questionHint").textContent =
            "可能是回答有誤，請重新開始遊戲。";

        return;

    }

    nextQuestion();

}


/* 媒婆猜測 */

function showMediatorGuess() {

    currentGuess = candidates[0];

    document.getElementById("questionText").textContent =
        "我好像已經看見答案了！";

    document.getElementById("questionHint").textContent =
        "我的預測是……";

    document.getElementById("answerButtons").classList.add("hidden");

    document.getElementById("guessBox").classList.remove("hidden");

    document.getElementById("guessTitle").textContent =
        "🔮 我猜是：" + currentGuess.name;

    document.getElementById("guessDescription").textContent =
        "我已經使用 " + roundOneCount + " 個問題，猜出了這個人物。你覺得我猜對了嗎？";

    document.getElementById("guessSelect").classList.add("hidden");

    document.getElementById("guessBox").querySelector("button").classList.add("hidden");

    document.getElementById("feedbackBox").classList.remove("hidden");

}


/* 第一回合結果 */

function roundOneCorrect(correct) {

    document.getElementById("feedbackBox").classList.add("hidden");

    document.getElementById("guessBox").classList.add("hidden");

    if (correct) {

        document.getElementById("questionText").textContent =
            "太好了！看來我的水晶球真的很靈驗！";

        document.getElementById("questionHint").textContent =
            "第一回合完成，接下來換我出題！";

        setTimeout(startRoundTwo, 1200);

    } else {

        candidates = candidates.filter(p => p.name !== currentGuess.name);

        if (candidates.length === 0) {

            document.getElementById("questionText").textContent =
                "看來這次水晶球失靈了！";

            document.getElementById("questionHint").textContent =
                "請重新開始遊戲。";

            return;

        }

        document.getElementById("questionText").textContent =
            "原來不是這位人物！讓我再看看……";

        document.getElementById("questionHint").textContent =
            "媒婆將繼續猜測其他可能的人物。";

        setTimeout(nextQuestion, 1000);

    }

}


/* =========================
   第二回合
   玩家猜媒婆人物
========================= */

function startRoundTwo() {

    round = 2;

    usedQuestions = [];

    secretPerson = people[Math.floor(Math.random() * people.length)];

    document.getElementById("roundStatus").textContent =
        "第二回合：玩家猜人物";

    document.getElementById("questionCount").textContent =
        "提問次數：0 次";

    document.getElementById("questionLabel").textContent =
        "✦ YOUR TURN ✦";

    document.getElementById("questionText").textContent =
        "現在輪到你了！我已經在心中想好一位人物，你能猜出來嗎？";

    document.getElementById("questionHint").textContent =
        "選擇是非題，透過我的回答找出答案。";

    document.getElementById("answerButtons").classList.add("hidden");

    document.getElementById("playerQuestion").classList.remove("hidden");

    document.getElementById("guessBox").classList.add("hidden");

    document.getElementById("feedbackBox").classList.add("hidden");

    document.getElementById("finalBox").classList.add("hidden");

    document.getElementById("playerQuestionSelect").classList.remove("hidden");

    document.querySelector("#playerQuestion .ask-btn").classList.remove("hidden");

    updateScore();

    updatePlayerQuestions();

}


/* 更新玩家可選問題 */

function updatePlayerQuestions() {

    const select = document.getElementById("playerQuestionSelect");

    select.innerHTML = '<option value="">請選擇你的問題……</option>';

    questions.forEach(q => {

        if (!usedQuestions.includes(q.key)) {

            const option = document.createElement("option");

            option.value = q.key;

            option.textContent = q.text;

            select.appendChild(option);

        }

    });

}


/* 玩家提問 */

function askRoundTwo() {

    const select = document.getElementById("playerQuestionSelect");

    const key = select.value;

    if (!key) {

        alert("請先選擇一個問題！");

        return;

    }

    const q = questions.find(q => q.key === key);

    usedQuestions.push(key);

    roundTwoCount++;

    const answer = secretPerson[key];

    document.getElementById("questionCount").textContent =
        "提問次數：" + roundTwoCount + " 次";

    document.getElementById("questionText").textContent =
        q.text;

    document.getElementById("questionHint").textContent =
        "媒婆的回答是：" + (answer ? "是的！" : "不是！");

    updateScore();

    updatePlayerQuestions();

    if (usedQuestions.length === questions.length) {

        document.getElementById("playerQuestionSelect").classList.add("hidden");

        document.querySelector("#playerQuestion .ask-btn").classList.add("hidden");

        document.getElementById("questionHint").textContent +=
            " 已經沒有新的問題了，請直接猜測人物！";

    }

    showPlayerGuess();

}


/* 顯示猜測選單 */

function showPlayerGuess() {

    const box = document.getElementById("guessBox");

    const select = document.getElementById("guessSelect");

    box.classList.remove("hidden");

    select.classList.remove("hidden");

    document.getElementById("guessTitle").textContent =
        "🧠 換你來猜猜看！";

    document.getElementById("guessDescription").textContent =
        "根據媒婆的回答，選出你認為正確的人物。";

    const guessButton = box.querySelector("button");

    guessButton.classList.remove("hidden");

    select.innerHTML = '<option value="">請選擇人物……</option>';

    people.forEach(p => {

        const option = document.createElement("option");

        option.value = p.name;

        option.textContent = p.name;

        select.appendChild(option);

    });

}


/* 玩家猜測 */

function submitGuess() {

    const guess = document.getElementById("guessSelect").value;

    if (!guess) {

        alert("請先選擇你要猜的人物！");

        return;

    }

    if (guess === secretPerson.name) {

        document.getElementById("questionText").textContent =
            "恭喜你！成功猜中了！";

        document.getElementById("questionHint").textContent =
            "你果然也是一位厲害的預言家！";

        document.getElementById("guessBox").classList.add("hidden");

        document.getElementById("playerQuestion").classList.add("hidden");

        setTimeout(showFinalResult, 1000);

    } else {

        document.getElementById("questionText").textContent =
            "哎呀！猜錯了，再仔細想想吧！";

        document.getElementById("questionHint").textContent =
            "你可以繼續提問，再試一次。";

        document.getElementById("guessBox").classList.add("hidden");

    }

}


/* =========================
   勝負判定
========================= */

function updateScore() {

    document.getElementById("scoreStatus").textContent =
        "目前比分：" + roundOneCount + " : " + roundTwoCount;

}


function showFinalResult() {

    document.getElementById("finalBox").classList.remove("hidden");

    document.getElementById("roundStatus").textContent =
        "遊戲結束";

    let result = "";

    if (roundOneCount < roundTwoCount) {

        result = "🏆 媒婆獲勝！媒婆使用的問題比較少！";

    } else if (roundTwoCount < roundOneCount) {

        result = "🏆 玩家獲勝！你比媒婆更快猜出答案！";

    } else {

        result = "🤝 平手！雙方的提問次數一樣多！";

    }

    document.getElementById("finalText").innerHTML =
        result +
        "<br><br>媒婆使用問題：" + roundOneCount + " 次" +
        "<br>玩家使用問題：" + roundTwoCount + " 次" +
        "<br><br>媒婆心中的人物是：" + secretPerson.name;

    document.getElementById("questionText").textContent =
        "命運的對決已經結束！";

    document.getElementById("questionHint").textContent =
        "感謝參與神秘猜心術！";

}


/* 重新開始 */

function restartGame() {

    document.getElementById("introPage").style.display = "flex";

    document.getElementById("gamePage").style.display = "none";

    resetRoundOne();

}

</script>

</body>
</html>

