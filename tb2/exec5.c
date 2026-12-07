#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define N 4

int chegadas = 0;      // quantas threads ja chegaram na barreira
sem_t mutex;           // protege a variavel chegadas
sem_t barreira;        // onde as threads esperam ate todas chegarem

void *tarefa(void *arg) {
    int id = *(int *)arg;

    // Parte A com tempo aleatorio
    sleep(rand() % 4 + 1);
    printf("Thread %d: Processando Parte A...\n", id);

    // entra na regiao critica pra contar a chegada
    sem_wait(&mutex);
    chegadas++;
    if (chegadas == N) {
        // a ultima thread a chegar libera todas as outras (N-1 que estao esperando)
        int i;
        for (i = 0; i < N - 1; i++) {
            sem_post(&barreira);
        }
        sem_post(&mutex);
    } else {
        // ainda faltam threads: solta o mutex e espera na barreira
        sem_post(&mutex);
        sem_wait(&barreira);
    }

    // so chega aqui depois que todas terminaram a Parte A
    printf("Thread %d: Processando Parte B...\n", id);

    return NULL;
}

int main() {
    pthread_t threads[N];
    int ids[N];
    int i;

    srand(time(NULL));

    // mutex comeca em 1 (livre), barreira comeca em 0 (todo mundo bloqueia)
    sem_init(&mutex, 0, 1);
    sem_init(&barreira, 0, 0);

    for (i = 0; i < N; i++) {
        ids[i] = i + 1;
        pthread_create(&threads[i], NULL, tarefa, &ids[i]);
    }

    // espera todas as threads terminarem
    for (i = 0; i < N; i++) {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&mutex);
    sem_destroy(&barreira);

    return 0;
}