// Eight-player Paley dice: generator, tournament view, full check, scan over a.
// Combines paley_eight_tournament.py with check_200723.cpp.
//
// Build:  g++ -O3 -march=native paley_eight.cpp -o paley8
// Run:
//   ./paley8 die J [a]           print the p-1 faces of die J
//   ./paley8 tournament [8 labels]   8-die matrix, wins, common winners
//   ./paley8 verify [a ...]      check the whole tournament (about 30 s per a)
//   ./paley8 scan [file.csv]     try every a from 0 to p-1
#include <bits/stdc++.h>
using namespace std;

int p, h, a0;                 // prime, constant h, first a with C(a) = h
vector<signed char> chiT;     // Legendre symbol
vector<int> Q, C;             // nonzero squares; running total C(a)

int chi(long x){ x%=p; return chiT[x<0?x+p:x]; }
bool isPrime(int n){ for(int d=2;(long)d*d<=n;d++) if(n%d==0) return false; return n>1; }

void build(){
  p=7*7*(1<<12)+1;            // just above the Graham-Spencer bound
  while(!(p%4==3 && isPrime(p))) p++;
  chiT.assign(p,-1); chiT[0]=0;
  for(long x=1;x<p;x++) chiT[x*x%p]=1;
  for(int q=1;q<p;q++) if(chiT[q]==1) Q.push_back(q);
  long s=0; for(long t=1;t<p;t++) s+=t*chiT[t];
  h=-s/p;
  C.assign(p,0); for(int a=1;a<p;a++) C[a]=C[a-1]+chiT[a];
  a0=0; while(C[a0]!=h) a0++;
}

// table entry (0..p-1) of die j on every row, for offsets a and p-1-a
vector<int32_t> entries(int a,int j){
  vector<int32_t> v; v.reserve(p-1);
  for(int o: {a,p-1-a}) for(int q: Q) v.push_back((o+(long)q*j)%p);
  return v;
}

// wins minus losses of die i against die j (different rows cancel)
int net(const vector<int32_t>&x,const vector<int32_t>&y){
  int n=0; for(size_t r=0;r<x.size();r++) n+=(x[r]>y[r])-(x[r]<y[r]); return n;
}

bool verify(int a){
  int ns=1; while(chiT[ns]==1) ns++;
  int reps[3]={0,1,ns}, e=C[a]-h;
  vector<int32_t> I[3]; for(int k=0;k<3;k++) I[k]=entries(a,reps[k]);
  vector<int32_t> d=entries(a,0), step;
  for(int t=0;t<2;t++) step.insert(step.end(),Q.begin(),Q.end());
  long done=0, notPaley=0, notFormula=0, beats[3]={0,0,0};
  for(int j=0;j<p;j++){
    for(int k=0;k<3;k++){
      int i=reps[k]; if(i==j) continue;
      int n=net(I[k],d), c=chi((long)i-j); done++;
      beats[k]+=n>0;
      notPaley+=(long)n*c<=0;
      notFormula+=n!=2*h*c+2*e*(chi(i)-chi(j));
    }
    for(int r=0;r<p-1;r++){ int v=d[r]+step[r]; d[r]=v>=p?v-p:v; }   // next die
  }
  printf("a=%d C(a)=%d: %ld matchups, %ld break Paley, %ld differ from formula; "
         "dice 0,1,%d beat %ld %ld %ld\n",a,C[a],done,notPaley,notFormula,ns,beats[0],beats[1],beats[2]);
  return notPaley==0;
}

void tournament(vector<int> P){
  vector<vector<int32_t>> D; for(int x:P) D.push_back(entries(a0,x));
  printf("Matrix (+1 = row beats column), from the actual dice\n");
  for(int i=0;i<8;i++){
    int w=0; printf("%7d",P[i]);
    for(int j=0;j<8;j++){ int n=i==j?0:net(D[i],D[j]); w+=n>0; printf(" %3d",(n>0)-(n<0)); }
    printf("   wins %d\n",w);
  }
  auto winner=[&](const vector<int>&o){
    for(int c=0;c<p;c++){ bool all=true; for(int x:o) if(chi((long)c-x)!=1){all=false;break;} if(all) return c; }
    return -1; };
  for(int k=0;k<8;k++){ auto o=P; o.erase(o.begin()+k);
    printf("omit %d: die %d beats the other seven\n",P[k],winner(o)); }
}

void scan(const char*path){
  // N(i,j) = 2h chi(i-j) + 2e (chi(i)-chi(j)), e = C(a)-h.  Paley iff |e| < h/2.
  FILE*f=fopen(path,"w"); if(!f){perror(path);exit(1);}
  fprintf(f,"a,second_offset,running_total,equal_margins\n");
  long paley=0, equal=0;
  for(int a=0;a<p;a++) if(2*abs(C[a]-h)<h){
    paley++; equal+=C[a]==h;
    fprintf(f,"%d,%d,%d,%s\n",a,p-1-a,C[a],C[a]==h?"yes":"no");
  }
  fclose(f);
  printf("%ld values of a give the Paley tournament, %ld with equal margins; saved to %s\n",paley,equal,path);
}

int main(int argc,char**argv){
  build();
  printf("p=%d, faces per die=%d, h=%d, first a=%d\n",p,p-1,h,a0);
  string mode=argc>1?argv[1]:"";
  auto arg=[&](int k,int lim){ int v=atoi(argv[k]); if(v<0||v>=lim){fprintf(stderr,"value out of range: %s\n",argv[k]);exit(1);} return v; };
  if(mode=="die" && argc>2){
    int j=arg(2,p), a=argc>3?arg(3,p):a0; auto v=entries(a,j);
    for(int r=0;r<p-1;r++) printf("%lld\n",(long long)p*r+v[r]+1);
  } else if(mode=="tournament"){
    vector<int> P={9956,18947,24124,43254,62538,79875,89694,179662};
    if(argc==10) for(int k=0;k<8;k++) P[k]=arg(k+2,p);
    tournament(P);
  } else if(mode=="verify"){
    if(argc==2) verify(a0);
    for(int k=2;k<argc;k++) verify(arg(k,p));
  } else if(mode=="scan"){
    scan(argc>2?argv[2]:"a_values.csv");
  } else puts("usage: die J [a] | tournament [8 labels] | verify [a ...] | scan [file.csv]");
}
