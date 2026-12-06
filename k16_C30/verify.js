"use strict";
const assert = require("node:assert/strict");
const fs = require("node:fs");
const path = require("node:path");
const det = A=>{if(!A.length)return 1n;let M=A.map(r=>r.map(BigInt)),p=1n,sgn=1n;for(let k=0;k<M.length-1;k++){if(M[k][k]===0n){const j=M.findIndex((r,i)=>i>k&&r[k]!==0n);if(j<0)return 0n;[M[j],M[k]]=[M[k],M[j]];sgn=-sgn;}for(let i=k+1;i<M.length;i++)for(let j=k+1;j<M.length;j++){let n=M[i][j]*M[k][k]-M[i][k]*M[k][j];assert.equal(n%p,0n);M[i][j]=n/p;}p=M[k][k];for(let i=k+1;i<M.length;i++)M[i][k]=0n;}return sgn*M.at(-1).at(-1);};
const capacities=[];
for(let u=4;u<=6;u++)for(let w=4;w<=6;w++){
  if(u+w>10)continue;
  const need=588-640+8*(u+w);
  if(need<=u*w)capacities.push([u,w,need,u*w-need]);
}
assert.deepEqual(capacities,[[4,4,12,4],[4,5,20,0],[5,4,20,0]]);
const singularTriples=(d,es)=>{const out=[]; for(const a of es)for(const b of es)for(const c of es)if(a<=b&&b<=c&&det([[d,a,b],[a,d,c],[b,c,d]])===0n)out.push([a,b,c]);return out;};
assert.deepEqual(singularTriples(13,[-11,-5,1,7]),[]);
assert.deepEqual(singularTriples(9,[-7,-3,1,5]),[[-7,-3,-3]]);
const inner=[];
for(const x of [-2,2,6,10])for(const y of [-2,2,6,10])for(const z of [-2,2,6,10])if(3*x+3*y+2*z===0)inner.push([x,y,z]);
assert.deepEqual(inner,[[-2,-2,6]]);
const edges=[[0,1],[0,2],[0,3],[1,2],[1,3],[2,3]];
let matrices=0,profiles=0;const compatible={};
for(let n=0;n<729;n++){
  const A=Array.from({length:4},(_,i)=>Array.from({length:4},(_,j)=>i===j?3:0));
  edges.forEach(([i,j],k)=>A[i][j]=A[j][i]=Math.floor(n/3**k)%3);
  const t=A.map(r=>6-r.reduce((a,b)=>a+b,0));
  if(t.some(e=>e<0)||[1,2,3,4].some(k=>det(A.slice(0,k).map(r=>r.slice(0,k)))<=0n))continue;
  matrices++;
  for(let a=0;a<=t[0];a++)for(let b=0;b<=t[1];b++)for(let c=0;c<=t[2];c++)for(let d=0;d<=t[3];d++){
    profiles++;
    const s=[a,b,c,d].map(x=>2*x-1),h=a+b+c+d;
    if(det(A.map((r,i)=>[...r,3*s[i]]).concat([[...s,28]]))!==0n)continue;
    assert(h>=3);compatible[h]=(compatible[h]??0)+1;
  }
}
assert.equal(matrices,187);assert.equal(profiles,4960);
assert.deepEqual(compatible,{3:4,4:36,5:12,6:8,7:4});
const bs=fs.readFileSync(path.join(__dirname,"blocks.txt"),"utf8").trim().split(/\n/).map(r=>new Set(r.trim().split(/\s+/).map(Number)));
assert.equal(bs.length,13);assert.equal(new Set(bs.map(b=>[...b].sort((x,y)=>x-y).join(","))).size,13);
assert(bs.every(s=>s.size===16&&[...s].every(x=>Number.isInteger(x)&&x>=1&&x<=30)));
let triples=0;
for(let a=1;a<=30;a++)for(let b=a+1;b<=30;b++)for(let c=b+1;c<=30;c++){assert(bs.some(r=>r.has(a)&&r.has(b)&&r.has(c)));triples++;}
assert.equal(triples,4060);
console.log({triples,matrices,profiles,compatible});
