#include <bits/stdc++.h>
using namespace std;
int pc(int x){return __builtin_popcount((unsigned)x);}
const int p=5,V=10,baseFull=(1<<10)-1;
int root[10], A[10], C[128], masks[243], wants[12], counts[12], selected[14], budget=0;
int r(int x){return root[x]==x?x:root[x]=r(root[x]);}
long long geom=0, eligible=0, searchNodes=0, maxNodes=0;
vector<pair<int,int>> adj;
int pairmap[10][10];
bool dfs(int L,const vector<int>&can){
 if(++budget>1000000)throw runtime_error("cutoff");
 if(L==0){if(equal(counts,counts+12,wants)){
  cout<<"witness masks";for(int x:A)cout<<" "<<x;for(int x:selected)cout<<" "<<x;cout<<"\n";exit(1);}
  return false;
 }
 for(int i=0;i<12;i++){
  if(wants[i]<counts[i]||wants[i]>counts[i]+L)return false;
  int on=0;for(int q:can)on|=q>>i&1;
  if(on==0&&counts[i]<wants[i])return false;
 }
 for(int j=0;j<(int)can.size();j++){
  int x=can[j];bool ok=true;
  for(int i=0;i<12;i++){int n=counts[i]+(x>>i&1);
   if(n>wants[i]||n+L-1<wants[i]){ok=false;break;}}
  if(!ok)continue;
  vector<int> nx;
  for(int k=j;k<(int)can.size();k++){
   int y=can[k],u=x&y;if(pc(u)<3)continue;
   if(any_of(A,A+10,[&](int a){return !(u&a);} ))continue;
   if(any_of(selected,selected+14-L,[&](int a){return !(u&a);} ))continue;
   nx.push_back(y);
  }
  if(L>1&&nx.empty())continue;
  for(int i=0;i<12;i++)counts[i]+=x>>i&1;
  selected[14-L]=x;
  dfs(L-1,nx);
  for(int i=0;i<12;i++)counts[i]-=x>>i&1;
 }
 return false;
}
int main(){
 iota(root,root+10,0);
 for(int i=0;i<p;i++)for(int j=0;j<p;j++)if(i!=j){
  int a=r(i),b=r(p+j);if(a!=b)root[a]=b;else adj.push_back({i,j});}
 assert(adj.size()==11);
 for(int i=0;i<243;i++){
  int a=i;for(int j=0;j<5;j++,a/=3)if(a%3)masks[i]|=1<<(2*j+(a%3-1));}
 for(int m=0;m<1<<(int)adj.size();m++){
  for(int i=0;i<p;i++){int x=3<<(2*i);for(int j=0;j<p;j++)if(i!=j)x|=1<<(2*j);
   for(int j=0;j<(int)adj.size();j++)if((m>>j&1)&&adj[j].first==i)x^=3<<(2*adj[j].second);
   A[2*i]=x;A[2*i+1]=(baseFull^x)|(3<<(2*i));}
  int missing[120],len=0;
  for(int i=0;i<10;i++)for(int j=i+1;j<10;j++)for(int k=j+1;k<10;k++)
   if(!(A[i]&A[j]&A[k]))missing[len++]=(1<<i)|(1<<j)|(1<<k);
  if(len>20)continue; // each free block holds at most five endpoints, hence at most ten endpoint triples
  vector<uint32_t> cov(243);
  for(int a=0;a<243;a++)for(int j=0;j<len;j++)if((masks[a]&missing[j])==missing[j])cov[a]|=1u<<j;
  int ALL=(1u<<len)-1;
  for(int a=0;a<243;a++)for(int b=a;b<243;b++){
   if((cov[a]|cov[b])!=ALL)continue;
   for(int i=0;i<10;i++)A[i]=(A[i]&baseFull)|((masks[a]>>i&1)<<10)|((masks[b]>>i&1)<<11);
   bool ok=true;for(int i=0;i<10&&ok;i++)for(int j=i+1;j<10;j++)if(i/2!=j/2&&pc(A[i]&A[j])<3){ok=false;break;}
   if(!ok)continue;
   geom++;
   vector<int> can;
   for(int tag=0;tag<128;tag++){
    int x=(tag>>5)<<10;for(int j=0;j<5;j++)x|=1<<(2*j+(tag>>j&1));
    if(pc(x)<6||any_of(A,A+10,[&](int y){return pc(x&y)<3;}))continue;
    bool ok=true;for(int i=0;i<10&&ok;i++)for(int j=i+1;j<10;j++)if(!(x&A[i]&A[j])){ok=false;break;}
    if(ok)can.push_back(x);
   }
   if(can.empty())continue;
   eligible++;
   fill(wants,wants+10,7);wants[10]=13-pc(masks[a]);wants[11]=13-pc(masks[b]);
   budget=0;dfs(14,can);searchNodes+=budget;maxNodes=max(maxNodes,(long long)budget);
  }
 }
 cout<<"systems "<<geom<<" feasible-types "<<eligible<<" nodes "<<searchNodes<<" max "<<maxNodes<<" witnesses 0\n";
}
