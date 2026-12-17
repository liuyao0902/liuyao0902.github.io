
<!DOCTYPE html>
<html lang="zh-Hant">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">

<title>神秘猜心術｜誰才是真正的預言家？</title>

<link rel="preconnect" href="https://fonts.googleapis.com">
<link rel="preconnect" href="https://fonts.gstatic.com" crossorigin>
<link href="https://fonts.googleapis.com/css2?family=Noto+Serif+TC:wght@400;500;600;700;900&display=swap" rel="stylesheet">

<style>

/* =========================
   全域設定
========================= */

* {
    margin: 0;
    padding: 0;
    box-sizing: border-box;
}

body {
    font-family: 'Noto Serif TC', serif;
    background: #151027;
    color: #f8e9c5;
    min-height: 100vh;
    overflow-x: hidden;
}

:root {
    --gold: #e4c17e;
    --light-gold: #ffe9b6;
    --purple: #4b326d;
    --dark-purple: #211832;
    --text-light: #d4c5df;
}

/* 星空背景 */

body::before {
    content: "";
    position: fixed;
    inset: 0;
    z-index: -1;
    pointer-events: none;

    background:
        radial-gradient(2px 2px at 10% 20%, #fff2c2 50%, transparent),
        radial-gradient(2px 2px at 80% 30%, #fff2c2 50%, transparent),
        radial-gradient(1px 1px at 40% 70%, #fff2c2 50%, transparent),
        radial-gradient(2px 2px at 90% 85%, #fff2c2 50%, transparent);

    background-size: 250px 250px;
}

/* =========================
   畫面切換
========================= */

#start-game {
    display: none;
}

/* 預設顯示規則頁 */

.intro-page {
    min-height: 100vh;
    display: flex;
    align-items: center;
    justify-content: center;
    padding: 40px 20px;

    background:
        radial-gradient(
            ellipse at center,
            #49336c 0%,
            #211735 60%,
            #100d20 100%
        );
}

/* 遊戲頁預設隱藏 */

.game-page {
    display: none;
    min-height: 100vh;
}

/* 確認後切換 */

#start-game:checked ~ .intro-page {
    display: none;
}

#start-game:checked ~ .game-page {
    display: block;
}

/* =========================
   第一頁：遊戲說明
========================= */

.intro-content {
    width: 100%;
    max-width: 760px;

    padding: 45px 50px;

    text-align: center;

    background: linear-gradient(
        145deg,
        #302344,
        #1c172d
    );

    border: 2px solid #b7955c;
    border-radius: 25px;

    box-shadow:
        0 0 35px #a17bd044,
        0 20px 60px #0008;
}

.intro-icon {
    font-size: 75px;
    margin-bottom: 15px;
    filter: drop-shadow(0 0 15px #bba2ff);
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

    text-shadow: 0 0 20px #e9c77a77;
}

.intro-description {
    color: var(--text-light);
    line-height: 2.2;
    font-size: 14px;
    margin-bottom: 30px;
}

/* 規則卡片 */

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

    transition: .3s;
}

.intro-rule:hover {
    background: #ffffff12;
    border-color: var(--gold);
    transform: translateY(-2px);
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

/* 開始按鈕 */

.start-button {
    display: inline-block;

    padding: 15px 45px;

    border-radius: 35px;
    border: 1px solid #f5dfaa;

    background: linear-gradient(
        135deg,
        #d7b36e,
        #9b713e,
        #6e4c2b
    );

    color: #fff5dc;
    font-size: 17px;
    letter-spacing: 2px;

    cursor: pointer;
    transition: .3s;

    box-shadow: 0 5px 20px #0005;
}

.start-button:hover {
    transform: translateY(-4px);
    box-shadow: 0 0 25px #e8c78388;
}

.intro-footer {
    color: #a99ab9;
    font-size: 12px;
    letter-spacing: 2px;
    margin-top: 28px;
}

/* =========================
   第二頁：遊戲主畫面
========================= */

.game-container {
    width: min(1100px, 92%);
    margin: auto;
    padding: 35px 0 50px;
}

/* 標題 */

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

/* 狀態列 */

.game-status {
    display: flex;
    justify-content: center;
    flex-wrap: wrap;
    gap: 15px;
    margin-bottom: 30px;
}

.status-item {
    padding: 11px 22px;

    border: 1px solid #94754d;
    background: #ffffff0a;
    border-radius: 30px;

    color: var(--gold);
    font-size: 14px;
}

/* =========================
   舞台區域
========================= */

.stage {
    display: grid;
    grid-template-columns: 1fr 1.1fr;
    gap: 30px;

    align-items: center;

    padding: 35px;

    background: linear-gradient(
        135deg,
        #ffffff0c,
        #ffffff03
    );

    border: 1px solid #b7955c66;
    border-radius: 24px;

    box-shadow: 0 15px 60px #0006;
}

/* 媒婆 */

.fortune-teller {
    text-align: center;
}

.character-frame {
    width: 100%;
    max-width: 310px;
    height: 350px;

    margin: auto;

    border: 2px solid #b99a62;
    border-radius: 160px 160px 35px 35px;

    background: linear-gradient(
        180deg,
        #58416f,
        #201b39
    );

    display: flex;
    align-items: center;
    justify-content: center;

    overflow: hidden;

    box-shadow: 0 0 30px #b68bd755;
}

.character-icon {
    font-size: 135px;
    filter: drop-shadow(0 5px 15px #000);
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

/* 水晶球 */

.crystal-area {
    display: flex;
    flex-direction: column;
    align-items: center;
    justify-content: center;
}

.crystal-title {
    font-size: 20px;
    letter-spacing: 4px;
    color: var(--light-gold);
    margin-bottom: 25px;
}

.crystal-ball {
    width: 210px;
    height: 210px;

    border-radius: 50%;

    background: radial-gradient(
        circle at 35% 30%,
        #ffffff 0%,
        #c9b8ff 5%,
        #8062d6 20%,
        #40318b 55%,
        #17143c 85%
    );

    border: 5px solid #d4b36d;

    box-shadow:
        0 0 20px #9e7bff,
        0 0 60px #7655dd99,
        inset -15px -15px 35px #080725;

    display: flex;
    justify-content: center;
    align-items: center;
}

.crystal-ball::after {
    content: "✧";
    font-size: 75px;
    color: #f5e5ff;
    text-shadow: 0 0 20px white;
}

.crystal-base {
    width: 145px;
    height: 32px;

    background: linear-gradient(
        90deg,
        #745126,
        #f1d28a,
        #79522a
    );

    border-radius: 50%;
    margin-top: -5px;
    box-shadow: 0 8px 20px #0008;
}

/* =========================
   媒婆提問
========================= */

.question-box {
    margin-top: 35px;
    padding: 30px;

    border-radius: 18px;
    border: 1px solid #b99a62;

    background: #171329cc;
    text-align: center;
}

.question-label {
    color: var(--gold);
    font-size: 13px;
    letter-spacing: 3px;
    margin-bottom: 15px;
}

.question-box h2 {
    font-size: 21px;
    line-height: 1.8;
    color: #fff0ce;
}

/* 回答按鈕 */

.answer-buttons {
    display: flex;
    justify-content: center;
    gap: 20px;
    margin-top: 25px;
}

.answer-btn {
    min-width: 125px;
    padding: 13px 25px;

    border-radius: 30px;
    border: 1px solid #e3c17b;

    background: linear-gradient(
        135deg,
        #72539e,
        #382653
    );

    color: #fff1d2;
    font-family: inherit;
    font-size: 16px;

    cursor: pointer;
    transition: .3s;
}

.answer-btn:hover {
    background: linear-gradient(
        135deg,
        #b08c55,
        #76522d
    );

    transform: translateY(-3px);
}

/* =========================
   玩家提問區
========================= */

.player-question {
    margin-top: 30px;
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

.question-input {
    width: 100%;
    padding: 14px 18px;

    border: 1px solid #92794e;
    background: #171329;

    border-radius: 10px;
    color: white;

    font-family: inherit;
    font-size: 14px;
    outline: none;
}

.question-input::placeholder {
    color: #9388a7;
}

.question-input:focus {
    border-color: var(--gold);
}

.ask-btn {
    display: block;
    margin: 18px auto 0;

    padding: 12px 35px;

    background: linear-gradient(
        135deg,
        #b48b4e,
        #76552d
    );

    border: none;
    border-radius: 25px;

    color: #fff4d8;
    font-family: inherit;
    font-size: 15px;

    cursor: pointer;
}

/* =========================
   遊戲規則
========================= */

.rules {
    margin-top: 35px;
    padding: 28px;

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

/* 頁尾 */

footer {
    text-align: center;
    margin-top: 35px;

    font-size: 12px;
    color: #8f819f;
    letter-spacing: 2px;
}

/* =========================
   RWD 手機版
========================= */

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

    .intro-rule-icon {
        font-size: 30px;
        min-width: 35px;
    }

    .intro-rule h3 {
        font-size: 14px;
    }

    .intro-rule p {
        font-size: 12px;
    }

    .stage {
        grid-template-columns: 1fr;
        padding: 22px;
    }

    .character-frame {
        height: 270px;
        max-width: 250px;
    }

    .character-icon {
        font-size: 110px;
    }

    .crystal-ball {
        width: 170px;
        height: 170px;
    }

    .rule-list {
        grid-template-columns: 1fr;
    }

    .answer-buttons {
        gap: 10px;
    }

    .answer-btn {
        min-width: 105px;
    }

    .question-box {
        padding: 22px 15px;
    }

    .question-box h2 {
        font-size: 17px;
    }
}

</style>
</head>

<body>

<!-- =========================
     畫面切換開關
========================= -->

<input type="checkbox" id="start-game">


<!-- =========================
     第一頁：遊戲規則
========================= -->

<section class="intro-page">

    <div class="intro-content">

        <div class="intro-icon">🔮</div>

        <p class="intro-subtitle">
            THE MYSTIC GUESSING GAME
        </p>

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

                    <p>
                        玩家先在心中想好一位歷史或知名人物，
                        媒婆會透過是非題，一步步猜出答案。
                    </p>
                </div>

            </div>


            <div class="intro-rule">

                <div class="intro-rule-icon">🧠</div>

                <div>
                    <h3>第二回合｜玩家猜人物</h3>

                    <p>
                        換媒婆在心中想好一位人物，
                        玩家透過提問，猜出媒婆心中的答案。
                    </p>
                </div>

            </div>


            <div class="intro-rule">

                <div class="intro-rule-icon">🏆</div>

                <div>
                    <h3>勝負判定｜誰才是真正的預言家？</h3>

                    <p>
                        比較雙方成功猜出人物所使用的問題次數，
                        提問次數較少的一方獲勝！
                    </p>
                </div>

            </div>

        </div>


        <label for="start-game" class="start-button">
            我知道了，開始遊戲 ✦
        </label>


        <p class="intro-footer">
            ✧ 命運即將轉動，準備好接受挑戰了嗎？ ✧
        </p>

    </div>

</section>



<!-- =========================
     第二頁：正式遊戲
========================= -->

<section class="game-page">

    <div class="game-container">


        <!-- 標題 -->

        <header>

            <div class="header-subtitle">
                ✦ THE MYSTIC GUESSING GAME ✦
            </div>

            <h1>神秘猜心術</h1>

            <p>
                你能猜透命運水晶球中的秘密嗎？
            </p>

        </header>



        <!-- 遊戲資訊 -->

        <div class="game-status">

            <div class="status-item">
                ✦ 第一回合：媒婆猜人物
            </div>

            <div class="status-item">
                提問次數：0 次
            </div>

            <div class="status-item">
                目前比分：0 : 0
            </div>

        </div>



        <!-- 主舞台 -->

        <section class="stage">


            <!-- 媒婆 -->

            <div class="fortune-teller">

                <div class="character-frame">

                    <div class="character-icon">
                        🧙🏻‍♀️
                    </div>

                </div>

                <div class="character-name">
                    神秘媒婆
                </div>

                <div class="character-desc">
                    傳說中能看透世間萬物的占卜師
                </div>

            </div>



            <!-- 水晶球 -->

            <div class="crystal-area">

                <div class="crystal-title">
                    ✧ 命運水晶球 ✧
                </div>

                <div class="crystal-ball"></div>

                <div class="crystal-base"></div>

            </div>

        </section>



        <!-- 媒婆提問 -->

        <section class="question-box">

            <div class="question-label">
                ✦ MEDIUM'S QUESTION ✦
            </div>

            <h2>
                讓我看看你的心中所想……<br>
                你想的人物是歷史人物嗎？
            </h2>

            <div class="answer-buttons">

                <button class="answer-btn">
                    是的
                </button>

                <button class="answer-btn">
                    不是
                </button>

            </div>

        </section>



        <!-- 玩家提問 -->

        <section class="player-question">

            <h3 class="section-title">
                ✧ 換你來考考媒婆 ✧
            </h3>

            <input
                class="question-input"
                type="text"
                placeholder="請輸入一個只能用是或不是回答的問題..."
            >

            <button class="ask-btn">
                送出問題 ✦
            </button>

        </section>



        <!-- 遊戲規則 -->

        <section class="rules">

            <h3>
                ✦ 遊戲規則 ✦
            </h3>

            <div class="rule-list">


                <div class="rule-card">

                    <div class="icon">🔮</div>

                    <h4>第一回合</h4>

                    <p>
                        玩家心中想好一位歷史或知名人物，
                        由媒婆透過是非題猜出答案。
                    </p>

                </div>



                <div class="rule-card">

                    <div class="icon">🧠</div>

                    <h4>第二回合</h4>

                    <p>
                        換媒婆想好一位人物，
                        玩家透過提問猜出媒婆心中的答案。
                    </p>

                </div>



                <div class="rule-card">

                    <div class="icon">🏆</div>

                    <h4>勝負判定</h4>

                    <p>
                        比較雙方猜出人物所使用的問題次數，
                        問題較少的一方獲勝！
                    </p>

                </div>


            </div>

        </section>



        <!-- 頁尾 -->

        <footer>
            ✦ 命運已經開始轉動，準備好接受挑戰了嗎？ ✦
        </footer>


    </div>

</section>

</body>
</html>
