/* Exact census of U5(n): unordered representations n=p1^5+...+p5^5,
   pi prime, p1<=...<=p5, for n<X (default X=10^13). */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
static int cmp(const void*a,const void*b){uint64_t x=*(uint64_t*)a,y=*(uint64_t*)b;return (x>y)-(x<y);}
int main(int argc,char**argv){
  uint64_t X = argc>1? strtoull(argv[1],0,10):10000000000000ULL;
  int lim=0; while((uint64_t)(lim+1)*(lim+1)*(lim+1)*(lim+1)*(lim+1)<X) lim++;
  char *comp=calloc(lim+1,1); uint64_t pw[512]; int np=0;
  for(int i=2;i<=lim;i++) if(!comp[i]){ uint64_t v=1; for(int e=0;e<5;e++)v*=i; pw[np++]=v;
    if((long long)i*i<=lim) for(int j=i*i;j<=lim;j+=i) comp[j]=1; }
  size_t cap=1<<20,n=0; uint64_t *a=malloc(cap*8);
  for(int i1=0;i1<np;i1++)for(int i2=i1;i2<np;i2++){uint64_t s2=pw[i1]+pw[i2]; if(s2+3*pw[i2]>=X)break;
   for(int i3=i2;i3<np;i3++){uint64_t s3=s2+pw[i3]; if(s3+2*pw[i3]>=X)break;
    for(int i4=i3;i4<np;i4++){uint64_t s4=s3+pw[i4]; if(s4+pw[i4]>=X)break;
     for(int i5=i4;i5<np;i5++){uint64_t s=s4+pw[i5]; if(s>=X)break;
       if(n==cap){cap*=2;a=realloc(a,cap*8); if(!a){perror("realloc");return 1;}}
       a[n++]=s; }}}}
  qsort(a,n,8,cmp);
  uint64_t hist[64]={0}; uint64_t least[64]; for(int i=0;i<64;i++)least[i]=UINT64_MAX;
  printf("X %llu\nprimes %d\ntuples %zu\n",(unsigned long long)X,np,n);
  for(size_t i=0;i<n;){size_t j=i; while(j<n&&a[j]==a[i])j++; uint64_t m=j-i;
    if(m<64)hist[m]++; for(uint64_t r=1;r<=m&&r<64;r++) if(a[i]<least[r])least[r]=a[i];
    if(m>=3) printf("multi %llu %llu\n",(unsigned long long)a[i],(unsigned long long)m);
    i=j;}
  for(int m=1;m<64;m++) if(hist[m]) printf("hist %d %llu\n",m,(unsigned long long)hist[m]);
  for(int r=1;r<64;r++) if(least[r]!=UINT64_MAX) printf("least %d %llu\n",r,(unsigned long long)least[r]);
  return 0;
}
