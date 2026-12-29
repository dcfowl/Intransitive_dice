
#include <bits/stdc++.h>
using namespace std;
int main(int argc,char**argv){
 const int P=67,R=13,N=P*R; double limit=atof(argv[1]); mt19937_64 g(atoi(argv[2])); double T0=atof(argv[3]),T1=atof(argv[4]); int span=atoi(argv[5]); string init=argv[6];
 static int S[P][P],M[P][P]; bool q[P]={0}; for(int x=1;x<P;x++)q[x*x%P]=1;
 for(int i=0;i<P;i++)for(int j=0;j<P;j++)S[i][j]=i==j?0:(q[(i-j+P)%P]?1:-1);
 vector<int>w(N); ifstream in(init); for(int d=0;d<P;d++)for(int k=0;k<R;k++){int x;in>>x;w[x-1]=d;}
 {int c[P]={0};for(int x:w){for(int e=0;e<P;e++)if(e!=x){M[x][e]+=c[e];M[e][x]-=c[e];}c[x]++;}}
 auto f=[&](int m,int s){int v=m-s;return v*v;};
 auto t0=chrono::steady_clock::now(); long long it=0; double T=T0; int exact=0,best=0; vector<int>bw=w;
 for(int i=0;i<P;i++)for(int j=i+1;j<P;j++)exact+=M[i][j]==S[i][j]; best=exact;
 uniform_real_distribution<double>U(0,1); int D[P];
 while(true){
  if(!(it&4095)){double el=chrono::duration<double>(chrono::steady_clock::now()-t0).count(); if(el>limit||exact==2211)break; T=T0*pow(T1/T0,el/limit);} it++;
  int a=g()%N,off=1+g()%span,b=(g()&1)?a+off:a-off; if(b<0||b>=N)continue; int d=w[a],dir=b>a?1:-1;
  memcpy(D,M[d],sizeof D); int delta=0;
  for(int p=a+dir;;p+=dir){int e=w[p]; if(e!=d){int n=D[e]+2*dir; delta+=f(n,S[d][e])-f(D[e],S[d][e]); D[e]=n;} if(p==b)break;}
  if(delta<=0||U(g)<exp(-delta/T)){
    for(int e=0;e<P;e++)if(D[e]!=M[d][e]){exact+=(D[e]==S[d][e])-(M[d][e]==S[d][e]);M[d][e]=D[e];M[e][d]=-D[e];}
    if(dir>0)rotate(w.begin()+a,w.begin()+a+1,w.begin()+b+1);else rotate(w.begin()+b,w.begin()+a,w.begin()+a+1);
    if(exact>best){best=exact;bw=w;}
  }
 }
 vector<vector<int>>X(P); for(int i=0;i<N;i++)X[bw[i]].push_back(i+1); ofstream o("sa_best_"+string(argv[2])+".txt"); for(auto&v:X){for(int x:v)o<<x<<' ';o<<'\n';}
 printf("sa T %g-%g span %d: best exact pairs=%d/2211 moves=%lld\n",T0,T1,span,best,it);
}
