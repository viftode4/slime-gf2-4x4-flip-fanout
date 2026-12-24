// Kauers-Moosbauer style pool recursion (their Alg. 2) on top of the flipN walker.
// Pool of schemes at rank r; from random pool members walk up to ELL flips until rank drops;
// collect S schemes at the lower rank; recurse. No plus transitions (the paper has none).
// usage: pool NN SEED S ELL TARGET OUTPREFIX MAXFLIPS_TOTAL
#define main walk_main
#include "flipN.c"
#undef main
#include <time.h>
#ifndef MAXS
#define MAXS 2000
#endif
static u16 P[MAXS][3][MAXR]; static int PR[MAXS];
static u16 Q[MAXS][3][MAXR]; static int QR[MAXS];
static void load(int k){ R=PR[k]; for(int f=0;f<3;f++) for(int r=0;r<R;r++) X[f][r]=P[k][f][r]; }
static void save(u16 D[MAXS][3][MAXR], int *DR, int k){ DR[k]=R; for(int f=0;f<3;f++) for(int r=0;r<R;r++) D[k][f][r]=X[f][r]; }
// only terms i and j changed, so only pairs touching them can newly reduce
static int touched_reducible(int a,int b){
  int xs[2]={a,b};
  for(int s=0;s<2;s++){ int x=xs[s];
    if(!X[0][x]||!X[1][x]||!X[2][x]) return 1;
    for(int t=0;t<R;t++){ if(t==x) continue; int ns=0;
      for(int f=0;f<3;f++) if(X[f][x]==X[f][t]) ns++;
      if(ns>=2) return 1; } }
  return 0;
}
static void flip_once(void){
  int f=rnd()%3; int i=rnd()%R; int cand[MAXR], nc=0;
  for(int t=0;t<R;t++) if(t!=i && X[f][t]==X[f][i]) cand[nc++]=t;
  if(!nc) return;
  int j=cand[rnd()%nc];
  int p=(f+1)%3, q=(f+2)%3;
  X[p][i]^=X[p][j]; X[q][j]^=X[q][i];
  if(touched_reducible(i,j)) reduce_all();
}
int main(int argc,char**argv){
  rs=strtoull(argv[2],0,10)*2654435761ULL+88172645463325252ULL;
  int S=atoi(argv[3]); long long ELL=atoll(argv[4]); int target=atoi(argv[5]); const char*out=argv[6];
  long long total=atoll(argv[7]); long long used=0;
  init_naive(); save(P,PR,0); int np=1; int r=R;
  if(!verify()){ fprintf(stderr,"naive fails\n"); return 2; }
  while(r>target && used<total){
    int nq=0; long long attempts=0;
    while(nq<S && used<total){
      int k=rnd()%np; load(k);
      long long w;
      for(w=0; w<ELL; w++){ flip_once(); used++; if(R<r){ break; } }
      if(R<r){ save(Q,QR,nq); nq++; }
      attempts++;
      if(attempts>(long long)S*50) break;   // pool stalled at this level
    }
    if(nq==0){ fprintf(stderr,"stalled at rank %d after %lld flips\n",r,used); break; }
    // adopt new pool
    memcpy(P,Q,sizeof(u16)*MAXS*3*MAXR); memcpy(PR,QR,sizeof(int)*MAXS); np=nq;
    r=0; for(int k=0;k<np;k++) if(r==0||PR[k]<r) r=PR[k];
    fprintf(stderr,"rank %d pool %d used %lld\n",r,np,used);
    if(r<=target){
      load(0); if(verify()){ char fn[256]; sprintf(fn,"%s_r%d_s%s.txt",out,R,argv[2]); dump(fn); fprintf(stderr,"WITNESS rank %d -> %s\n",R,fn); }
      else fprintf(stderr,"BUG verify\n");
      break;
    }
  }
  return 0;
}
