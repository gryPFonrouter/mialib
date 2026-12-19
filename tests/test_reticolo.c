/* Test del blocco MIALIB_RETICOLO. Compilare: gcc -std=c11 -Wall -Wextra -I../include test_reticolo.c -o test_reticolo -lm
   Attesi: random=72 ipercubo=125 ottaedro=6 powint(3,4)=81 i0=0 */
#define L 9
#define D 3
#define MIALIB_RETICOLO
#include <mialib/mialib.h>
#include <unistd.h>
/* prova di pr: stampa su file temporaneo (stdout rediretto, POSIX) e conta i simboli. Griglia L=9, D=3 */
static int conta(const char *t, const char *ago){ int n=0; for(const char *q=t; (q=strstr(q,ago)); q+=strlen(ago)) n++; return n; }
static void prova_pr(int (*Q)[3], int v, int *n_o, int *n_punti, int *n_1, int *n_j){
  static char buf[1<<20]; fflush(stdout); int sv=dup(1); FILE *f=tmpfile(); dup2(fileno(f),1);
  int c[D]; if(v>=0) pr(Q,D,c,v); else pr(Q,D,c);
  fflush(stdout); dup2(sv,1); close(sv); rewind(f); size_t n=fread(buf,1,sizeof buf-1,f); buf[n]=0; fclose(f);
  *n_o=conta(buf," o "); *n_punti=conta(buf," . "); *n_1=conta(buf," 1 ")+10000*conta(buf," 0 "); *n_j=conta(buf,"#j=");
}
/* stessa prova con una griglia a UNA colonna (Q[][1]) e una a quattro (Q[][4]) */
static int prova_colonne(int N){
  static char buf[1<<20]; int ok=1;
  int (*Q1)[1]=calloc(N,sizeof *Q1); int (*Q4)[4]=calloc(N,sizeof *Q4);
  Q1[0][0]=1; Q1[100][0]=1; Q4[0][0]=1; Q4[100][0]=1; Q4[500][1]=9; Q4[501][3]=9;
  for(int k=0;k<2;k++){
    fflush(stdout); int sv=dup(1); FILE *f=tmpfile(); dup2(fileno(f),1);
    int c[D]; if(k==0){ pr(Q1,D,c); pr(Q4,D,c); } else { pr(Q1,D,c,1); pr(Q4,D,c,1); }
    fflush(stdout); dup2(sv,1); close(sv); rewind(f); size_t n=fread(buf,1,sizeof buf-1,f); buf[n]=0; fclose(f);
    if(k==0) ok&=(conta(buf," o ")==4 && conta(buf," . ")==2*727);
    else     ok&=(conta(buf," 1 ")==4 && conta(buf," 0 ")==2*727);
  }
  free(Q1); free(Q4); return ok;
}
int main(void){
  int N=powint(L,D); int (*Q)[3]=calloc(N,sizeof *Q); int a[4]={1,2,3,4}; i0(a,4);
  srand48(1); init_grid(Q,0); int n0=0; for(int i=0;i<N;i++) n0+=Q[i][0];
  init_grid(Q,7,2); int n7=0; for(int i=0;i<N;i++) n7+=Q[i][0];
  init_grid(Q,8); int n8=0; for(int i=0;i<N;i++) n8+=Q[i][0];
  printf("random=%d ipercubo=%d ottaedro=%d powint(3,4)=%d i0=%d\n",n0,n7,n8,powint(3,4),a[0]+a[1]+a[2]+a[3]); 
  /* pr: due celle occupate (colonna 0) su 729; Q[][1] e Q[][2] non contano; "#j=" compare 9 + 81 volte (livelli d=3 e d=2) */
  memset(Q,0,N*sizeof *Q); Q[0][0]=1; Q[100][0]=1; Q[100][1]=7; Q[500][2]=5;
  int o,pt,uno,j; int ok=1;
  prova_pr(Q,-1,&o,&pt,&uno,&j); ok&= (o==2 && pt==727 && uno==0 && j==90);        /* pr(Q,D,c): solo o e . */
  prova_pr(Q,0,&o,&pt,&uno,&j);  ok&= (o==2 && pt==727 && uno==0 && j==90);        /* pr(Q,D,c,0) uguale */
  prova_pr(Q,1,&o,&pt,&uno,&j);  ok&= (o==0 && pt==0 && uno==2+10000*727 && j==90); /* pr(Q,D,c,1): valori Q[q][0] */
  printf("pr: %s\n", ok?"OK (3 forme)":"ERRORE");
  int ok2=prova_colonne(N);
  printf("pr con Q[][1] e Q[][4]: %s\n", ok2?"OK":"ERRORE");
  free(Q); return (ok&&ok2)?0:1;}
