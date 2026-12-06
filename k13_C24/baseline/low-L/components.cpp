#include <bits/stdc++.h>
using namespace std;
struct row {int x,d,n;};
int pc[4096]; vector<int> masks[9];
vector<int> mult; vector<int> twins; vector<row> rows;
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
int num_left=0;
bool dfs(int role,int rl,const array<int,3>& needs,const array<vector<int>,3>& can, const vector<int>& ex){
 if(++visits>limit){timed=true;return false;}
 int total=0;for(int j=role;j<3;j++)total+=needs[j]; total+=rl-needs[role];
 if(total==0){
  if(any_of(leftc,leftc+12,[](int x){return x!=0;}))return false;
  witnesses++;
  cout<<"WITNESS L="<<L<<" T="<<T<<" ";for(int j=0;j<(int)twins.size();j++)for(int k=0;k<mult[j];k++)cout<<twins[j]<<" ";for(auto a:rows)for(int n=0;n<a.n;n++)cout <<a.x<<" ";cout<<endl;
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
  int x=can[role][k];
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
   if(dfs(role,rl-n,needs,nx,ee))return true;
   rows.pop_back();
   for(int i=0;i<12;i++)leftc[i]+=n*(x>>i&1);
   if(timed)return false;
  }
 }
 return false;
}
array<int,3> needs;
using Sig=array<int,12>; using Cand=array<vector<int>,3>;
vector<int> profile;
long long gen, cap=0; int rev12[4096];
bool smaller_columns(const Sig& s,int x){
 for(int j=1;j<12;j++)if(s[j-1]==s[j] && (x>>(j-1)&3)==1)return false;
 return true;
}
Sig advance(Sig s,int x){
 for(int j=0;j<12;j++) s[j]=2*s[j]+(x>>j&1);
 return s;
}
bool strong_multi(int p, Sig sig, const Cand& can);
bool build(int p,int stage, Sig sig,const Cand& can, vector<int>& cur, array<int,12> bal){
 if(++gen>cap){timed=true;return false;}
 int a=profile[p];
 int r=abs(a);
 if(stage==(a==1?1:2*r)){
  Cand nx=can;
  for(int x:cur){
   nx={filter(nx[0],x),filter(nx[1],x),filter(nx[2],x)};
   twins.push_back(x);mult.push_back(a==1?2:1);
  }
  bool k=strong_multi(p+1,sig,nx);
  for(unsigned j=0;j<cur.size();j++){twins.pop_back();mult.pop_back();}
  return k;
 }
 for(int x:can[0]){
  if(!smaller_columns(sig,x))continue;
  if(stage>0&&stage!=r&&rev12[x]<=rev12[cur.back()])continue;
  bool ok=true;
  for(int j=0;j<stage;j++){
   int n=pc[x&cur[j]];
   if((stage<r||j>=r)?n!=3:(n<3||n>5)){ok=false;break;}
   for(int t:twins)if(!(x&cur[j]&t)){ok=false;break;}
   for(int h=0;h<j;h++)if(!(x&cur[j]&cur[h])){ok=false;break;}
  }
  if(!ok)continue;
  array<int,12> bb=bal;
  for(int i=0;i<12;i++){
   bb[i]+=(stage<r?1:-1)*(x>>i&1);
   if(stage>=r&&(bb[i]<0||bb[i]>2*r-stage-1)){ok=false;break;}
  }
  if(!ok)continue;
  cur.push_back(x); if(build(p,stage+1,advance(sig,x),can,cur,bb))return true; cur.pop_back();
  if(timed)return false;
 }
 return false;
}
bool strong_multi(int p, Sig sig,const Cand& can){
 int nlow=needs[0];for(size_t j=p;j<profile.size();j++)nlow+=(profile[j]==1?1:2*profile[j]);
 if(int(can[0].size())<nlow||int(can[1].size())*5<needs[1]||int(can[2].size())*6<needs[2])return false;
 if(p==int(profile.size())){
  leaves++;
  for(int j=0;j<12;j++){leftc[j]=13;for(size_t i=0;i<twins.size();i++)leftc[j]-=mult[i]*(twins[i]>>j&1);}
  return dfs(0,needs[0],needs,can,{});
 }
 vector<int> cur;return build(p,0,sig,can,cur,{});
}
int main(int argc,char**argv){
 assert(argc>=5); L=atoi(argv[1]);limit=atoll(argv[2]);cap=atoll(argv[3]);
 for(int j=4;j<argc;j++){int a=atoi(argv[j]);assert(a>=1&&a<=9);profile.push_back(a);if(a==1)T++;}
 for(int i=0;i<4096;i++){for(int j=0;j<12;j++)rev12[i]|=((i>>j)&1)<<(11-j);pc[i]=__builtin_popcount(i);if(pc[i]>=6&&pc[i]<=8)masks[pc[i]].push_back(i);}
 int m=0;for(int a:profile)m+=2*a;
 needs={L-m,36-2*L,L-12};assert(needs[0]>=0);
 bool r=strong_multi(0,{},{masks[6],masks[7],masks[8]});
 cout<<"L="<<L<<" half=";for(int a:profile)cout<<a<<",";cout<<" gen="<<gen<<" leaves="<<leaves<<" dfs="<<visits<<" witness="<<r<<" cutoff="<<timed<<endl;
 return r?1:timed?2:0;
}
