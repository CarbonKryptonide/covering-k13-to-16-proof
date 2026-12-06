# Exact replay for the two-pair case at 26 points

Copy the code block to a JavaScript file and run it with Node.js. It reports five completed searches. The expected counts include the root node.

```js
function bits(x) { let n=0; for (;x;x&=x-1) n++; return n; }
function solve(c, limit){
 const {F,Z,base,A,G,freeCap,oneCosts}=c;
 const types=F.flatMap((fs,z)=>fs.map((f,i)=>({z,f,m:base[z]|f<<4,x:oneCosts.map(r=>r[z][i]), y:A.map(a=>bits(a&(base[z]|f<<4))-3)})));
 const domains=Z.map((_,z)=>types.flatMap((t,i)=>t.z===z?[[i,...t.x]]:[]));
 const pair=types.map(x=>types.map(y=>{const m=x.m&y.m; return bits(m)<3||A.some(a=>!(a&m))?0:m;}));
 const rows=[0,1].map(e=>freeCap.map((_,b)=>14-Number(!!(G[2*e]>>b&1))-Number(!!(G[2*e+1]>>b&1))));
 const zeros=[2,0].map(p=>freeCap.map((_,b)=>(G[p]>>b)&1));
 const cap=freeCap.slice(), need=Z.slice();
 const ex=[3,3],ends=A.map((a,i)=>4-A.reduce((v,b,j)=>v+((i>>1)!==(j>>1)?bits(a&b)-3:0),0));
 const picks=[]; let nodes=0,depth=0;
 function search(dom){
  if(++nodes>limit)return "cutoff";
  depth=Math.max(depth,picks.length);
  if(need.every(n=>n===0))return "full";
  const left=22-picks.length;
  for(let e=0;e<2;e++){
   const availableZero=need.reduce((s,n,z)=>s+((z>>e&1)?0:n),0);
   let loss=0;
   for(let b=0;b<8;b++){
    const lo=zeros[e][b]+Math.max(0,cap[b]-(left-availableZero));
    const hi=zeros[e][b]+Math.min(cap[b],availableZero);
    if(lo>hi)return "empty";
    const s=rows[e][b];
    const best=Math.max(lo,Math.min(s>>1,hi));
    loss+=Math.floor(s*s/4)-best*(s-best);
   }
   if(loss>ex[e])return "empty";
  }
  const low=cap.map(()=>0), high=cap.map(()=>0), emin=[0,0], yMin=[0,0,0,0], yMax=[0,0,0,0];
  let selected=-1, score=Infinity, minTotal=0;
  const trimmed=dom.map((arr,z)=>{
   if(!need[z])return [];
   let common=255, union=0, dmin=99, xi=[99,99],yi=[99,99,99,99], ya=[0,0,0,0];
   const keep=[];
   for(const k of arr){
    const [i,x0,x1]=k,t=types[i];
    if(x0>ex[0]||x1>ex[1]||t.y.some((v,j)=>v>ends[j])||cap.some((v,b)=>!v&&(t.f>>b&1)))continue;
    keep.push(k);
    common&=t.f;union|=t.f;dmin=Math.min(dmin,bits(t.f));xi[0]=Math.min(xi[0],x0);xi[1]=Math.min(xi[1],x1);
    for(let j=0;j<4;j++){yi[j]=Math.min(yi[j],t.y[j]);ya[j]=Math.max(ya[j],t.y[j]);}
   }
   for(let b=0;b<8;b++){low[b]+=need[z]*((common>>b)&1);high[b]+=need[z]*((union>>b)&1);}
   for(let j=0;j<4;j++){yMin[j]+=need[z]*yi[j];yMax[j]+=need[z]*ya[j];}
   for(let e=0;e<2;e++)emin[e]+=need[z]*xi[e];
   minTotal+=need[z]*dmin;
   if(keep.length/need[z]<score){selected=z;score=keep.length/need[z];}
   return keep;
  });
  if(!score||cap.some((v,b)=>v<low[b]||v>high[b])||ends.some((v,j)=>v<yMin[j]||v>yMax[j])||emin.some((v,e)=>v>ex[e])||minTotal>cap.reduce((a,b)=>a+b,0))return "empty";
  need[selected]--;
  for(const [i,x0,x1] of trimmed[selected]){
   const t=types[i];
   const next=trimmed.map((arr,z)=>!need[z]?[]:arr.flatMap(k=>{
    const [j,j0,j1]=k;
    if(z===selected&&j<i)return [];
    const common=pair[i][j];
    if(!common||picks.some(p=>!(types[p].m&common)))return [];
    const more=bits(common)-3;
    return [[j,j0+(((selected^z)&1)?more:0),j1+(((selected^z)&2)?more:0)]];
   }));
   if(next.some((arr,z)=>need[z]&&!arr.length))continue;
   ex[0]-=x0;ex[1]-=x1;
   for(let j=0;j<4;j++)ends[j]-=t.y[j];
   for(let b=0;b<8;b++)if(t.f>>b&1){cap[b]--;for(let e=0;e<2;e++)if(!(selected>>e&1))zeros[e][b]++;}
   picks.push(i);
   const result=search(next);
   if(result!=="empty")return result;
   picks.pop();
   ex[0]+=x0;ex[1]+=x1;
   for(let j=0;j<4;j++)ends[j]+=t.y[j];
   for(let b=0;b<8;b++)if(t.f>>b&1){cap[b]++;for(let e=0;e<2;e++)if(!(selected>>e&1))zeros[e][b]--;}
  }
  need[selected]++;
  return "empty";
 }
 return {result:search(domains),nodes,depth};
}

const matches = [
 [[7,56,11,52],5], [[7,56,11,52],6],
 [[7,56,11,84],5], [[7,56,11,84],6],
 [[7,56,73,146],5],
];
const cases=matches.map(([G,q])=>{
 const A=[7,11,13,14].map((mask,i)=>mask|G[i]<<4);
 const base=[5,6,9,10];
 const Z=[q,11-q,11-q,q];
 const sides=[[-1,-1,0,1],[0,1,-1,-1]];
 const F=base.map(supportMask=>Array.from({length:256},(_,mask)=>mask).filter(f=>{
  if(bits(f)<4)return false;
  const m=supportMask|f<<4;
  return A.every((a,i)=>bits(a&m)>=3&&A.slice(i+1).every(b=>(a&b&m)!==0));
 }));
 const freeCap=Array.from({length:8},(_,b)=>14-G.filter(mask=>mask>>b&1).length);
 const oneCosts=sides.map((side,e)=>F.map((group,z)=>group.map(f=>A.reduce(
  (cost,a,i)=>cost+(side[i]===1-(z>>e&1)?bits(a&(base[z]|f<<4))-3:0),0))));
 return {A,base,G,Z,F,freeCap,oneCosts};
});
const out=cases.map(c=>solve(c,600000));
if(out.some(x=>x.result!=="empty"))throw Error("The exclusion did not finish");
const visits=out.map(x=>x.nodes);
if(visits.join(",")!=="88808,215457,39415,73406,37671")throw Error("Unexpected replay");
console.log(out);
```
