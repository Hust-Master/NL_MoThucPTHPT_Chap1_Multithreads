// naive-lock.c
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <pthread.h>

int lock_var = 0; // 0 unlocked, 1 locked
int shared = 0;

void *incrementer(void * args){
  int i;
  for(i = 0; i < 100; i++){
    // spin until unlocked
    while (__sync_lock_test_and_set(&lock_var, 1)) {
      // busy-wait; __sync_lock_test_and_set atomically sets lock_var to 1 and returns old value
      // if it was 1, keep spinning
    }

    // CRITICAL SECTION
    shared++;

    // release lock
    __sync_lock_release(&lock_var); // atomic release (sets to 0)
  }
  return NULL;
}

// Ví dụ naive spin-lock (biến int làm lock). Dùng spin-wait (while(lock>0);) 
// — dễ gặp busy-wait và không an toàn tuyệt đối trên hệ nhiều lõi nếu không atomic; ở đây đơn giản mô phỏng.
int main(int argc, char * argv[]){
  pthread_t * threads;
  int n, i;

  if(argc < 2){
    fprintf(stderr, "ERROR: Invalid number of threads\n");
    exit(1);
  }

  if((n = atoi(argv[1])) <= 0){
    fprintf(stderr, "ERROR: Invalid number of threads\n");
    exit(1);
  }

  threads = calloc(n, sizeof(pthread_t));

  for(i = 0; i < n; i++){
    pthread_create(&threads[i], NULL, incrementer, NULL);
  }

  for(i = 0; i < n; i++){
    pthread_join(threads[i], NULL);
  }

  printf("Shared: %d\n", shared);
  printf("Expect: %d\n", n * 100);

  free(threads);
  return 0;
}
