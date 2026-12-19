/* Test del blocco MIALIB_RETICOLO. Compilare: gcc -std=c11 -Wall -Wextra -I../include test_reticolo.c -o test_reticolo -lm
   Attesi: random=72 ipercubo=125 ottaedro=6 powint(3,4)=81 i0=0 */
#define L 9
#define D 3
#define MIALIB_RETICOLO
#include <mialib/mialib.h>
#include <unistd.h>
/* prova di pr: cattura stdout (o stderr, fd=2) in un file temporaneo (POSIX) e conta i simboli. Griglia L=9, D=3 */
static char buf[1<<20];
#define CATTURA(fd, ...) do{ fflush(stdout); fflush(stderr); int sv=dup(fd); FILE *f=tmpfile(); dup2(fileno(f),fd); \
  __VA_ARGS__; fflush(stdout); fflush(stderr); dup2(sv,fd); close(sv); rewind(f); \
  size_t n=fread(buf,1,sizeof buf-1,f); buf[n]=0; fclose(f); }while(0)
static int conta(const char *t, const char *ago){ int n=0; for(const char *q=t; (q=strstr(q,ago)); q+=strlen(ago)) n++; return n; }
/* stessa prova con una griglia a UNA colonna (Q[][1]) e una a quattro (Q[][4]) */
static int prova_colonne(int N){
  int ok=1;
  int (*Q1)[1]=calloc(N,sizeof *Q1); int (*Q4)[4]=calloc(N,sizeof *Q4);
  Q1[0][0]=1; Q1[100][0]=1; Q4[0][0]=1; Q4[100][0]=1; Q4[500][1]=9; Q4[501][3]=9;
  int c[D];
  CATTURA(1, pr(Q1,D,c); pr(Q4,D,c));                                  /* v=-1: o e . */
  ok&=(conta(buf," o ")==4 && conta(buf," . ")==2*727);
  CATTURA(1, pr(Q1,D,c,0); pr(Q4,D,c,0));                              /* v=0: Q[q][0] */
  ok&=(conta(buf," 1 ")==4 && conta(buf," 0 ")==2*727);
  CATTURA(1, pr(Q4,D,c,3));                                            /* v=3: ultima colonna di Q[][4] */
  ok&=(conta(buf," 9 ")==1 && conta(buf," 0 ")==728);
  CATTURA(2, pr(Q1,D,c,1));                                            /* v=1 su Q[][1]: errore su stderr, niente su stdout */
  ok&=(conta(buf,"fuori dalle colonne")==1);
  free(Q1); free(Q4); return ok;
}
int main(void){
  int N=powint(L,D); int (*Q)[3]=calloc(N,sizeof *Q); int a[4]={1,2,3,4}; i0(a,4);
  srand48(1); init_grid(Q,0); int n0=0; for(int i=0;i<N;i++) n0+=Q[i][0];
  init_grid(Q,7,2); int n7=0; for(int i=0;i<N;i++) n7+=Q[i][0];
  init_grid(Q,8); int n8=0; for(int i=0;i<N;i++) n8+=Q[i][0];
  printf("random=%d ipercubo=%d ottaedro=%d powint(3,4)=%d i0=%d\n",n0,n7,n8,powint(3,4),a[0]+a[1]+a[2]+a[3]); 
  /* pr: due celle occupate (colonna 0) su 729; Q[q][1]=7 in una cella, Q[q][2]=5 in un'altra; "#j=" compare 9 + 81 volte */
  memset(Q,0,N*sizeof *Q); Q[0][0]=1; Q[100][0]=1; Q[100][1]=7; Q[500][2]=5;
  int c[D]; int ok=1;
  CATTURA(1, pr(Q,D,c));                                               /* 3 argomenti: o e . */
  ok&=(conta(buf," o ")==2 && conta(buf," . ")==727 && conta(buf,"#j=")==90);
  CATTURA(1, pr(Q,D,c,-1));                                            /* v=-1: uguale */
  ok&=(conta(buf," o ")==2 && conta(buf," . ")==727 && conta(buf,"#j=")==90);
  CATTURA(1, pr(Q,D,c,0));                                             /* v=0: Q[q][0] */
  ok&=(conta(buf," o ")==0 && conta(buf," 1 ")==2 && conta(buf," 0 ")==727);
  CATTURA(1, pr(Q,D,c,1));                                             /* v=1: Q[q][1] */
  ok&=(conta(buf," 7 ")==1 && conta(buf," 0 ")==728 && conta(buf," 1 ")==0);
  CATTURA(1, pr(Q,D,c,2));                                             /* v=2: Q[q][2] */
  ok&=(conta(buf," 5 ")==1 && conta(buf," 0 ")==728 && conta(buf," 1 ")==0);
  CATTURA(1, pr(Q,D,c,3));                                             /* v=3: fuori da Q[][3], niente su stdout */
  ok&=(strlen(buf)==0);
  printf("pr: %s\n", ok?"OK (v=-1,0,1,2 e v fuori colonne)":"ERRORE");
  int ok2=prova_colonne(N);
  printf("pr con Q[][1] e Q[][4]: %s\n", ok2?"OK":"ERRORE");
  free(Q); return (ok&&ok2)?0:1;}
