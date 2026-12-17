
<!DOCTYPE html>
<html lang="zh-TW">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>你真的了解自己嗎？</title>
<style>
*{box-sizing:border-box}
body{
 margin:0;min-height:100vh;padding:20px;
 display:flex;justify-content:center;align-items:center;
 font-family:Arial,"Noto Sans TC",sans-serif;
 color:#f8f0e5;
 background:radial-gradient(circle at top,#45305c,#171326 65%,#0c0a13);
}
#game{
 width:100%;max-width:720px;
 padding:35px;
 border:1px solid #806746;
 border-radius:22px;
 background:#211b30;
 box-shadow:0 15px 60px #0008;
}
.gold{color:#e7c47c}
.small{color:#b9aec8;font-size:13px}
h1{font-size:42px;line-height:1.3}
h2{font-size:27px;line-height:1.5}
button{
 cursor:pointer;font-size:16px;
 border-radius:12px;padding:15px 20px;
 transition:.2s;
}
button:disabled{opacity:.35;cursor:not-allowed}
.primary{
 border:0;background:#e7c47c;color:#21182a;
 font-weight:bold;
}
.primary:hover:not(:disabled){background:#f5d99d;transform:translateY(-2px)}
.option{
 width:100%;text-align:left;margin:7px 0;
 border:1px solid #51465f;
 background:#302840;color:white;
}
.option:hover{border-color:#d6b36b;background:#40334f}
.option.selected{
 border:2px solid #e7c47c;
 background:#54412f;
 box-shadow:0 0 15px #e7c47c33;
}
.option .letter{
 display:inline-block;width:30px;
 color:#e7c47c;font-weight:bold;
}
.progress{
 height:7px;background:#453b50;
 border-radius:20px;overflow:hidden;margin:12px 0 25px;
}
.progress div{
 height:100%;background:#e7c47c;transition:.3s;
}
.row{display:flex;justify-content:space-between;gap:10px}
.actions{margin-top:25px;display:flex;gap:10px;flex-wrap:wrap}
.actions button{flex:1}
.panel{
 padding:20px;border:1px solid #806746;
 border-radius:15px;background:#302840;margin:20px 0;
}
.score{font-size:55px;color:#e7c47c;font-weight:bold}
.tag{
 display:inline-block;padding:7px 12px;
 border:1px solid #b99455;border-radius:20px;
 color:#e7c47c;margin:4px;font-size:13px;
}
.hidden{display:none}
@media(max-width:500px){
 #game{padding:23px 18px}
 h1{font-size:34px}
 h2{font-size:23px}
}
</style>
</head>
<body>
<main id="game">
 <div class="row small">
  <span class="gold">✦ THE INNER LAB</span>
  <span>自我探索實驗室</span>
 </div>
 <div id="screen"></div>
</main>

<script>
const screen=document.getElementById("screen");

const questions=[
{
 type:"normal",
 title:"如果你在陌生車站撿到一張沒有目的地的車票，你會？",
 options:[
 ["A","拿著車票去問站務人員","observer"],
 ["B","直接搭上最近的一班車","explorer"],
 ["C","研究車票上的細節","strategist"],
 ["D","先把車票收起來","improviser"]
 ]
},
{
 type:"normal",
 title:"朋友交給你一個神祕盒子，只說不能打開。你會？",
 options:[
 ["A","尊重約定，等他解釋","observer"],
 ["B","偷偷尋找盒子的線索","strategist"],
 ["C","忍不住打開看看","explorer"],
 ["D","先放在一旁","improviser"]
 ]
},
{
 type:"normal",
 title:"桌上有指南針、相機、筆記本和骰子，你先拿起哪一個？",
 options:[
 ["A","指南針","strategist"],
 ["B","相機","observer"],
 ["C","骰子","improviser"],
 ["D","筆記本","explorer"]
 ]
},
{
 type:"normal",
 title:"原本計畫好的行程突然取消，你會？",
 options:[
 ["A","馬上安排替代方案","strategist"],
 ["B","順勢休息","improviser"],
 ["C","探索附近的新地方","explorer"],
 ["D","先了解取消原因","observer"]
 ]
},
{
 type:"normal",
 title:"如果能問未來的自己一個問題，你會問？",
 options:[
 ["A","你去過多少沒去過的地方？","explorer"],
 ["B","當初那個決定為什麼這樣做？","strategist"],
 ["C","有沒有忽略重要細節？","observer"],
 ["D","後來發生什麼有趣的事？","improviser"]
 ]
},
{
 type:"memory",
 title:"記憶挑戰一：第一題，你撿到的是什麼？",
 source:0
},
{
 type:"memory",
 title:"記憶挑戰二：第二題，你如何處理神祕盒子？",
 source:1
},
{
 type:"memory",
 title:"記憶挑戰三：第三題，你拿起了哪件物品？",
 source:2
}
];

const profiles={
 explorer:{
 name:"冒險的旅人",
 desc:"你容易被未知吸引，喜歡親自探索新事物。比起等待所有答案，你更願意先踏出一步。",
 tags:["好奇心","行動派","探索未知"]
 },
 observer:{
 name:"細節觀察家",
 desc:"你習慣先觀察周圍，再決定如何行動。別人容易忽略的小線索，可能正是你在意的事情。",
 tags:["敏銳觀察","謹慎思考","重視線索"]
 },
 strategist:{
 name:"冷靜策劃者",
 desc:"你喜歡整理資訊、尋找規律。面對未知時，你通常希望先理解狀況再做決定。",
 tags:["分析能力","重視規劃","尋找規律"]
 },
 improviser:{
 name:"自由的變數",
 desc:"你不喜歡被固定規則限制。遇到變化時，你擅長保持彈性，接受新的可能。",
 tags:["彈性應變","自由思考","接受意外"]
 }
};

let current=0;
let answers=[];
let score=0;
let selected=null;
let locked=false;

function home(){
 screen.innerHTML=`
 <div style="text-align:center;padding:30px 0">
  <div class="gold" style="font-size:65px">✧</div>
  <p class="gold">A THREE-MINUTE EXPERIMENT</p>
  <h1>你真的<br>了解自己嗎？</h1>
  <p class="small">八個選擇，一場意想不到的自我探索。</p>
  <div class="panel">
   你以為自己只是在回答問題。<br>
   但這場測驗，也會悄悄記住你的選擇。
  </div>
  <p class="small">遊戲共八題，包含直覺選擇與記憶挑戰。</p>
  <button class="primary" onclick="start()">開始實驗 →</button>
 </div>`;
}

function start(){
 current=0;
 answers=[];
 score=0;
 showQuestion();
}

function showQuestion(){
 selected=null;
 locked=false;

 const q=questions[current];
 const isMemory=q.type==="memory";

 let options=isMemory
 ? questions[q.source].options
 : q.options;

 screen.innerHTML=`
 <div class="row small">
  <span class="gold">${isMemory?"記憶挑戰":"直覺探索"}</span>
  <span>第 ${current+1} / 8 題</span>
 </div>
 <div class="progress">
  <div style="width:${current/8*100}%"></div>
 </div>
 <h2>${q.title}</h2>
 <p class="small">${isMemory?"試著回想你之前真正選過的答案。":"請依照第一直覺選擇，沒有標準答案。"}</p>
 <div id="options"></div>
 <p id="feedback" class="gold"></p>
 <div class="actions">
  <button class="primary" id="confirm" disabled>
   確認答案 →
  </button>
 </div>
 `;

 const container=document.getElementById("options");

 options.forEach((option,i)=>{
  const btn=document.createElement("button");
  btn.className="option";
  btn.innerHTML=`<span class="letter">${option[0]}</span>${option[1]}`;

  btn.onclick=()=>{
   if(locked)return;

   selected=i;

   container.querySelectorAll(".option").forEach(b=>{
    b.classList.remove("selected");
   });

   btn.classList.add("selected");

   document.getElementById("confirm").disabled=false;
  };

  container.appendChild(btn);
 });

 document.getElementById("confirm").onclick=confirmAnswer;
}

function confirmAnswer(){
 if(selected===null||locked)return;

 locked=true;

 const q=questions[current];
 const options=q.type==="memory"
 ? questions[q.source].options
 : q.options;

 const chosen=options[selected];

 if(q.type==="normal"){
  answers[current]={
   key:chosen[0],
   text:chosen[1],
   trait:chosen[2]
  };
 }else{
  const correct=chosen[0]===answers[q.source].key;

  if(correct){
   score+=30;
   document.getElementById("feedback").textContent="記憶正確！ +30 分";
  }else{
   document.getElementById("feedback").textContent="這次沒有答對，繼續挑戰！";
  }
 }

 if(q.type==="normal"){
  document.getElementById("feedback").textContent="答案已記錄！";
 }

 const button=document.getElementById("confirm");
 button.textContent=current===7?"查看最終結果":"下一題 →";

 button.onclick=()=>{
  current++;
  if(current<questions.length){
   showQuestion();
  }else{
   result();
  }
 };
}

function result(){
 const counts={
  explorer:0,
  observer:0,
  strategist:0,
  improviser:0
 };

 answers.slice(0,5).forEach(a=>{
  if(a)counts[a.trait]++;
 });

 const winner=Object.keys(counts).sort((a,b)=>counts[b]-counts[a])[0];
 const profile=profiles[winner];

 const total=score+10;
 const correct=score/30;

 const first=answers[0];
 const second=answers[1];
 const third=answers[2];

 screen.innerHTML=`
 <div style="text-align:center">
  <p class="gold">✦ EXPERIMENT COMPLETE ✦</p>
  <h1>測驗完成！</h1>
  <p class="small">你的專屬稱號是</p>

  <div class="panel">
   <div class="gold" style="font-size:48px">✧</div>
   <h2 class="gold">${profile.name}</h2>
   <p>${profile.desc}</p>
   ${profile.tags.map(t=>`<span class="tag">${t}</span>`).join("")}
  </div>

  <div class="score">${total} / 100</div>
  <p class="small">記憶與洞察分數</p>

  <div class="panel">
   <h3>記憶挑戰</h3>
   <h2 class="gold">${correct} / 3 題答對</h2>
  </div>

  <h3>你的選擇紀錄</h3>
  <p class="small">
   第一題：${first.text}<br>
   第二題：${second.text}<br>
   第三題：${third.text}
  </p>

  <div class="panel">
   <h3 class="gold">最後一個發現</h3>
   <p>你以為自己只是在回答問題，但你的每一次選擇，都成為了這份結果的一部分。</p>
   <p>你可能比自己想像中更有趣。</p>
  </div>

  <p class="small">
   本遊戲為娛樂性格測驗，不是專業心理診斷。
  </p>

  <div class="actions">
   <button class="primary" onclick="start()">重新挑戰 ↻</button>
   <button class="option" onclick="copyResult()">分享結果</button>
  </div>
  <p id="copied" class="gold"></p>
 </div>`;
}

function copyResult(){
 const text="我在《你真的了解自己嗎？》得到了一個專屬人格稱號！快來挑戰看看。";
 if(navigator.clipboard){
  navigator.clipboard.writeText(text).then(()=>{
   document.getElementById("copied").textContent="結果文字已複製！";
  }).catch(()=>{
   document.getElementById("copied").textContent=text;
  });
 }else{
  document.getElementById("copied").textContent=text;
 }
}

home();
</script>
</body>
</html>
