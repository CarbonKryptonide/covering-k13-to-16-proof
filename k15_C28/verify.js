const pc = new Uint8Array(4096);
for (let i=1; i<4096; i++) pc[i] = pc[i>>1]+(i&1);
const masks = Array.from({length:4096}, (_,i)=>i);
const degree6 = masks.filter(i=>pc[i]===6);
const degree7 = masks.filter(i=>pc[i]===7);
const columns = Array.from({length:12}, (_,i)=>i);
const sum = xs => xs.reduce((a,b)=>a+b,0);
const bit = (a,i) => (a>>i)&1;
const key = xs => xs.reduce((a,b)=>5*a+b,0);
const survivors = {6:0,7:0,8:0};
const matches = {6:0,7:0,8:0};
function completes(twins, H) {
  const c = twins.length, nLow = 16-2*c;
  const cap = columns.map(i=>15-2*sum(twins.map(r=>bit(r,i))));
  if (cap.some(x=>x<0||x>12+nLow)) return;
  const compatibleWithTwins = a =>
    twins.every((r,i)=>pc[a&r]===3 && twins.slice(0,i).every(s=>a&r&s));
  const L = nLow>0 ? degree6.filter(compatibleWithTwins) : [];
  if (L.length<nLow) return;
  const union=[...H,...L].reduce((a,b)=>a|b,0);
  if (cap.some((x,i)=>x>0&&!bit(union,i))) return;
  survivors[c]++;
  const lowLoads=new Map();
  function chooseLow(start,rows,loads) {
    if (rows.length===nLow) {
      const code=key(loads);
      if (!lowLoads.has(code)) lowLoads.set(code,[]);
      lowLoads.get(code).push(rows);
      return;
    }
    for (let j=start; j<L.length; j++) {
      const next=loads.map((x,i)=>x+bit(L[j],i));
      if (next.every((x,i)=>x<=cap[i])) chooseLow(j+1,[...rows,L[j]],next);
    }
  }
  chooseLow(0,[],columns.map(()=>0));
  function chooseHigh(start,remaining,rows,loads) {
    if (!remaining) {
      const residual=cap.map((x,i)=>x-loads[i]);
      if (residual.some(x=>x>nLow||x<0)) return;
      for (const lows of lowLoads.get(key(residual))??[]) {
        matches[c]++;
        const all=[...twins,...twins,...rows,...lows];
        let covered=true;
        for (let i=0;i<28&&covered;i++) for(let j=i+1;j<28&&covered;j++){
          if (pc[all[i]&all[j]]<3) {covered=false;break;}
          for(let k=j+1;k<28;k++) if(!(all[i]&all[j]&all[k])){covered=false;break;}
        }
        if (covered) throw Error("12-block cover");
      }
      return;
    }
    if (5*(H.length-start)<remaining) return;
    for (let j=start;j<H.length;j++) for(let n=1;n<=Math.min(5,remaining);n++){
      const next=loads.map((x,i)=>x+n*bit(H[j],i));
      if (next.some((x,i)=>x>cap[i])) break;
      chooseHigh(j+1,remaining-n,[...rows,...Array(n).fill(H[j])],next);
    }
  }
  chooseHigh(0,12,[],columns.map(()=>0));
}
function visit(twins,sig,H) {
  if (twins.length>=6) completes(twins,H);
  if (twins.length===8) return;
  for (const a of degree6) {
    if (!twins.every(r=>pc[a&r]===3)) continue;
    if (sig.some((s,i)=>i>0&&s===sig[i-1]&&bit(a,i)<bit(a,i-1))) continue;
    if (!twins.every((r,i)=>twins.slice(0,i).every(s=>a&r&s))) continue;
    const nextH=H.filter(h=>pc[a&h]===3&&twins.every(r=>a&h&r));
    if (nextH.length<3) continue;
    visit([...twins,a],sig.map((x,i)=>2*x+bit(a,i)),nextH);
  }
}
visit([],columns.map(()=>0),degree7);
if (survivors[6]!==504 || survivors[7]!==0 || survivors[8]!==0 ||
    matches[6]!==25200 || matches[7]!==0 || matches[8]!==0) throw Error("Unexpected totals");
console.log({survivors,matches});
