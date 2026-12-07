#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

int contador = 0;
sem_t mutex;

// cada thread soma 1 milhao de vezes usando semaforo
void *soma(void *arg) {
    int i;
    for (i = 0; i < 1000000; i++) {
        sem_wait(&mutex);   // trava para so uma thread mexer na variavel
        contador++;
        sem_post(&mutex);   // libera para a outra thread
    }
    return NULL;
}

int main() {
    pthread_t t1, t2;

    // inicia o semaforo binario com valor 1 (0 = compartilhado entre threads)
    sem_init(&mutex, 0, 1);

    // cria as 2 threads que mexem na mesma variavel
    pthread_create(&t1, NULL, soma, NULL);
    pthread_create(&t2, NULL, soma, NULL);

    // main espera as duas terminarem antes de imprimir
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    sem_destroy(&mutex);

    printf("Valor final do contador: %d\n", contador);
    return 0;
}