#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int N,mode,best,bestA[128],A[128],cnt[512],used=0; static long long nodes=0;
// mode0 sum a<=b counts<=2 ; mode1 diff positive counts<=2
int tryadd(int x,int sz,int *vals,int *nv){
 int t=0;
 if(mode==0){ for(int i=0;i<sz;i++) vals[t++]=A[i]+x; vals[t++]=2*x; }
 else { for(int i=0;i<sz;i++) vals[t++]=x-A[i]; }
 // check counts incl duplicates within vals
 for(int i=0;i<t;i++){int c=cnt[vals[i]]; for(int j=0;j<i;j++) if(vals[j]==vals[i]) c++; if(c>=2) return 0;}
 *nv=t; return 1;
}
void rec(int k,int sz){
 nodes++;
 if(sz>best){best=sz; memcpy(bestA,A,sizeof(int)*sz); printf("  new best %d:",best); for(int i=0;i<sz;i++)printf(" %d",A[i]); printf(" nodes=%lld\n",nodes); fflush(stdout);}
 if(k>N) return;
 if(sz+(N-k+1)<=best) return;
 {int cap=(mode==0?2*(2*N-1):2*(N-1))-used; int t=0;
  while(1){int nt=t+1; int need=(mode==0? nt*sz+nt*(nt+1)/2 : nt*sz+nt*(nt-1)/2); if(need>cap)break; t=nt;}
  if(sz+t<=best) return;}
 int vals[128],nv;
 if(tryadd(k,sz,vals,&nv)){ for(int i=0;i<nv;i++)cnt[vals[i]]++; used+=nv; A[sz]=k; rec(k+1,sz+1); used-=nv; for(int i=0;i<nv;i++)cnt[vals[i]]--; }
 rec(k+1,sz);
}
int main(int argc,char**argv){N=atoi(argv[1]);mode=atoi(argv[2]);best=atoi(argv[3]); if(mode==1){A[0]=1; rec(2,1);} else rec(1,0);printf("N=%d mode=%d best=%d nodes=%lld set:",N,mode,best,nodes);for(int i=0;i<best;i++)printf(" %d",bestA[i]);printf("\n");}
