// Independent point-by-point exhaustive verifier of the nonsaturated inventory.
// Standard C++17; no dependencies. Exhaustion has no node cutoff.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
using namespace std;
using Pools=array<vector<int>,3>;
static int weight[4096];
static unsigned long long nodes=0,prefixes=0;
static vector<int> twin, placed, budgets;
static array<int,3> need;
static int space[12], target;

static bool fit(int x, int N){
 for(int j=0;j<12;j++){if((x>>j&1)?space[j]==0:space[j]==N)return false;}
 return true;
}
static bool complete(const Pools &p) {
 ++nodes;
 int n=need[0]+need[1]+need[2];
 if(!n){
   for(int j=0;j<12;j++)assert(space[j]==0);
   return true;
 }
 // Select the least remaining degree. Keep point masks in increasing / nondecreasing order.
 int c=-1;
 for(int a=0;a<3;a++)if(need[a]){
   if(p[a].empty() || (!a&&int(p[a].size())<need[a]))return false;
   if(c<0)c=a;
 }
 for(int x:p[c]){
   if(!fit(x,n))continue;
   int surplus=13*weight[x]-75; bool admissible=true;
   for(size_t i=0;i<placed.size();i++){
     int used=weight[x&placed[i]]-3;
     surplus-=used;
     if(used>budgets[i]||surplus<0){admissible=false;break;}
   }
   if(!admissible)continue;
   --need[c]; for(int j=0;j<12;j++)space[j]-=x>>j&1;
   Pools q; bool possible=true;
   for(int a=0;a<3&&possible;a++)if(need[a]){
     for(int y:p[a]){
       if(a==c && (y<x || (!a&&y==x)))continue;
       if(!fit(y,n-1) || weight[y&x]<3)continue;
       bool good=true;
       for(int u:twin)if(!(u&x&y)){good=false;break;}
       if(good)for(int u:placed)if(!(u&x&y)){good=false;break;}
       if(good)q[a].push_back(y);
     }
     if(q[a].empty()||(!a&&int(q[a].size())<need[a]))possible=false;
   }
   for(size_t i=0;i<placed.size();i++)budgets[i]-=weight[placed[i]&x]-3;
   budgets.push_back(surplus);placed.push_back(x);
   if(possible&&complete(q))return true;
   placed.pop_back();budgets.pop_back();
   for(size_t i=0;i<placed.size();i++)budgets[i]+=weight[placed[i]&x]-3;
   for(int j=0;j<12;j++)space[j]+=x>>j&1;
   ++need[c];
 }
 return false;
}
// Split the twelve columns into cells of identical prefixes of chosen twins.
// At each split directly generate all numbers of chosen columns per cell.
static bool grow(const vector<int>& cells);
static bool split(const vector<int>& cells,int at,int pos,int remaining,int x,vector<int>& out) {
 if(at==int(cells.size())){
   if(remaining)return false;
   for(int a:twin)if(weight[a&x]!=3)return false;
   for(int a:twin)for(int b:twin)if(!(a&b&x))return false;
   twin.push_back(x);
   bool result=grow(out);
   twin.pop_back();return result;
 }
 const int h=cells[at];
 for(int s=max(0,remaining-(12-pos-h));s<=min(remaining,h);++s){
   if(s)out.push_back(s);
   if(h>s)out.push_back(h-s);
   if(split(cells,at+1,pos+h,remaining-s,x|(((1<<s)-1)<<pos),out))return true;
   if(h>s)out.pop_back();
   if(s)out.pop_back();
 }
 return false;
}
static bool grow(const vector<int>& cells) {
 if(int(twin.size())!=target){
   // Degree-eight high rows must survive the current prefix. Do not await a
   // full twin layout when no such 8-subset exists.
   if(need[2] && twin.size()>=4){
     bool alive=false;for(int z=0;z<4096&&!alive;z++)if(weight[z]==8){
       bool good=true;for(int u:twin)if(weight[z&u]!=3){good=false;break;}
       if(good)alive=true;
     }
     if(!alive)return false;
   }
   vector<int> out;return split(cells,0,0,6,0,out);
 }
 ++prefixes;
 for(int j=0;j<12;j++){
   space[j]=14;
   for(int m:twin)space[j]-=2*(m>>j&1);
   if(space[j]<0||space[j]>need[0]+need[1]+need[2])return false;
 }
 Pools p;
 for(int z=0;z<4096;z++){
   int a=weight[z]-6;if(a<0||a>2||!need[a])continue;
   if(!fit(z,need[0]+need[1]+need[2]))continue;
   bool ok=true;
   for(int m:twin)if(weight[m&z]!=3){ok=false;break;}
   if(ok)for(int m:twin)for(int k:twin)if(!(m&k&z))ok=false;
   if(ok)p[a].push_back(z);
 }
 return complete(p);
}
int main(int argc,char**argv){
 for(int i=0;i<4096;i++)weight[i]=__builtin_popcount(i);
 const int L=atoi(argv[1]);target=atoi(argv[2]);need={L-2*target,40-2*L,L-14};
 assert(*min_element(need.begin(),need.end())>=0);
 const bool found=grow({12});
 cout<<L<<" "<<target<<" "<<prefixes<<" "<<nodes<<" "<<(found?"WITNESS":"EMPTY")<<endl;
 return found?1:0;
}
