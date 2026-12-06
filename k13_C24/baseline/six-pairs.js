"use strict";
const p=6, parent=Array.from({length:2*p},(_,i)=>i), free=[];
function find(x){return parent[x]===x?x:parent[x]=find(parent[x]);}
for(let i=0;i<p;i++)for(let j=0;j<p;j++)if(i!==j){
 const a=find(i),b=find(p+j);
 if(a!==b) parent[a]=b;else free.push([i,j]);
}
const base=Array.from({length:p},(_,i)=>{
 let x=3<<(2*i);for(let j=0;j<p;j++)if(i!==j)x|=1<<(2*j);return x;
});
const full=(1<<(2*p))-1;
let passes=0;const valid=[];
function check(B){
 const A=B.flatMap((x,i)=>[x,((full^x)|(3<<(2*i)))]);
 for(let i=0;i<12;i++)for(let j=i+1;j<12;j++)for(let k=j+1;k<12;k++)if(!(A[i]&A[j]&A[k]))return;
 passes++;valid.push(A);
}
for(let m=0;m<(1<<free.length);m++){
 let B=base.slice();
 for(let j=0;j<free.length;j++)if(m>>j&1){const [r,c]=free[j];B[r]^=3<<(2*c);}
 check(B);
}
console.log({free:free.length,matrices:1<<free.length,passes});
let filtered=0, leaves=0, eligibleMin=99,eligibleMax=0;
for(const A of valid){
 const C=[];
 for(let m=0;m<64;m++){
  let mask=0;for(let j=0;j<6;j++)mask|=1<<(2*j+((m>>j)&1));
  if(A.some((x,i)=>A.slice(i+1).some(y=>!(mask&x&y))))continue;
  C.push(mask);
 }
 filtered++;
 eligibleMin=Math.min(eligibleMin,C.length);eligibleMax=Math.max(eligibleMax,C.length);
 const counts=Array(12).fill(0), target=6;
 function dfs(l,selected,cs){
  leaves++;
  if(!l){
   if(counts.every(x=>x===target))throw Error("12 block witness "+JSON.stringify([...A,...selected]));
   return;
  }
  for(let j=0;j<cs.length;j++){
   const x=cs[j];
   if(counts.some((n,i)=>n+((x>>i)&1)>target||n+((x>>i)&1)+l-1<target))continue;
   const next=cs.slice(j).filter(y=>A.every(a=>x&y&a)&&selected.every(a=>x&y&a));
   if(l>1&&!next.length)continue;
   for(let i=0;i<12;i++)counts[i]+=(x>>i)&1;
   dfs(l-1,selected.concat(x),next);
   for(let i=0;i<12;i++)counts[i]-=(x>>i)&1;
  }
 }
 dfs(12,[],C);
}
console.log({filtered,eligibleMin,eligibleMax,leaves});
