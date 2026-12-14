// Checks the whole 200,723-die tournament from paley_eight_tournament.py.
// Build and run:  g++ -O3 -march=native check_200723.cpp -o check && ./check
// Multiplying both labels by a nonzero square only reorders the sides, so
// the first die need only be 0, 1 or one non-square.
#include <bits/stdc++.h>
using namespace std;
int main(){
 const int p=200723,h=153,a=25437,R=p-1;
 vector<char>sq(p,0);for(long x=1;x<p;x++)sq[x*x%p]=1;
 vector<int>Q;for(int q=1;q<p;q++)if(sq[q])Q.push_back(q);
 int n=1;while(sq[n])n++;
 // die j, side by side: (offset + q*j) mod p
 vector<int32_t>step(R),off(R),base(R),d(R);
 for(int r=0;r<R;r++){off[r]=r<R/2?a:p-1-a;step[r]=Q[r%(R/2)];}
 int reps[3]={0,1,n};vector<int32_t>I[3];
 for(int k=0;k<3;k++){I[k].resize(R);for(int r=0;r<R;r++)I[k][r]=(off[r]+(long)step[r]*reps[k])%p;}
 d=off; long bad=0,done=0; long beats[3]={0,0,0};
 for(int j=0;j<p;j++){
  for(int k=0;k<3;k++){ if(j==reps[k])continue; const int32_t*x=I[k].data(),*y=d.data();
   int net=0;for(int r=0;r<R;r++)net+=(x[r]>y[r])-(x[r]<y[r]);
   int c=(reps[k]-j+p)%p, want=sq[c]?2*h:-2*h; bad+=net!=want; beats[k]+=net>0; done++;}
  for(int r=0;r<R;r++){int v=d[r]+step[r];d[r]=v>=p?v-p:v;}
  if(j%40000==0){fprintf(stderr,"j=%d bad=%ld t=%ld\n",j,bad,clock()/CLOCKS_PER_SEC);}
 }
 printf("non-square used %d; matchups computed %ld; mismatches %ld; dice beaten by 0,1,n: %ld %ld %ld\n",n,done,bad,beats[0],beats[1],beats[2]);
}
