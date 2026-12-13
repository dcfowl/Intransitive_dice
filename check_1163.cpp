// 7-player check: 1163 dice, 1162 faces.
// Build:  g++ -O3 -march=native check_1163.cpp -o check
// Dice:   ./check faces        (compares all 1163 dice with the Paley pattern)
// Groups: ./check 2 1 100000   (checks every group of 6; several minutes)
#include <bits/stdc++.h>
using namespace std; typedef uint64_t u;
const int p=1163,W=19;
int main(int argc,char**argv){
 static int T[1162][p];
 {int q=0,a=147;for(int s:{a,p-1-a}){vector<int>sq(p,0);for(long x=1;x<p;x++)sq[x*x%p]=1;
  for(int v=1;v<p;v++)if(sq[v]){for(int c=0;c<p;c++)T[q][c]=(s+(long)v*c)%p+1;q++;}}}
 vector<int> sq(p,0); for(long x=1;x<p;x++)sq[x*x%p]=1;
 static u B[p][W];
 for(int i=0;i<p;i++)for(int j=0;j<p;j++)if(i!=j&&sq[(i-j+p)%p])B[j][i/64]|=1ULL<<(i%64);
 if(string(argv[1])=="faces"){
  long bad=0; for(int i=0;i<p;i++)for(int j=0;j<p;j++){int n=0;for(int r=0;r<p-1;r++)n+=(T[r][i]>T[r][j])-(T[r][i]<T[r][j]);
   int want=i==j?0:(sq[(i-j+p)%p]?6:-6); if(i<3&&j<3)printf("net %d %d %d\n",i,j,n); if(i!=j&&((n>0)!=(want>0)||n==0))bad++;}
  printf("pairs mismatching %ld\n",bad); return 0;}
 int lo=atoi(argv[1]),step=atoi(argv[2]),budget=atoi(argv[3]);
 time_t t0=time(0); long checked=0,failed=0; int x;
 for(x=lo;x<p&&time(0)-t0<budget;x+=step){
  u A[W];for(int k=0;k<W;k++)A[k]=B[0][k]&B[1][k]&B[x][k];
  for(int y=x+1;y<p;y++){u C[W];for(int k=0;k<W;k++)C[k]=A[k]&B[y][k];
   for(int z=y+1;z<p;z++){u D[W];int nz[W],m=0;for(int k=0;k<W;k++){D[k]=C[k]&B[z][k];if(D[k])nz[m++]=k;}
    for(int w=z+1;w<p;w++){int k=0;while(k<m&&!(D[nz[k]]&B[w][nz[k]]))k++; failed+=(k==m);}
    checked+=p-1-z;}}
  fprintf(stderr,"x=%d checked=%ld failed=%ld t=%ld\n",x,checked,failed,(long)(time(0)-t0));
 }
 printf("start %d next %d checked %ld failed %ld\n",lo,x,checked,failed);
}
