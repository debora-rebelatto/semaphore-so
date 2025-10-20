#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#define LIMITE 15

sem_t semaphores[3];
int globalCounter = 0;

void* funcao_thread(void* arg) {
  int id = *(int*)arg;

  while(globalCounter < LIMITE) {
    sem_wait(&semaphores[id]);

    if(globalCounter < LIMITE) {
      globalCounter++;
      printf("Thread %d: global = %d\n", id, globalCounter);
    }

    int proxima = (id + 1) % 3;  // 0→1, 1→2, 2→0
    sem_post(&semaphores[proxima]);
  }
}

int main() {
  pthread_t threads[3];
  int tIds[] = {0, 1, 2};

  sem_init(&semaphores[0], 0, 1);
  sem_init(&semaphores[1], 0, 0);
  sem_init(&semaphores[2], 0, 0);

  for (int i = 0; i < 3; i++){
    pthread_create(&threads[i], NULL, funcao_thread, &tIds[i]);
  }

  for (int i = 0; i < 3; i++){
    pthread_join(threads[i], NULL);
  }


  for(int i = 0; i < 3; i++) {
    sem_destroy(&semaphores[i]);
}
  return 0;
}