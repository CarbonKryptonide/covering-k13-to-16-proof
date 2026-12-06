#include "capacity.hpp"
int main(int argc,char**argv){
 int row=stoi(argv[1]);ifstream in("systems.txt");int col[12];
 for(int j=0;j<row;j++){if(!(in>>q))return 2;for(int &a:col)in>>a;}
 for(int x=0;x<4096;x++)pop[x]=__builtin_popcount(x);
 int n=2*q,ties=0;
 for(int j=0;j<12;j++){
  used[j]=pop[col[j]];for(int i=0;i<n;i++)if(col[j]>>i&1)points[i]|=1<<j;
  if(j<11&&col[j]==col[j+1])ties|=1<<j;
 }
 vector<Option> options;
 for(int x=0;x<4096;x++)if(pop[x]>=6){
  bool ok=true;for(int i=0;i<n;i++){
   if(pop[x&points[i]]<3)ok=false;
   for(int j=0;j<i;j++)if(!(x&points[i]&points[j]))ok=false;
  }
  if(ok)options.push_back({x,pop[x]});
 }
 sort(options.begin(),options.end(),[](auto a,auto b){return key(a.mask)<key(b.mask);});
 extend(n,options,ties);
 cout<<"system "<<row<<" q "<<q<<" nodes "<<calls<<" completions "<<complete<<endl;
 return complete?1:0;
}
