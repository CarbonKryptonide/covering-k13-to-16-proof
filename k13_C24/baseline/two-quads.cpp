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
int num_left=0;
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
bool visit(const array<int,12>& sig,const array<vector<int>,3>& can){
 int at=twins.size();prefix[at]++;
 if(at==T){
  leaves++;
  for(int i=0;i<12;i++){
   leftc[i]=13;for(int x:twins)leftc[i]-=2*(x>>i&1);
  }
  return dfs(0,needs[0],needs,can,{});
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

using Quad = array<int,4>;
uint64_t pack(Quad q) {
  sort(q.begin(),q.end());uint64_t out=0;
  for(int x:q)out=(out<<12)|x;
  return out;
}
bool extend(const vector<int>& A,int x){
 for(size_t i=0;i<A.size();i++){
  if(pc[x&A[i]]!=3)return false;
  for(size_t j=0;j<i;j++)if(!(x&A[i]&A[j]))return false;
 }
 return true;
}
int main(){
 limit=100000000; L=14; T=2;
 for(int i=0;i<4096;i++){pc[i]=__builtin_popcount(i);if(pc[i]>=6&&pc[i]<=8)masks[pc[i]].push_back(i);}
 vector<int> B={(1<<6)-1,7|(7<<6)};
 set<Quad> catalog;
 for(int u:masks[6])if(extend(B,u))for(int v:masks[6])if(v>u&&pc[u&v]==3&&extend(B,v)){
   int M=u&v,F=u^v;
   for(int x=F;x;x=(x-1)&F)if(pc[x]==3){
     int w=M|x,z=M|(F^x);
     if(w>=z||pc[w&u]<4||pc[w&v]<4||!extend(B,w)||!extend(B,z))continue;
     vector<int> q={u,v,w,z};
     auto a=B;bool ok=true;
     for(int t:q){for(size_t i=0;i<a.size();i++)for(size_t j=0;j<i;j++)if((i<2||j<2)&&!(t&a[i]&a[j]))ok=false;a.push_back(t);}
     if(ok)catalog.insert({u,v,w,z});
   }
 }
 set<uint64_t> seen;
 vector<array<int,3>> perms;array<int,3> id={0,1,2};do{perms.push_back(id);}while(next_permutation(id.begin(),id.end()));
 vector<Quad> reps;
 // Each closed quad has unique bipartition up to exchange; keying the four masks is sufficient.
 for(Quad q:catalog){
  if(seen.count(pack(q)))continue;
  reps.push_back(q);
  for(auto a:perms)for(auto b:perms)for(auto c:perms)for(auto d:perms){
   array<array<int,3>,4> act={a,b,c,d};Quad out{};
   for(int j=0;j<4;j++)for(int i=0;i<12;i++)out[j]|=(q[j]>>i&1)<<(3*(i/3)+act[i/3][i%3]);
   seen.insert(pack(out));
  }
 }
 cerr<<"catalog "<<catalog.size()<<" reps "<<reps.size()<<endl;
 uint64_t pairs=0,nodesTotal=0,nonempty=0;
 for(auto a:reps)for(auto b:catalog){
  vector<int> pre=B;for(int x:a)pre.push_back(x);bool good=true;
  for(int i=0;i<4&&good;i++){
   int x=b[i];
   for(int j=0;j<6&&good;j++){
    if(pc[pre[j]&x]!=3){good=false;break;}
    for(int k=0;k<j;k++)if(!(x&pre[j]&pre[k])){good=false;break;}
    for(int k=0;k<i;k++)if(!(x&pre[j]&b[k])){good=false;break;}
   }
  }
  if(!good)continue;
  for(int x:b)pre.push_back(x);
  pairs++;
  array<vector<int>,3> can;
  for(int k=0;k<3;k++)for(int x:masks[6+k])if(extend(pre,x))can[k].push_back(x);
  if(can[0].size()<2||can[1].empty()||can[2].empty())continue;
  for(int i=0;i<12;i++){leftc[i]=13;
   for(int j=0;j<(int)pre.size();j++)leftc[i]-=(j<2?2:1)*(pre[j]>>i&1);}
  if(any_of(leftc,leftc+12,[](int x){return x<0;}))continue;
  nonempty++; twins=pre;visits=0;
  if(dfs(0,2,{2,8,2},can,{}))return 1;
  if(timed)throw runtime_error("cutoff");
  nodesTotal+=visits;
 }
 cout<<"catalog "<<catalog.size()<<" reps "<<reps.size()<<" compatible mixed prefixes "<<pairs<<" searches "<<nonempty<<" nodes "<<nodesTotal<<" no witness\n";
}
