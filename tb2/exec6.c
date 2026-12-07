#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

int buffer;

sem_t empty; // 1 = buffer vazio, produtor pode escrever
sem_t full;  // 1 = buffer cheio, consumidor pode ler

void *produtor(void *arg) {
    int i;
    for (i = 0; i <= 10; i++) {
        // espera o buffer estar vazio antes de escrever
        sem_wait(&empty);
        buffer = i;
        printf("Produtor colocou: %d\n", i);
        // avisa o consumidor que tem numero novo
        sem_post(&full);
        sleep(1);
    }
    return NULL;
}

void *consumidor(void *arg) {
    int i;
    int valor;
    for (i = 0; i <= 10; i++) {
        // espera o buffer estar cheio antes de ler
        sem_wait(&full);
        valor = buffer;
        printf("Consumidor pegou: %d\n", valor);
        // avisa o produtor que o buffer esta livre de novo
        sem_post(&empty);
    }
    return NULL;
}

int main() {
    pthread_t t_produtor, t_consumidor;

    // empty comeca em 1 (buffer vazio) e full em 0 (nada para ler)
    sem_init(&empty, 0, 1);
    sem_init(&full, 0, 0);

    pthread_create(&t_produtor, NULL, produtor, NULL);
    pthread_create(&t_consumidor, NULL, consumidor, NULL);

    // main espera as duas threads terminarem
    pthread_join(t_produtor, NULL);
    pthread_join(t_consumidor, NULL);

    sem_destroy(&empty);
    sem_destroy(&full);

    return 0;
}