#include <bits/stdc++.h>
using namespace std;
int pc(int a){return __builtin_popcount((unsigned)a);}
int A[6],B[6],S[6],cnt[12],req[12],sel[18],cost,cap=20000;
int remA[6],remU[18];
long long matrices,endpointCases,typeCases,searches,cutoffs;
bool found=false;
void dfs(int left,const vector<int>&dom){
 if(found)return;
 if(++cost>cap)return;
 if(!left){if(equal(req,req+12,cnt)){
   found=true;cout<<"WITNESS ";for(int x:A)cout<<x<<" ";for(int x:sel)cout<<x<<" ";cout<<endl;
  }return;}
 for(int i=0;i<12;i++){
  if(cnt[i]>req[i]||cnt[i]+left<req[i])return;
  bool plus=false,minus=false;for(int x:dom)if(x>>i&1)plus=true;else minus=true;
  if((!plus&&req[i]>cnt[i])||(!minus&&req[i]<cnt[i]+left))return;
 }
 int key=-1,keyval=0,best=1<<20,free=18-left;
 for(int i=0;i<12;i++) {
  int n=req[i]-cnt[i], s=0;for(int x:dom)s+=x>>i&1;
  if(n&&s<best){best=s;key=i;keyval=1;}
  if(n<left&&(int)dom.size()-s<best){best=dom.size()-s;key=i;keyval=0;}
 }
 if(key<0)return;
 for(int i=0;i<6+free;i++){
  int v=i<6?A[i]:sel[i-6],r=i<6?remA[i]:remU[i-6],lo=12,hi=0;
  for(int x:dom){int q=pc(x&v)-3;lo=min(lo,q);hi=max(hi,q);}
  if(left*lo>r||left*hi<r)return;
 }
 for(int j=0;j<(int)dom.size()&&!found&&cost<=cap;j++){
  if(((dom[j]>>key)&1)!=keyval)continue;
  int x=dom[j]; bool ok=true;
  for(int i=0;i<12;i++){int t=cnt[i]+(x>>i&1);if(t>req[i]||t+left-1<req[i]){ok=false;break;}}
  if(!ok)continue;
  int usedA[6],usedU[18],index=18-left,own=12*pc(x)-69;
  for(int i=0;i<6;i++) {
    usedA[i]=pc(A[i]&x)-3;
    if(usedA[i]>remA[i]){ok=false;break;}
    own-=usedA[i];
  }
  if(!ok)continue;
  for(int i=0;i<index;i++){
    usedU[i]=pc(sel[i]&x)-3;
    if(usedU[i]>remU[i]){ok=false;break;}
    own-=usedU[i];
  }
  if(!ok||own<0)continue;
  vector<int> nx;
  for(int k=0;k<(int)dom.size();k++){
   if(k<j&&((dom[k]>>key)&1)==keyval)continue;
   int y=dom[k],t=x&y;
   if(pc(t)<3||pc(t)-3>own||any_of(A,A+6,[&](int a){return !(a&t);})||any_of(sel,sel+18-left,[&](int a){return !(a&t);}))continue;
   nx.push_back(y);
  }
  if(left>1&&nx.empty())continue;
  for(int i=0;i<12;i++)cnt[i]+=x>>i&1;
  for(int i=0;i<6;i++)remA[i]-=usedA[i];
  for(int i=0;i<index;i++)remU[i]-=usedU[i];
  sel[index]=x;remU[index]=own;dfs(left-1,nx);
  for(int i=0;i<6;i++)remA[i]+=usedA[i];
  for(int i=0;i<index;i++)remU[i]+=usedU[i];
  for(int i=0;i<12;i++)cnt[i]-=x>>i&1;
 }
}
int mask[27],freeDeg[6];
uint64_t Allow[27],suffix[28],All;
void selectFree(int depth,int low,uint64_t cover,int unionBits){
 if(found)return;
 if(depth==6){
  if(cover!=All||unionBits!=63)return;
  for(int i=0;i<6;i++){
   A[i]=B[i];for(int j=0;j<6;j++)A[i]|=((mask[S[j]]>>i)&1)<<(6+j);}
  for(int i=0;i<6;i++)for(int j=i+1;j<6;j++)if(i/2!=j/2&&pc(A[i]&A[j])<3)return;
  for(int x:A)if(pc(x)<6)return;
  for(int i=0;i<6;i+=2)if(pc(A[i])+pc(A[i+1])>13)return;
  endpointCases++;
  for(int i=0;i<6;i++){
    remA[i]=12*pc(A[i])-69;
    for(int j=0;j<6;j++)if(i!=j)remA[i]-=pc(A[i]&A[j])-3;
    if(remA[i]<0)return;
  }
  vector<int> dom;
  for(int i=0;i<512;i++){
   int x=(i>>3)<<6;for(int j=0;j<3;j++)x|=1<<(2*j+(i>>j&1));
   if(pc(x)<6||any_of(A,A+6,[&](int a){return pc(a&x)<3;}))continue;
   int own=12*pc(x)-69;bool budgetOK=true;
   for(int j=0;j<6;j++){int d=pc(x&A[j])-3; own-=d;if(d>remA[j])budgetOK=false;}
   if(own<0||!budgetOK)continue;
   bool ok=true;for(int i=0;i<6&&ok;i++)for(int j=i+1;j<6;j++)if(!(x&A[i]&A[j])){ok=false;break;}
   if(ok)dom.push_back(x);
  }
  if(dom.empty())return;
  typeCases++;fill(req,req+6,9);
  for(int i=0;i<6;i++)req[6+i]=13-pc(mask[S[i]]);
  cost=0;dfs(18,dom);
  searches+=cost;if(cost>cap)cutoffs++;
  return;
 }
 if((cover|suffix[low])!=All || pc(63^unionBits)>3*(6-depth))return;
 // Each free block covers at most one endpoint triple.
 if(__builtin_popcountll(All^cover)>(6-depth))return;
 for(int i=low;i<27;i++){S[depth]=i;selectFree(depth+1,i,cover|Allow[i],unionBits|mask[i]);}
}
int main(int argc,char**argv){
 if(argc>1)cap=atoi(argv[1]);
 int r[6];iota(r,r+6,0);auto find=[&](int i){while(r[i]!=i)i=r[i];return i;};
 vector<pair<int,int>> E;for(int i=0;i<3;i++)for(int j=0;j<3;j++)if(i!=j){
   int a=find(i),b=find(3+j);if(a!=b)r[a]=b;else E.push_back({i,j});}
 assert(E.size()==1);
 for(int i=0;i<27;i++){
  int x=i;for(int j=0;j<3;j++,x/=3)if(x%3)mask[i]|=1<<(2*j+x%3-1);
 }
 for(int f=0;f<2&&!found;f++){
  for(int i=0;i<3;i++){
   int x=3<<(2*i);for(int j=0;j<3;j++)if(j!=i)x|=1<<(2*j);
   for(int j=0;j<1;j++)if((f>>j&1)&&E[j].first==i)x^=3<<(2*E[j].second);
   B[2*i]=x;B[2*i+1]=(63^x)|(3<<(2*i));}
  vector<int> missing;for(int i=0;i<6;i++)for(int j=i+1;j<6;j++)for(int k=j+1;k<6;k++)
   if(!(B[i]&B[j]&B[k]))missing.push_back((1<<i)|(1<<j)|(1<<k));
  if(missing.size()>6)continue;
  for(int i=26;i>=0;i--){Allow[i]=0;for(int j=0;j<(int)missing.size();j++)if((mask[i]&missing[j])==missing[j])Allow[i]|=1ull<<j;
    suffix[i]=suffix[i+1]|Allow[i];}
  All=(1ull<<missing.size())-1;matrices++;selectFree(0,0,0,0);
  cerr<<f<<" "<<endpointCases<<" "<<typeCases<<" "<<searches<<" "<<cutoffs<<endl;
 }
 cout<<"switching classes "<<matrices<<" endpoint systems "<<endpointCases<<" eligible "<<typeCases<<" nodes "<<searches<<" cutoffs "<<cutoffs<<" witness "<<found<<"\n";
}
