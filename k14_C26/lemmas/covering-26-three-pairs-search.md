# 26-point three-pair completion search

Use this JavaScript with the companion proof note.

```js
function countBits(x){let n=0;for(;x;x&=x-1)n++;return n}
function run(c, maxNodes){
 const {F,Z,m0s,A,losses,freeCap,mmEx,oneCosts}=c;
 const types=F.flatMap((fs,z)=>fs.map((f,i)=>({z,f,m:m0s[z]|f<<6,e:oneCosts.map(row=>row[z][i])})));
 const groups=Z.map((_,z)=>types.map((t,i)=>t.z===z?i:-1).filter(i=>i>=0));
 const pair=types.map(x=>types.map(y=>{
   const meet=x.m&y.m, excess=countBits(meet)-3;
   if(excess<0||A.some(a=>(a&meet)===0))return null;
   return [0,1,2].map(e=>((x.z^y.z)>>e)&1?excess:0);
 }));
 const order=Z.map((n,z)=>({n,z})).filter(x=>x.n).sort((a,b)=>groups[a.z].length-groups[b.z].length||b.n-a.n).flatMap(x=>Array(x.n).fill(x.z));
 const picked=[], cap=freeCap.slice(), budget=losses.map((v,e)=>4-v-mmEx[e]), stats={nodes:0,maxDepth:0};
 const meets=[];
 function fits(i,d){
  const x=types[i];
  if(cap.some((v,q)=>v===0&&((x.f>>q)&1)))return null;
  const spent=x.e.slice();
  for(let j=0;j<d;j++){
   const e=pair[i][picked[j]];
   if(!e)return null;
   for(let k=0;k<3;k++)spent[k]+=e[k];
  }
  if(spent.some((v,k)=>v>budget[k]))return null;
  for(const m of meets)if(!(m&x.m))return null;
  return spent;
 }
 function dfs(d){
  stats.nodes++;stats.maxDepth=Math.max(stats.maxDepth,d);
  if(stats.nodes>maxNodes)return "cutoff";
  if(d===20)return "witness";
  if(cap.some(v=>v>20-d))return "empty";
  const z=order[d], min=order[d-1]===z?picked[d-1]:-1;
  for(const i of groups[z]){
   if(i<min)continue;
   const spent=fits(i,d);
   if(!spent)continue;
   const x=types[i];
   for(let q=0;q<6;q++)cap[q]-=(x.f>>q)&1;
   for(let k=0;k<3;k++)budget[k]-=spent[k];
   for(const j of picked)meets.push(types[j].m&x.m);
   picked.push(i);
   const result=dfs(d+1);
   if(result!=="empty")return result;
   picked.pop();meets.length-=d;
   for(let k=0;k<3;k++)budget[k]+=spent[k];
   for(let q=0;q<6;q++)cap[q]+=(x.f>>q)&1;
  }
  return "empty";
 }
 const result=dfs(0);
 return {...stats,result, witness:result==="witness"?[...A,...picked.map(i=>types[i].m)]:undefined};
}
```
