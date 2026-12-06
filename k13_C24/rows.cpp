#include <bits/stdc++.h>
using namespace std;
int pc[4096], q, b, b2, base, init, arow[24], rem[24], cnt[12], firstcase=0,lastcase=100000;
long long cases=0,sol=0; unsigned long long nodes[25]{};
struct State{int m, room;};
bool compatible(int y,int x,int n){
 int t=y&x;
 if(pc[t]<3)return false;
 for(int i=0;i<n;i++)if(!(arow[i]&t))return false;
 return true;
}
// Each column class is kept in ascending index order; the smallest integer
// representative puts the ones at the low end of each class.
void dfs(int n,const vector<State>& dom,const vector<int>& groups,int surplus,int lower){
 nodes[n]++;
 if(n==24){
  if(surplus==0){sol++;cout<<"WITNESS";for(int x:arow)cout<<" "<<x;cout<<endl;exit(0);}return;
 }
 int left=24-n;
 int reqOne=0,reqZero=0;
 for(int j=0;j<12;j++){
  int r=13-cnt[j]; if(r>left||r<0)return;
  if(r==left)reqOne|=1<<j;
  if(!r)reqZero|=1<<j;
 }
 int nlow=0;for(auto [x,v]:dom)if(pc[x]==6 && (x&reqOne)==reqOne && !(x&reqZero))nlow+=1+v/3;
 if(nlow<left-surplus)return;
 for(int k=0;k<(int)dom.size();k++){
  auto [x,own]=dom[k]; int e=pc[x]-6;
  if(e*left>surplus)break;
  if((x&reqOne)!=reqOne||(x&reqZero))continue;
  bool ok=true;
  for(int g:groups){
   int z=x&g;
   if(z && (g&~z) && (g&~z&-(g&~z))< (1<<(31-__builtin_clz(z)))){ok=false;break;}
  }
  if(!ok)continue;
  for(int i=0;i<n;i++)rem[i]-=pc[x&arow[i]]-3;
  arow[n]=x;rem[n]=own;
  for(int j=0;j<12;j++)cnt[j]+=x>>j&1;
  vector<State> nx; nx.reserve(dom.size()-k);
  for(int h=k;h<(int)dom.size();h++){
   auto [y,room]=dom[h]; int fee=pc[x&y]-3;
   if(fee<0||fee>room||fee>own)continue;
   if(!compatible(y,x,n))continue;
   bool enough=true;
   for(int i=0;i<n;i++)if(pc[arow[i]&y]-3>rem[i]){enough=false;break;}
   if(enough)nx.push_back({y,room-fee});
  }
  vector<int> ng;for(int g:groups){if(g&x)ng.push_back(g&x);if(g&~x)ng.push_back(g&~x);}
  dfs(n+1,nx,ng,surplus-e,0);
  for(int j=0;j<12;j++)cnt[j]-=x>>j&1;
  for(int i=0;i<n;i++)rem[i]+=pc[x&arow[i]]-3;
 }
}
void run(vector<int> rows){
 cases++; if(cases<firstcase||cases>lastcase)return;
 int n=rows.size(), sur=12; fill(cnt,cnt+12,0);
 for(int i=0;i<n;i++){
  arow[i]=rows[i];sur-=pc[rows[i]]-6;
  rem[i]=12*pc[rows[i]]-69;
  for(int j=0;j<n;j++)if(i!=j)rem[i]-=pc[rows[i]&rows[j]]-3;
 }
 map<int,int> cells;
 for(int j=0;j<12;j++){int s=0;for(auto x:rows){s=2*s+(x>>j&1);cnt[j]+=x>>j&1;}cells[s]|=1<<j;}
 vector<int> groups;for(auto [s,g]:cells)groups.push_back(g);
 vector<State> dom;
 for(int d=6;d<=12;d++)for(int x=0;x<4096;x++)if(pc[x]==d){
  int room=12*d-69;bool ok=true;
  for(int i=0;i<n;i++){int fee=pc[x&rows[i]]-3;if(fee<0||fee>rem[i])ok=false;room-=fee;
  for(int j=0;j<i;j++)if(!(x&rows[i]&rows[j]))ok=false;}
  if(ok&&room>=0)dom.push_back({x,room});
 }
 dfs(n,dom,groups,sur,0);
}
int main(int argc,char**argv){
 for(int i=0;i<4096;i++)pc[i]=__builtin_popcount(i);
 q=atoi(argv[1]);b=atoi(argv[2]);
 if(q==0){
 ifstream in("closed.txt");int n,id=0;
 while(in>>n){
  vector<int> rows(n);int c;
  for(int j=0;j<12;j++){in>>c; for(int i=0;i<n;i++)rows[i]|=((c>>i)&1)<<j;}
  if(++id==b)run(rows);
 }
 if(cases!=1)return 2;
 }
 else if(q==1){int p=63, r=3|(((1<<b)-1)<<6);run({p,r});}
 else{
 b2=atoi(argv[3]); if(argc>4){firstcase=atoi(argv[4]);lastcase=atoi(argv[5]);}
 // columns 0,1 support first pair; 2,3 support second.
 // four endpoint free degrees: 3, b-1, 3, b2-1.
 int ss[8];function<void(int,int)> rec=[&](int k,int lo){
 if(k<8){for(int z=lo;z<9;z++){ss[k]=z;rec(k+1,z);}return;}
 vector<int> v={7,11,13,14};
 for(int j=0;j<8;j++){int z=ss[j];if(z%3)v[z%3-1]|=1<<(4+j);if(z/3)v[2+z/3-1]|=1<<(4+j);}
 if(pc[v[0]]!=6||pc[v[1]]!=b+2||pc[v[2]]!=6||pc[v[3]]!=b2+2)return;
 for(int i=0;i<2;i++)for(int j=2;j<4;j++)if(pc[v[i]&v[j]]<3)return;
 run(v);
 };rec(0,0);
 }
 cout<<"q "<<q<<" b "<<b<<" b2 "<<b2<<" systems "<<cases<<" interval "<<firstcase<<" "<<lastcase<<" nodes";for(auto v:nodes)cout<<" "<<v;cout<<" witness "<<sol<<endl;
}
