/* Second implementation: for each pair (a,b) in the witness, L=lcm(a,b);
   a bad triple needs c in witness, c>b, c|L, lcm(a,c)=lcm(b,c)=L.
   Usage: ./verify2 witnesses/witN.txt ; exit 0 iff no bad triple.
   Also self-tests on {2,3,6} (must detect) before checking the file. */
#include <stdio.h>
#include <stdlib.h>
static int gcd(int a,int b){while(b){int t=a%b;a=b;b=t;}return a;}
static int lcm(int a,int b){return a/gcd(a,b)*b;}
static int count_bad(int*s,int n){
  int bad=0;
  for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){
    int L=lcm(s[i],s[j]);
    for(int k=j+1;k<n;k++){
      int c=s[k]; if(c>L)break;
      if(L%c==0&&lcm(s[i],c)==L&&lcm(s[j],c)==L)bad++;
    }
  }
  return bad;
}
int main(int argc,char**argv){
  int ctrl[3]={2,3,6};
  if(count_bad(ctrl,3)!=1){printf("CONTROL FAIL\n");return 2;}
  FILE*f=fopen(argv[1],"r"); if(!f)return 2;
  int k; if(fscanf(f,"%d",&k)!=1)return 2;
  int*s=malloc(k*sizeof(int)); int n=0,v;
  while(fscanf(f,"%d",&v)==1)s[n++]=v;
  fclose(f);
  int bad=count_bad(s,n);
  printf("%s: %d elements, %d bad triples\n",argv[1],n,bad);
  return (bad==0&&n==k)?0:1;
}
