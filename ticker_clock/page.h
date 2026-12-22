// The web panel. Static: the display state comes from /live every 2 s.
const char PAGE[] PROGMEM = R"HTML(<!doctype html><html lang=en><head><meta charset=utf-8>
<meta name=viewport content="width=device-width,initial-scale=1"><title>Ticker clock</title><style>
:root{--case:#cfd2d4;--light:#dde0e1;--edge:#a9aeb1;--ink:#15181a;--soft:#484e52;--led:#ffc21a;
--din:"DIN Alternate",Bahnschrift,"Roboto Condensed",system-ui,sans-serif}
*{box-sizing:border-box}body{margin:0 auto;max-width:720px;padding:20px 16px 56px;background:var(--case);color:var(--ink);font:16px/1.45 system-ui,sans-serif}
h1{font:600 18px var(--din);margin:0}h2{font:600 20px var(--din);margin:32px 0 8px}p{margin:0}
.top{display:flex;justify-content:space-between;align-items:baseline;gap:16px;margin-bottom:10px;color:var(--soft);font-size:14px}.top h1{color:var(--ink)}
#win{background:#000;border-radius:12px;padding:14px;border:6px solid #1d2022}#win canvas{display:block;width:100%}
#state{margin:10px 0 0;color:var(--soft);min-height:1.45em}.soft{color:var(--soft)}
label{display:grid;grid-template-columns:1fr auto}input{grid-column:1/-1;width:100%;height:32px;margin:0;accent-color:var(--ink)}output{font-weight:600;font-variant-numeric:tabular-nums}
button{font:inherit;color:var(--ink);background:var(--light);border:1px solid var(--edge);border-radius:8px;padding:10px 16px;cursor:pointer;margin-top:16px}button:hover{background:#fff}
button:focus-visible,input:focus-visible{outline:3px solid var(--ink);outline-offset:2px}
</style></head><body>
<div class=top><h1>Ticker clock</h1><span id=meta>Loading</span></div>
<div id=win><canvas id=led width=1280 height=320 role=img aria-label="Preview of the LED display"></canvas></div>
<p id=state aria-live=polite></p>
<h2>Display</h2>
<label>Brightness<output id=bv></output><input type=range id=b min=0 max=15></label>
<p class=soft>0 is the dimmest. Saved in the clock, kept after a power cut.</p>
<button id=pw></button>
<p class=soft id=saved aria-live=polite style="min-height:1.45em;margin-top:12px"></p>
<h2>Wi-Fi</h2>
<p class=soft>Moving the clock? Just plug it in at the new place: when it can't find the old Wi-Fi it opens <b>Ticker-Setup</b>. Join it from your phone and pick the new network. To switch network here, forget this one:</p>
<button id=wr>Change Wi-Fi</button>
<script>
const $=i=>document.getElementById(i),ctx=$('led').getContext('2d'),C=40;let L=null,font=[],busy=false;
const cols=t=>[...t].flatMap(c=>{const f=font[c.charCodeAt(0)]||'';return[...(f.match(/../g)||[]).map(h=>parseInt(h,16)),0]}).slice(0,-1);
function draw(){const c=L&&!L.off?cols(L.text):[],o=-Math.max(0,32-c.length>>1);ctx.clearRect(0,0,1280,320);
for(let i=0;i<256;i++){const x=i%32,y=i>>5,on=(c[x+o]||0)>>y&1;ctx.fillStyle=on?'#ffc21a':'#1f1c12';ctx.beginPath();ctx.arc((x+.5)*C,(y+.5)*C,C*.38,0,7);ctx.fill()}}
async function load(){try{L=await(await fetch('/live',{signal:AbortSignal.timeout(6000)})).json();
$('meta').textContent=L.ssid+' \u00b7 '+L.ip;$('state').textContent=L.off?'The display is off.':'';
if(!busy){$('b').value=L.b;$('bv').value=L.b}$('pw').textContent=L.off?'Turn the display on':'Turn the display off'}
catch(e){$('state').textContent='Can\'t reach the clock. Check that it has power and is on your Wi-Fi.'}draw()}
async function save(o){try{const r=await fetch('/save',{method:'POST',body:new URLSearchParams(o)});if(!r.ok)throw 0;$('saved').textContent='Saved';await load()}
catch(e){$('saved').textContent='Not saved. Can\'t reach the clock.'}setTimeout(()=>$('saved').textContent='',4000)}
$('b').oninput=()=>{busy=true;$('bv').value=$('b').value};$('b').onchange=()=>{busy=false;save({b:$('b').value})};
$('wr').onclick=async()=>{if(!confirm('Forget this Wi-Fi? The clock restarts as "Ticker-Setup" until you set a new one.'))return;
try{await fetch('/wifi-reset',{method:'POST'})}catch(e){}$('state').textContent='Restarting. Join Ticker-Setup from your phone.'};
$('pw').onclick=()=>save({off:L&&L.off?0:1});
(async()=>{try{font=await(await fetch('/font')).json()}catch(e){}for(;;){if(!document.hidden)await load();await new Promise(r=>setTimeout(r,2000))}})();
</script></body></html>)HTML";
