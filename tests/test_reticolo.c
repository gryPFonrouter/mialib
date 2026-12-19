/* Test del blocco MIALIB_RETICOLO. Compilare: gcc -std=c11 -Wall -Wextra -I../include test_reticolo.c -o test_reticolo -lm
   Attesi: random=72 ipercubo=125 ottaedro=6 powint(3,4)=81 i0=0 */
#define L 9
#define D 3
#define MIALIB_RETICOLO
#include <mialib/mialib.h>
#include <unistd.h>
/* prova di pr: stampa su file temporaneo (stdout rediretto, POSIX) e conta i simboli. Griglia L=9, D=3 */
static int conta(const char *t, const char *ago){ int n=0; for(const char *q=t; (q=strstr(q,ago)); q+=strlen(ago)) n++; return n; }
static void prova_pr(int (*Q)[3], int tutto, int *n_o, int *n_punti, int *n_tre, int *n_j){
  static char buf[1<<20]; fflush(stdout); int sv=dup(1); FILE *f=tmpfile(); dup2(fileno(f),1);
  int c[D]; if(tutto>=0) pr(Q,D,c,tutto); else pr(Q,D,c);
  fflush(stdout); dup2(sv,1); close(sv); rewind(f); size_t n=fread(buf,1,sizeof buf-1,f); buf[n]=0; fclose(f);
  *n_o=conta(buf," o "); *n_punti=conta(buf," . "); *n_tre=conta(buf," (1 0 0) ")+conta(buf," (1 7 0) ")+conta(buf," (0 0 5) "); *n_j=conta(buf,"#j=");
}
int main(void){
  int N=powint(L,D); int (*Q)[3]=calloc(N,sizeof *Q); int a[4]={1,2,3,4}; i0(a,4);
  srand48(1); init_grid(Q,0); int n0=0; for(int i=0;i<N;i++) n0+=Q[i][0];
  init_grid(Q,7,2); int n7=0; for(int i=0;i<N;i++) n7+=Q[i][0];
  init_grid(Q,8); int n8=0; for(int i=0;i<N;i++) n8+=Q[i][0];
  printf("random=%d ipercubo=%d ottaedro=%d powint(3,4)=%d i0=%d\n",n0,n7,n8,powint(3,4),a[0]+a[1]+a[2]+a[3]); 
  /* pr: tre celle occupate (1,0,0) (1,7,0) (0,0,5) su 729; "#j=" compare 9 + 81 volte (livelli d=3 e d=2) */
  memset(Q,0,N*sizeof *Q); Q[0][0]=1; Q[100][0]=1; Q[100][1]=7; Q[500][2]=5;
  int o,pt,tre,j; int ok=1;
  prova_pr(Q,-1,&o,&pt,&tre,&j); ok&= (o==2 && pt==727 && tre==0 && j==90);   /* pr(Q,D,c): solo o e . */
  prova_pr(Q,0,&o,&pt,&tre,&j);  ok&= (o==2 && pt==727 && tre==0 && j==90);   /* pr(Q,D,c,0) uguale */
  prova_pr(Q,1,&o,&pt,&tre,&j);  ok&= (o==0 && pt==0 && tre==3 && j==90);     /* pr(Q,D,c,1): Q[q][0..2] */
  printf("pr: %s\n", ok?"OK (3 forme)":"ERRORE");
  free(Q); return ok?0:1;}
