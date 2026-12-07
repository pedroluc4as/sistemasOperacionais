#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t sem_ping;
sem_t sem_pong;

void *thread_a(void *arg) {
    while (1) {
        // espera a vez do ping
        sem_wait(&sem_ping);
        printf("PING\n");
        // libera o pong
        sem_post(&sem_pong);
    }
    return NULL;
}

void *thread_b(void *arg) {
    while (1) {
        // espera a vez do pong
        sem_wait(&sem_pong);
        printf("PONG\n");
        sleep(1);
        // devolve a vez pro ping
        sem_post(&sem_ping);
    }
    return NULL;
}

int main() {
    pthread_t a, b;

    // ping começa com 1 (comeca primeiro), pong com 0 (fica esperando)
    sem_init(&sem_ping, 0, 1);
    sem_init(&sem_pong, 0, 0);

    pthread_create(&a, NULL, thread_a, NULL);
    pthread_create(&b, NULL, thread_b, NULL);

    // main espera as threads (nunca terminam, entao roda infinito)
    pthread_join(a, NULL);
    pthread_join(b, NULL);

    sem_destroy(&sem_ping);
    sem_destroy(&sem_pong);

    return 0;
}