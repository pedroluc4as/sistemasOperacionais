#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define N 5

sem_t garfos[N];

void *filosofo(void *arg) {
    int id = *(int *)arg;
    int esquerda = id;
    int direita = (id + 1) % N;
    int primeiro, segundo;
    int i;

    // id par pega esquerda primeiro, id impar pega direita primeiro
    // assim nao existe ciclo de espera e nao ocorre deadlock
    if (id % 2 == 0) {
        primeiro = esquerda;
        segundo = direita;
    } else {
        primeiro = direita;
        segundo = esquerda;
    }

    for (i = 0; i < 3; i++) {
        printf("filosofo %d esta pensando\n", id);
        sleep(1);

        sem_wait(&garfos[primeiro]);
        printf("filosofo %d pegou o garfo %d\n", id, primeiro);
        sem_wait(&garfos[segundo]);
        printf("filosofo %d pegou o garfo %d\n", id, segundo);

        printf("filosofo %d esta comendo\n", id);
        sleep(1);

        // solta os dois garfos
        sem_post(&garfos[primeiro]);
        sem_post(&garfos[segundo]);
        printf("filosofo %d soltou os garfos %d e %d\n", id, primeiro, segundo);
    }

    return NULL;
}

int main() {
    pthread_t threads[N];
    int ids[N];
    int i;

    // cada garfo comeca com valor 1 (livre)
    for (i = 0; i < N; i++) {
        sem_init(&garfos[i], 0, 1);
    }

    for (i = 0; i < N; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, filosofo, &ids[i]);
    }

    // espera todas as threads terminarem
    for (i = 0; i < N; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < N; i++) {
        sem_destroy(&garfos[i]);
    }

    return 0;
}