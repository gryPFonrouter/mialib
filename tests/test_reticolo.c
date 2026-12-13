/* Test del blocco MIALIB_RETICOLO. Compilare: gcc -std=c11 -Wall -Wextra -I../include test_reticolo.c -o test_reticolo -lm
   Attesi: random=72 ipercubo=125 ottaedro=6 powint(3,4)=81 i0=0 */
#define L 9
#define D 3
#define MIALIB_RETICOLO
#include <mialib/mialib.h>
int main(void){
  int N=powint(L,D); int (*Q)[3]=calloc(N,sizeof *Q); int a[4]={1,2,3,4}; i0(a,4);
  srand48(1); init_grid(Q,0); int n0=0; for(int i=0;i<N;i++) n0+=Q[i][0];
  init_grid(Q,7,2); int n7=0; for(int i=0;i<N;i++) n7+=Q[i][0];
  init_grid(Q,8); int n8=0; for(int i=0;i<N;i++) n8+=Q[i][0];
  printf("random=%d ipercubo=%d ottaedro=%d powint(3,4)=%d i0=%d\n",n0,n7,n8,powint(3,4),a[0]+a[1]+a[2]+a[3]); free(Q); return 0;}
