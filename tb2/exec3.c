#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define NUM_CARROS 8
#define NUM_VAGAS 3

sem_t vagas;

void *carro(void *arg) {
    int id = *(int *)arg;

    printf("Carro %d esperando vaga\n", id);

    // espera liberar uma vaga
    sem_wait(&vagas);

    printf("Carro %d estacionou\n", id);
    sleep(rand() % 3 + 1);

    printf("Carro %d saindo\n", id);
    sem_post(&vagas);

    return NULL;
}

int main() {
    pthread_t threads[NUM_CARROS];
    int ids[NUM_CARROS];
    int i;

    srand(time(NULL));

    // semaforo comecando com 3 vagas
    sem_init(&vagas, 0, NUM_VAGAS);

    for (i = 0; i < NUM_CARROS; i++) {
        ids[i] = i + 1;
        pthread_create(&threads[i], NULL, carro, &ids[i]);
    }

    for (i = 0; i < NUM_CARROS; i++) {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&vagas);

    return 0;
}