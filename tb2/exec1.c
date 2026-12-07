#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

int contador = 0;

// cada thread soma 1m de vezes, sem nenhuma protecao
void *soma(void *arg) {
    int i;
    for (i = 0; i < 1000000; i++) {
        contador++;
    }
    return NULL;
}

int main() {
    pthread_t t1, t2;

    // cria as 2 threads que mexem na mesma variável
    pthread_create(&t1, NULL, soma, NULL);
    pthread_create(&t2, NULL, soma, NULL);

    // main espera as duas terminarem antes de imprimir
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("Valor final do contador: %d\n", contador);
    printf("Valor esperado: 2000000\n");

    return 0;
}

/*resposta da pergunta:*/
/*o valor final nao foi 2.000.000 (ficou menor). isso acontece por causa da condicao de
corrida race condition: como o incremento contador++ nao e uma operacao atomica,
as duas thrads leem, somam e gravam o mesmo valor ao mesmo tempo, fazendo que
varios incrementos sejam sobrescritos e perdidos.*/