#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
static int N; static int *ta,*tb,*tc; static int T,Tcap;
static int **inc; static int *incn,*inccap;
static long long rngs;
static unsigned long long rnd(void){rngs^=rngs<<13;rngs^=rngs>>7;rngs^=rngs<<17;return rngs;}
static double rndd(void){return (rnd()>>11)*(1.0/9007199254740992.0);}
static int gcd(int a,int b){while(b){int t=a%b;a=b;b=t;}return a;}
static void addtri(int a,int b,int c){
 if(T>=Tcap){Tcap=Tcap?Tcap*2:1024;ta=realloc(ta,Tcap*4);tb=realloc(tb,Tcap*4);tc=realloc(tc,Tcap*4);}
 ta[T]=a;tb[T]=b;tc[T]=c;T++;
}
int main(int argc,char**argv){
 N=atoi(argv[1]); long long iters=atoll(argv[2]); rngs=atoll(argv[3])*2654435761ULL+1;
 double pen=atof(argv[4]);
 for(int i=1;i<=N;i++)for(int j=i+1;j<=N;j++){
   int L=i/gcd(i,j)*j;
   for(int d=1;d*d<=L;d++)if(L%d==0){
     int ks[2]={d,L/d};
     for(int q=0;q<2;q++){int k=ks[q]; if(q&&ks[0]==ks[1])continue;
       if(k>j&&k<=N&&i/gcd(i,k)*k==L&&j/gcd(j,k)*k==L)addtri(i,j,k);}
   }
 }
 fprintf(stderr,"N=%d triangles=%d\n",N,T);
 inc=calloc(N+1,sizeof(int*));incn=calloc(N+1,4);inccap=calloc(N+1,4);
 for(int t=0;t<T;t++){int vs[3]={ta[t],tb[t],tc[t]};
   for(int q=0;q<3;q++){int v=vs[q];
     if(incn[v]>=inccap[v]){inccap[v]=inccap[v]?inccap[v]*2:16;inc[v]=realloc(inc[v],inccap[v]*4);}
     inc[v][incn[v]++]=t;}}
 char *x=malloc(N+1),*best=malloc(N+1);
 for(int i=1;i<=N;i++)x[i]=rndd()<0.72;
 if(argc>5){FILE*f=fopen(argv[5],"r");int v;int first=1;
   for(int i=1;i<=N;i++)x[i]=0;
   while(fscanf(f,"%d",&v)==1){if(first){first=0;continue;} if(v>=1&&v<=N)x[v]=1;}
   fclose(f); x[N]=1;}
 int sum=0,bad=0;
 for(int i=1;i<=N;i++)sum+=x[i];
 for(int t=0;t<T;t++)if(x[ta[t]]&&x[tb[t]]&&x[tc[t]])bad++;
 int bestvalid=-1;
 double T0=0.6,T1=0.01;
 for(long long it=0;it<iters;it++){
   double frac=fmod((double)it/iters*4.0,1.0); double temp=T0*pow(T1/T0,frac);
   int v=1+(rnd()%N);
   int dbad=0;
   for(int q=0;q<incn[v];q++){int t=inc[v][q];
     int others=x[ta[t]]+x[tb[t]]+x[tc[t]]-x[v];
     if(others==2)dbad+= x[v]?-1:1;}
   int dsum=x[v]?-1:1;
   double dscore=dsum-pen*dbad;
   if(dscore>=0||rndd()<exp(dscore/temp)){
     x[v]=!x[v];sum+=dsum;bad+=dbad;
     if(bad==0&&sum>bestvalid){bestvalid=sum;memcpy(best,x,N+1);
       fprintf(stderr,"it=%lld valid=%d\n",it,sum);}
   }
   if(it>0&&it%(iters/10)==0)fprintf(stderr,"it=%lld sum=%d bad=%d best=%d temp=%.3f\n",it,sum,bad,bestvalid,temp);
 }
 printf("%d\n",bestvalid);
 for(int i=1;i<=N;i++)if(best[i])printf("%d ",i);
 printf("\n");
 return 0;
}
