#include <bits/stdc++.h>
using namespace std;
int pc(int a){return __builtin_popcount((unsigned)a);}
int A[8],B[8],S[4],cnt[12],req[12],sel[16],cost,cap=20000;
int remA[8],remU[16];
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
 for(int j=0;j<(int)dom.size()&&!found&&cost<=cap;j++){
  int x=dom[j]; bool ok=true;
  for(int i=0;i<12;i++){int t=cnt[i]+(x>>i&1);if(t>req[i]||t+left-1<req[i]){ok=false;break;}}
  if(!ok)continue;
  int usedA[8],usedU[16],index=16-left,own=12*pc(x)-69;
  for(int i=0;i<8;i++) {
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
  for(int k=j;k<(int)dom.size();k++){
   int y=dom[k],t=x&y;
   if(pc(t)<3||pc(t)-3>own||any_of(A,A+8,[&](int a){return !(a&t);})||any_of(sel,sel+16-left,[&](int a){return !(a&t);}))continue;
   nx.push_back(y);
  }
  if(left>1&&nx.empty())continue;
  for(int i=0;i<12;i++)cnt[i]+=x>>i&1;
  for(int i=0;i<8;i++)remA[i]-=usedA[i];
  for(int i=0;i<index;i++)remU[i]-=usedU[i];
  sel[index]=x;remU[index]=own;dfs(left-1,nx);
  for(int i=0;i<8;i++)remA[i]+=usedA[i];
  for(int i=0;i<index;i++)remU[i]+=usedU[i];
  for(int i=0;i<12;i++)cnt[i]-=x>>i&1;
 }
}
int mask[81],freeDeg[8];
uint64_t Allow[81],suffix[82],All;
void selectFree(int depth,int low,uint64_t cover,int unionBits){
 if(found)return;
 if(depth==4){
  if(cover!=All||unionBits!=255)return;
  for(int i=0;i<8;i++){
   A[i]=B[i];for(int j=0;j<4;j++)A[i]|=((mask[S[j]]>>i)&1)<<(8+j);}
  for(int i=0;i<8;i++)for(int j=i+1;j<8;j++)if(i/2!=j/2&&pc(A[i]&A[j])<3)return;
  endpointCases++;
  for(int i=0;i<8;i++){
    remA[i]=12*pc(A[i])-69;
    for(int j=0;j<8;j++)if(i!=j)remA[i]-=pc(A[i]&A[j])-3;
    if(remA[i]<0)return;
  }
  vector<int> dom;
  for(int i=0;i<256;i++){
   int x=(i>>4)<<8;for(int j=0;j<4;j++)x|=1<<(2*j+(i>>j&1));
   if(pc(x)<6||any_of(A,A+8,[&](int a){return pc(a&x)<3;}))continue;
   int own=12*pc(x)-69;bool budgetOK=true;
   for(int j=0;j<8;j++){int d=pc(x&A[j])-3; own-=d;if(d>remA[j])budgetOK=false;}
   if(own<0||!budgetOK)continue;
   bool ok=true;for(int i=0;i<8&&ok;i++)for(int j=i+1;j<8;j++)if(!(x&A[i]&A[j])){ok=false;break;}
   if(ok)dom.push_back(x);
  }
  if(dom.empty())return;
  typeCases++;fill(req,req+8,8);
  for(int i=0;i<4;i++)req[8+i]=13-pc(mask[S[i]]);
  cost=0;dfs(16,dom);
  searches+=cost;if(cost>cap)cutoffs++;
  return;
 }
 if((cover|suffix[low])!=All || pc(255^unionBits)>4*(4-depth))return;
 // Each free block covers at most choose(4,3)=4 endpoint triples.
 if(__builtin_popcountll(All^cover)>4*(4-depth))return;
 for(int i=low;i<81;i++){S[depth]=i;selectFree(depth+1,i,cover|Allow[i],unionBits|mask[i]);}
}
int main(int argc,char**argv){
 if(argc>1)cap=atoi(argv[1]);
 int r[8];iota(r,r+8,0);auto find=[&](int i){while(r[i]!=i)i=r[i];return i;};
 vector<pair<int,int>> E;for(int i=0;i<4;i++)for(int j=0;j<4;j++)if(i!=j){
   int a=find(i),b=find(4+j);if(a!=b)r[a]=b;else E.push_back({i,j});}
 assert(E.size()==5);
 for(int i=0;i<81;i++){
  int x=i;for(int j=0;j<4;j++,x/=3)if(x%3)mask[i]|=1<<(2*j+x%3-1);
 }
 for(int f=0;f<32&&!found;f++){
  for(int i=0;i<4;i++){
   int x=3<<(2*i);for(int j=0;j<4;j++)if(j!=i)x|=1<<(2*j);
   for(int j=0;j<5;j++)if((f>>j&1)&&E[j].first==i)x^=3<<(2*E[j].second);
   B[2*i]=x;B[2*i+1]=(255^x)|(3<<(2*i));}
  vector<int> missing;for(int i=0;i<8;i++)for(int j=i+1;j<8;j++)for(int k=j+1;k<8;k++)
   if(!(B[i]&B[j]&B[k]))missing.push_back((1<<i)|(1<<j)|(1<<k));
  if(missing.size()>16)continue;
  for(int i=80;i>=0;i--){Allow[i]=0;for(int j=0;j<(int)missing.size();j++)if((mask[i]&missing[j])==missing[j])Allow[i]|=1ull<<j;
    suffix[i]=suffix[i+1]|Allow[i];}
  All=(1ull<<missing.size())-1;matrices++;selectFree(0,0,0,0);
  cerr<<f<<" "<<endpointCases<<" "<<typeCases<<" "<<searches<<" "<<cutoffs<<endl;
 }
 cout<<"switching classes "<<matrices<<" endpoint systems "<<endpointCases<<" eligible "<<typeCases<<" nodes "<<searches<<" cutoffs "<<cutoffs<<" witness "<<found<<"\n";
}
