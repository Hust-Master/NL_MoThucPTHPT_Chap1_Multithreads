// without-lock.c
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <pthread.h>

#define INIT_BALANCE 50
#define NUM_TRANS 100

int balance = INIT_BALANCE;
int credits = 0;
int debits = 0;

unsigned int my_rand_r(unsigned int *seed) {
    *seed = (*seed * 1103515245 + 12345) & 0x7fffffff;
    return *seed;
}

void *transactions(void * args){
  int i, v;
  // seed per-thread to get different sequences
  unsigned int seed = (unsigned int)time(NULL) ^ (unsigned int)(uintptr_t)pthread_self();

  for(i = 0; i < NUM_TRANS; i++){
    v = my_rand_r(&seed) % NUM_TRANS; // random value

    if (my_rand_r(&seed) % 2) {
      // credit
      balance = balance + v;
      credits = credits + v;
    } else {
      // debit
      balance = balance - v;
      debits = debits + v;
    }
  }
  return NULL;
}

//Phiên bản ngân hàng không dùng lock (từ PDF). Dùng nhiều thread thay đổi balance, credits, debits — sẽ thấy sai lệch do race condition.
int main(int argc, char * argv[]){
  int n_threads, i;
  pthread_t * threads;

  if(argc < 2){
    fprintf(stderr, "ERROR: Require number of threads\n");
    exit(1);
  }

  n_threads = atoi(argv[1]);
  if(n_threads <= 0){
    fprintf(stderr, "ERROR: Invalid value for number of threads\n");
    exit(1);
  }

  threads = calloc(n_threads, sizeof(pthread_t));

  for(i = 0; i < n_threads; i++){
    pthread_create(&threads[i], NULL, transactions, NULL);
  }

  for(i = 0; i < n_threads; i++){
    pthread_join(threads[i], NULL);
  }

  printf("\tCredits:\t%d\n", credits);
  printf("\t Debits:\t%d\n\n", debits);
  printf("%d+%d-%d=   \t%d\n", INIT_BALANCE, credits, debits,
         INIT_BALANCE + credits - debits);
  printf("\t Balance:\t%d\n", balance);

  free(threads);
  return 0;
}
