// fine-locking-bank.c
// Dùng 3 mutex: cho balance, credits, debits tương ứng. Giảm tranh chấp nếu các biến được cập nhật độc lập.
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

pthread_mutex_t b_lock, c_lock, d_lock;

unsigned int my_rand_r(unsigned int *seed) {
    *seed = (*seed * 1103515245 + 12345) & 0x7fffffff;
    return *seed;
}

void *transactions(void * args){
  int i, v;
  unsigned int seed = (unsigned int)time(NULL) ^ (unsigned int)(uintptr_t)pthread_self();

  for(i = 0; i < NUM_TRANS; i++){
    v = my_rand_r(&seed) % NUM_TRANS;
    if (my_rand_r(&seed) % 2) {
      // credit
      pthread_mutex_lock(&b_lock);
      balance = balance + v;
      pthread_mutex_unlock(&b_lock);

      pthread_mutex_lock(&c_lock);
      credits = credits + v;
      pthread_mutex_unlock(&c_lock);
    } else {
      // debit
      pthread_mutex_lock(&b_lock);
      balance = balance - v;
      pthread_mutex_unlock(&b_lock);

      pthread_mutex_lock(&d_lock);
      debits = debits + v;
      pthread_mutex_unlock(&d_lock);
    }
  }
  return NULL;
}

int main(int argc, char * argv[]){
  // Start time measurement
  struct timespec start, end;
  clock_gettime(CLOCK_MONOTONIC, &start);
  
  int n_threads, i;
  pthread_t * threads;

  if(argc < 2){
    fprintf(stderr, "ERROR: Require number of threads\n");
    exit(1);
  }

  n_threads = atoi(argv[1]);
  if(n_threads <= 0){
    fprintf(stderr, "ERROR: Invalid number of threads\n");
    exit(1);
  }

  threads = calloc(n_threads, sizeof(pthread_t));

  pthread_mutex_init(&b_lock, NULL);
  pthread_mutex_init(&c_lock, NULL);
  pthread_mutex_init(&d_lock, NULL);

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

  pthread_mutex_destroy(&b_lock);
  pthread_mutex_destroy(&c_lock);
  pthread_mutex_destroy(&d_lock);
  free(threads);
  
  // End time measurement
  clock_gettime(CLOCK_MONOTONIC, &end);
  double elapsed = (end.tv_sec - start.tv_sec) + 
                 (end.tv_nsec - start.tv_nsec) / 1e9;
  printf("Total time: %.6f seconds\n", elapsed);
  return 0;
}
