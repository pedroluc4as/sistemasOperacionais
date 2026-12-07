#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

int buffer[5];
int entrada = 0; // proximo indice para escrever
int saida = 0;   // proximo indice para ler

sem_t mutex; // protege os indices do vetor
sem_t empty; // conta espacos vazios (comeca em 5)
sem_t full;  // conta itens prontos para ler (comeca em 0)

void *produtor(void *arg) {
    int id = *(int *)arg;
    int numero;
    while (1) {
        numero = rand() % 100;
        // espera ter espaco vazio e depois pega o mutex
        sem_wait(&empty);
        sem_wait(&mutex);
        buffer[entrada] = numero;
        printf("Produtor %d colocou: %d na posicao %d\n", id, numero, entrada);
        // avanca o indice de forma circular
        entrada = (entrada + 1) % 5;
        sem_post(&mutex);
        // avisa que tem item novo
        sem_post(&full);
        // produtor 1 e mais rapido que o 2
        sleep(id);
    }
    return NULL;
}

void *consumidor(void *arg) {
    int id = *(int *)arg;
    int valor;
    while (1) {
        // espera ter item pronto e depois pega o mutex
        sem_wait(&full);
        sem_wait(&mutex);
        valor = buffer[saida];
        printf("Consumidor %d pegou: %d da posicao %d\n", id, valor, saida);
        // avanca o indice de forma circular
        saida = (saida + 1) % 5;
        sem_post(&mutex);
        // avisa que liberou um espaco
        sem_post(&empty);
        // consumidor 1 e mais rapido que o 2
        sleep(id + 1);
    }
    return NULL;
}

int main() {
    pthread_t t_produtor[2], t_consumidor[2];
    int id[2] = {1, 2};
    int i;

    srand(time(NULL));

    // mutex comeca em 1, empty em 5 (todos vazios) e full em 0
    sem_init(&mutex, 0, 1);
    sem_init(&empty, 0, 5);
    sem_init(&full, 0, 0);

    for (i = 0; i < 2; i++) {
        pthread_create(&t_produtor[i], NULL, produtor, &id[i]);
        pthread_create(&t_consumidor[i], NULL, consumidor, &id[i]);
    }

    // main espera as threads (como o loop e infinito, nunca termina sozinho)
    for (i = 0; i < 2; i++) {
        pthread_join(t_produtor[i], NULL);
        pthread_join(t_consumidor[i], NULL);
    }

    sem_destroy(&mutex);
    sem_destroy(&empty);
    sem_destroy(&full);

    return 0;
}