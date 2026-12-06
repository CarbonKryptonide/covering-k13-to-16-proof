function pop(x){let n=0;for(;x;x&=x-1)n++;return n}
const S=[];for(let a=0;a<64;a++)if(pop(a)===2)for(let b=0;b<64;b++)if(pop(b)===2&&!(a&b))S.push([a,b]);
const count={anchors:0,profiles:0,supportLoss:0,subsetLoad:0,excessLoad:0};
const cases=[];
const P=[[0,1],[0,2],[1,2]];
for(let t=0;t<8;t++){
 const B=Array(6).fill(0);
 for(let p=0;p<3;p++)for(let side=0;side<2;side++){
  const k=2*p+side; B[k]|=3<<(2*p);
  const other=[0,1,2].filter(i=>i!==p);
  for(let q=0;q<2;q++)B[k]|=1<<(2*other[q]+(side^(q===0?0:(t>>p)&1)));
 }
 const E=B.map((_,p)=>B.reduce((v,row,i)=>v|(((row>>p)&1)<<i),0));
 const sides=Array.from({length:3},(_,p)=>E.map((s,j)=>(j>>1)===p?-1:(s>>(2*p+1))&1));
 for(const a of S)for(const b of S){
  const G=[3,12,...a,...b], A=E.map((m,j)=>m|(G[j]<<6));
  let ok=true;for(let p=0;p<6&&ok;p++)for(let q=p+1;q<6&&ok;q++){
   if((p>>1)!==(q>>1)&&pop(A[p]&A[q])<3)ok=false;
   for(let r=q+1;r<6&&ok;r++)if(!(A[p]&A[q]&A[r]))ok=false;
  }
  if(!ok)continue;count.anchors++;
  const F=Array.from({length:8},()=>[]), m0s=[];
  for(let z=0;z<8;z++){
   const m0=[0,1,2].reduce((m,p)=>m|(1<<(2*p+((z>>p)&1))),0);m0s.push(m0);
   for(let f=0;f<64;f++){
    if(pop(f)<3)continue;
    const m=m0|(f<<6);let valid=true;
    for(let p=0;p<6&&valid;p++){
     if(pop(A[p]&m)<3)valid=false;
     for(let q=p+1;q<6&&valid;q++)if(!(A[p]&A[q]&m))valid=false;
    }
    if(valid)F[z].push(f);
   }
  }
  const freeCap=Array.from({length:6},(_,c)=>14-G.filter(g=>g&(1<<c)).length);
  const min=Array.from({length:64},(_,g)=>F.map(f=>f.length?Math.min(...f.map(x=>pop(x&g))):0));
  const cap=Array.from({length:64},(_,g)=>freeCap.reduce((v,c,i)=>v+((g>>i)&1)*c,0));
  const mmEx=sides.map(ss=>A.reduce((s,a,i)=>s+A.slice(i+1).reduce((n,b,d)=>{const j=i+1+d;return n+(ss[i]!==-1&&ss[j]!==-1&&ss[i]!==ss[j]?pop(a&b)-((i>>1)===(j>>1)?2:3):0);},0),0));
  const oneCosts=sides.map((ss,e)=>F.map((group,z)=>group.map(f=>A.reduce((v,a,i)=>v+(ss[i]===1-((z>>e)&1)?pop(a&(m0s[z]|f<<6))-3:0),0))));
  const minimumExcess=oneCosts.map(row=>row.map(vals=>vals.length?Math.min(...vals):0));
  for(let a=3;a<=7;a++)for(let b=3;b<=7;b++)for(let c=3;c<=7;c++){
   const q=[a,b,c];let valid=true;const losses=[0,0,0];
   P.forEach(([i,j],r)=>{
    for(let p=0;p<2;p++)for(let s=0;s<2;s++){
     const w=pop(B[2*i+p]&B[2*j+s])+(p===s?q[r]:10-q[r]);
     if(w<6||w>9)valid=false;
     const loss=42-(w-1)*(14-w);losses[i]+=loss;losses[j]+=loss;
    }
   });
   if(!valid)continue;
   for(let x=0;x<=7;x++){
    const Z=[x,c-x,b-x,10-b-c+x,a-x,10-a-c+x,10-a-b+x,a+b+c-10-x];
    if(Z.some((v,j)=>v<0||v&&!F[j].length))continue;count.profiles++;
    if(losses.some(v=>v>4))continue;count.supportLoss++;
    if(min.some((u,mask)=>u.reduce((n,c,i)=>n+c*Z[i],0)>cap[mask]))continue;count.subsetLoad++;
    if(minimumExcess.some((row,e)=>row.reduce((n,c,i)=>n+c*Z[i],0)+losses[e]+mmEx[e]>4))continue;
    count.excessLoad++;
    cases.push({t,G,B,F,Z,losses,freeCap,A,m0s,mmEx,oneCosts});
   }
  }
 }
}
console.log(count);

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
if (JSON.stringify(Object.values(count)) !== JSON.stringify([3780,20928,3328,960,960]))
  throw Error("Incorrect three-pair structural inventory");
const checked = cases.map(c => run(c, 3_000_000));
if (checked.length !== 960 || checked.some(c=>c.result!=="empty") ||
    checked.reduce((s,c)=>s+c.nodes,0)!==2347120 || Math.max(...checked.map(c=>c.maxDepth))!==12)
  throw Error("Three-pair terminal inventory did not replay");
console.log("three-pair replay: 960 completed cases, 2,347,120 visits, no witness/cutoff");
