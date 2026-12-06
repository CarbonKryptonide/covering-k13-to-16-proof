#include <bits/stdc++.h>
using namespace std;
struct row {int x,d,n;};
int pc[4096]; vector<int> masks[9];
vector<int> twins; vector<row> rows;
int leftc[12]; uint64_t prefix[11],leaves,visits,witnesses;
int L,T; uint64_t limit;
bool timed=false;
bool support(int x,int y,int z) {return (x&y&z)!=0;}
vector<int> filter(const vector<int>& a,int x){
 vector<int>b;
 for(int y:a){
  if(pc[x&y]!=3)continue;
  bool ok=true;
  for(int t:twins)if(!support(x,y,t)){ok=false;break;}
  if(ok)b.push_back(y);
 }
 return b;
}
int surplus(int d){return 12*d-69;}
int num_left=0; int adj=2047; int rev12[4096];
bool dfs(int role,int rl,const array<int,3>& needs,const array<vector<int>,3>& can, const vector<int>& ex){
 if(++visits>limit){timed=true;return false;}
 int total=0;for(int j=role;j<3;j++)total+=needs[j]; total+=rl-needs[role];
 if(total==0){
  if(any_of(leftc,leftc+12,[](int x){return x!=0;}))return false;
  witnesses++;
  cout<<"WITNESS L="<<L<<" T="<<T<<" ";for(int x:twins)cout <<x<<" "<<x<<" ";for(auto a:rows)for(int n=0;n<a.n;n++)cout <<a.x<<" ";cout<<endl;
  return true;
 }
 if(rl==0)return dfs(role+1,needs[role+1],needs,can,ex);
 int d=role+6;
 // Per-column capacity and availability.  Bounds here deliberately overestimate,
 // since candidate masks may conflict or share the same excess budget.
 for(int i=0;i<12;i++){
  if(leftc[i]<0||leftc[i]>total)return false;
  int minv=0,maxv=0;
  for(int j=role;j<3;j++){
   int r=j==role?rl:needs[j];if(!r)continue;
   int ones=0,zeros=0;
   for(int y:can[j]){
    int lim=j==0?1:1+surplus(j+6)/(j+3);
    if(y>>i&1)ones+=lim;else zeros+=lim;
   }
   maxv+=min(r,ones);minv+=max(0,r-zeros);
  }
  if(leftc[i]<minv||leftc[i]>maxv)return false;
 }
 for(size_t k=0;k<can[role].size();k++){
  int x=can[role][k]; if(x&~(x>>1)&adj)continue;
  int maxn=min(rl,d==6?1:1+surplus(d)/(d-3));
  for(int i=0;i<12;i++)maxn=min(maxn,x>>i&1?leftc[i]:total-leftc[i]);
  int own=surplus(d);
  for(size_t j=0;j<rows.size();j++){
   int e=pc[rows[j].x&x]-3;assert(e>=0);
   own-=rows[j].n*e;
   if(e)maxn=min(maxn,ex[j]/e);
  }
  if(own<0||maxn==0)continue;
  maxn=min(maxn,1+own/(d-3));
  array<vector<int>,3> nx;
  for(int j=role;j<3;j++){
   for(size_t p=(j==role?k+1:0);p<can[j].size();p++){
    int y=can[j][p];if(pc[x&y]<3)continue;
    bool ok=true;
    for(int t:twins)if(!support(x,y,t)){ok=false;break;}
    if(ok)for(auto a:rows)if(!support(x,y,a.x)){ok=false;break;}
    if(ok)nx[j].push_back(y);
   }
  }
  for(int n=1;n<=maxn;n++){
   vector<int> ee=ex;
   for(size_t j=0;j<rows.size();j++)ee[j]-=n*(pc[rows[j].x&x]-3);
   ee.push_back(own-(n-1)*(d-3));
   for(int i=0;i<12;i++)leftc[i]-=n*(x>>i&1);
   rows.push_back({x,d,n});
   auto nn=nx; int old=adj; adj &= ~(x^(x>>1));
   for(int t=role;t<3;t++){
    auto& v=nn[t];v.erase(remove_if(v.begin(),v.end(),[&](int y){
     for(size_t h=0;h<rows.size();h++)if(pc[y&rows[h].x]-3>ee[h])return true;
     return false;}),v.end());
   }
   if(dfs(role,rl-n,needs,nn,ee))return true; adj=old;
   rows.pop_back();
   for(int i=0;i<12;i++)leftc[i]+=n*(x>>i&1);
   if(timed)return false;
  }
 }
 return false;
}
array<int,3> needs;
bool visit(const array<int,12>& sig,const array<vector<int>,3>& can){
 int at=twins.size();prefix[at]++;
 if(at==T){
  leaves++;
  for(int i=0;i<12;i++){
   leftc[i]=13;for(int x:twins)leftc[i]-=2*(x>>i&1);
  }
  adj=0; for(int i=0;i<11;i++)if(sig[i]==sig[i+1])adj|=1<<i; return dfs(0,needs[0],needs,can,{});
 }
 for(int x:can[0]){
  bool ok=true;
  for(int i=1;i<12;i++)if(sig[i-1]==sig[i]&&((x>>(i-1)&1)>(x>>i&1))){ok=false;break;}
  if(!ok)continue;
  array<int,12> ns;
  for(int i=0;i<12;i++)ns[i]=2*sig[i]+(x>>i&1);
  array<vector<int>,3> nx={filter(can[0],x),filter(can[1],x),filter(can[2],x)};
  if((int)nx[0].size()<T-at-1+needs[0] || (int)nx[1].size()*5<needs[1] || (int)nx[2].size()*6<needs[2])continue;
  twins.push_back(x);
  if(visit(ns,nx))return true;
  twins.pop_back();
  if(timed)return false;
 }
 return false;
}
int main(int argc,char**argv){
 L=atoi(argv[1]);T=atoi(argv[2]);limit=argc>3?strtoull(argv[3],nullptr,10):50000000;
 assert(L>=12&&L<=18&&T>=0&&T<=9);
 for(int i=0;i<4096;i++){pc[i]=__builtin_popcount(i);if(pc[i]>=6&&pc[i]<=8)masks[pc[i]].push_back(i);}
 for(int i=0;i<4096;i++)for(int j=0;j<12;j++)rev12[i]|=((i>>j)&1)<<(11-j);
 for(auto& arr:masks)sort(arr.begin(),arr.end(),[](int a,int b){return rev12[a]<rev12[b];});
 needs={L-2*T,36-2*L,L-12};
 bool r=visit({}, {masks[6],masks[7],masks[8]});
 cout<<"L="<<L<<" T="<<T<<" prefix=";for(auto n:prefix)cout<<n<<",";
 cout<<" leaves="<<leaves<<" nodes="<<visits<<" witness="<<r<<" cutoff="<<timed<<endl;
 return 0;
}
