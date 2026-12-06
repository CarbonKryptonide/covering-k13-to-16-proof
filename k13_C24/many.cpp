#include "capacity.hpp"
#include <utility>
#include <cstdlib>
int paired[12],supportN,freeN;
vector<pair<int,int>> freeChoices;
vector<Option> masks;
unsigned long long matrices=0,systems=0,eligible=0;
void endpoints(int i,int ties){
 if(i==q){
  systems++;
  vector<Option> opt;
  for(auto o:masks){
   int x=o.mask;bool ok=true;
   for(int j=0;j<2*q&&ok;j++){
    int xy=x&points[j];
    if(pop[xy]<3){ok=false;break;}
    for(int k=0;k<j;k++)if(!(xy&points[k])){ok=false;break;}
   }
   if(ok)opt.push_back(o);
  }
  if(opt.empty())return;
  eligible++;
  for(int j=0;j<12;j++){used[j]=0;for(int h=0;h<2*q;h++)used[j]+=points[h]>>j&1;}
  sort(opt.begin(),opt.end(),[](auto a,auto b){return key(a.mask)<key(b.mask);});
  extend(2*q,opt,0); // No column symmetry is required in the completion.
  return;
 }
 for(auto [a,b]:freeChoices){
  // Lexicographically sort the ternary free-column signatures by prefix.
  int u=paired[2*i]|(a<<supportN),v=paired[2*i+1]|(b<<supportN);
  if(a&~(a>>1)&ties)continue;
  int next=ties&~(a^(a>>1));
  if(b&~(b>>1)&next)continue;
  next&=~(b^(b>>1));
  bool ok=true;
  for(int h=0;h<2*i&&ok;h++){
   if(pop[u&points[h]]<3||pop[v&points[h]]<3||!(u&v&points[h])){ok=false;break;}
   for(int j=0;j<h;j++)if(!(points[h]&points[j]&u)||!(points[h]&points[j]&v)){ok=false;break;}
  }
  if(ok){points[2*i]=u;points[2*i+1]=v;endpoints(i+1,next);}
 }
}
int main(int argc,char**argv){
 q=atoi(argv[1]);if(q<3||q>6)return 2;
 for(int x=0;x<4096;x++)pop[x]=__builtin_popcount(x);
 supportN=2*q;freeN=12-supportN;
 for(int a=0;a<(1<<freeN);a++)for(int b=0;b<(1<<freeN);b++){
  if((a&b)||pop[a]+q+1<6||pop[b]+q+1<6)continue;
  freeChoices.emplace_back(a,b);
 }
 for(int x=0;x<4096;x++)if(pop[x]>=6){
  bool ok=true;for(int i=0;i<q;i++)if(pop[(x>>(2*i))&3]!=1)ok=false;
  if(ok)masks.push_back({x,pop[x]});
 }
 int signs=(q-1)*(q-2)-1;
 for(int z=0;z<(1<<signs);z++){
  int k=0;
  for(int i=0;i<q;i++){
   int u=3<<(2*i),v=u;
   for(int j=0;j<q;j++)if(i!=j){
    int bit=(i==0||j==0||(i==1&&j==2))?0:(z>>(k++)&1);
    u|=1<<(2*j+bit);v|=1<<(2*j+1-bit);
   }
   paired[2*i]=u;paired[2*i+1]=v;
  }
  if(k!=signs)return 2;
  matrices++;endpoints(0,freeN?((1<<(freeN-1))-1):0);
 }
 cout<<"q "<<q<<" matrices "<<matrices<<" endpoint systems "<<systems<<" eligible "<<eligible<<" completion nodes "<<calls<<" completions "<<complete<<endl;
 return complete?1:0;
}
