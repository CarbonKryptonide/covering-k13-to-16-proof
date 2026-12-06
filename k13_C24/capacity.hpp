#include <array>
#include <algorithm>
#include <iostream>
#include <fstream>
#include <vector>
#include <numeric>
using namespace std;
int pop[4096],points[24],used[12],q;
unsigned long long calls=0,complete=0;
struct Option{int mask,degree;};
unsigned key(int x){
 // With equal degrees and intersection size, sort on the mask in descending order.
 // Intersection size with the first endpoint is column-permutation invariant.
 return (pop[x]*16+pop[x&points[0]])*4096+4095-x;
}
void extend(int n,const vector<Option>& options,int ties){
 calls++;
 if(n==24){
  for(int c:used)if(c!=13)return;
  complete++;return;
 }
 int need=24-n, cap[12],planes[4]={},ones=0,zeros=0,sum=0;
 for(int j=0;j<12;j++){
  cap[j]=13-used[j];if(cap[j]<0||cap[j]>need)return;
  sum+=cap[j]; if(cap[j]==need)ones|=1<<j;if(!cap[j])zeros|=1<<j;
  for(int i=0;i<4;i++)if(cap[j]>>i&1)planes[i]|=1<<j;
 }
 auto dot=[&](int x){return pop[x&planes[0]]+2*pop[x&planes[1]]+4*pop[x&planes[2]]+8*pop[x&planes[3]];};
 int room[24];for(int i=0;i<n;i++)room[i]=dot(points[i])-3*(need-1);
 vector<Option> valid;
 for(auto o:options){
  int x=o.mask;
  if((x&ones)!=ones||(x&zeros)||dot(x)<o.degree+3*(need-1))continue;
  bool ok=true;for(int i=0;i<n;i++)if(pop[x&points[i]]>room[i]){ok=false;break;}
  if(ok)valid.push_back(o);
 }
 if(valid.empty())return;
 for(int k=0;k<(int)valid.size();k++){
  int x=valid[k].mask,d=valid[k].degree;
  if(d*need>sum)break;
  // Columns with identical prefixes are contiguous; maximize the candidate mask.
  if(x&~(x>>1)&ties)continue;
  vector<Option> next;
  for(int l=k;l<(int)valid.size();l++){
   int both=x&valid[l].mask;
   if(pop[both]<3)continue;
   bool ok=true;
   for(int i=0;i<n;i++)if(!(both&points[i])){ok=false;break;}
   if(ok)next.push_back(valid[l]);
  }
  if(next.empty()&&need>1)continue;
  points[n]=x;for(int j=0;j<12;j++)used[j]+=(x>>j)&1;
  extend(n+1,next,ties&~(x^(x>>1)));
  for(int j=0;j<12;j++)used[j]-=(x>>j)&1;
 }
}
