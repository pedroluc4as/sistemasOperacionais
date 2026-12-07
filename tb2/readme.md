# 🧵 Trabalho 2 — Threads e Semáforos em C (POSIX)

![Linguagem](https://img.shields.io/badge/Linguagem-C-blue?style=flat-square)
![API](https://img.shields.io/badge/API-pthreads%20%26%20semaphore.h-orange?style=flat-square)
![Deadlocks](https://img.shields.io/badge/Deadlocks-0%20(confia)-brightgreen?style=flat-square)
![Sanidade Mental](https://img.shields.io/badge/Sanidade%20Mental-Segmentation%20Fault-red?style=flat-square)

> *"Eu tinha um problema. Resolvi usar threads. Agora problemas dois tenho eu."*

---

## 📋 Informações Acadêmicas

* **Instituição:** Instituto Federal de Mato Grosso do Sul (IFMS) — Campus Três Lagoas
* **Curso:** Bacharelado em Engenharia de Computação
* **Disciplina:** Sistemas Operacionais (2º Bimestre)
* **Professor:** Vladimir Píccolo Barcelos
* **Acadêmico:** Pedro Lucas Lima Sperandio

---

## 🎯 Sobre o Projeto

Implementação prática dos **8 exercícios de programação concorrente** em linguagem C para ambiente Linux, utilizando `<pthread.h>` e `<semaphore.h>`. 

O objetivo é entender na prática por que deixar duas threads mexerem na mesma variável sem semáforo dá mais errado que código sem backup, e como resolver problemas clássicos de sincronização (Exclusão Mútua, Sinalização, Barreira, Produtor-Consumidor e Jantar dos Filósofos) sem travar o sistema operacional inteiro em *deadlock*.

---

## 📂 Estrutura dos Exercícios

| Arquivo | Problema Clássico | O que faz na prática (e o drama envolvido) |
| :--- | :--- | :--- |
| **`exec1.c`** | **Provocando o Caos** *(Race Condition)* | Duas threads incrementam `contador++` 1.000.000 de vezes cada sem nenhuma proteção. **Expectativa:** `2.000.000`. **Realidade:** um número aleatório menor a cada execução porque `contador++` não é atômico e as threads sobrescrevem o trabalho uma da outra. *(Inclui a resposta teórica comentada no fim do arquivo).* |
| **`exec2.c`** | **Consertando o Caos** *(Mutex / Semáforo Binário)* | Mesmo código do `exec1.c`, mas agora com `sem_t mutex` inicializado em `1` cercando a região crítica (`sem_wait` / `sem_post`). A paz foi restaurada e o resultado crava `2.000.000` toda vez. |
| **`exec3.c`** | **O Estacionamento** *(Semáforo Contador)* | Simula 8 carros disputando 3 vagas (`sem_init(&vagas, 0, 3)`). Parecido com o estacionamento do campus em horário de pico, mas respeitando a fila sem ninguém trancar o carro do colega. |
| **`exec4.c`** | **Ping-Pong Rigoroso** *(Sinalização)* | Duas threads (`A` e `B`) alternam `PING` e `PONG` em loop infinito usando dois semáforos (`sem_ping = 1` e `sem_pong = 0`). Mais sincronizado que dupla olímpica de tênis de mesa. |
| **`exec5.c`** | **A Barreira** *(Ponto de Sincronização)* | 4 threads executam a **Parte A** em tempos aleatórios (`sleep`), mas ninguém começa a **Parte B** até que a última atrasada chegue (`chegadas == 4`). A fiel representação de trabalho em grupo na faculdade. |
| **`exec6.c`** | **Produtor-Consumidor** *(Buffer Unitário)* | 1 Produtor gera números de `0` a `10` em uma variável `int buffer` e 1 Consumidor lê, coordenados por `empty` (`1`) e `full` (`0`). Zero sobrescrita e zero leitura de lixo de memória. |
| **`exec7.c`** | **Produtor-Consumidor** *(Buffer Circular)* | Expansão para um vetor `buffer[5]` com aritmética modular (`% 5`), 2 Produtores e 2 Consumidores em loop infinito com velocidades diferentes, protegidos por `mutex`, `empty` (`5`) e `full` (`0`). |
| **`exec8.c`** | **Jantar dos Filósofos** *(Prevenção de Deadlock)* | 5 filósofos e 5 garfos (`sem_t garfos[5]`). Filósofos de ID par pegam primeiro o garfo da esquerda; os de ID ímpar pegam primeiro o da direita. Quebra a espera circular e evita que todos morram de fome segurando um único garfo. |
| **`Makefile`** | **Automação** | Script para compilar tudo sem digitar `-pthread` 8 vezes, rodar bateria de testes automatizada (com `timeout` nos loops infinitos) e gerar o `.zip` limpo para entrega. |

---

## 🛠️ Pré-requisitos

* Sistema Operacional Linux (testado no Debian)
* Compilador `gcc` com suporte a POSIX Threads (`-pthread`)
* `make` e `zip` instalados

---

## 🚀 Como Compilar e Executar

### Usando o `Makefile` (Recomendado)

```bash
# Compila todos os 8 exercícios de uma vez (exec1 até exec8)
make

# Roda a bateria completa de testes (executa 1 e 2 três vezes e usa timeout no 4 e 7)
make test

# Executa apenas um exercício específico (substitua X de 1 a 8)
make run4

# Gera o arquivo trabalho2_so.zip contendo APENAS os fontes .c para envio no AVA
make zip

# Remove os binários compilados e o arquivo .zip
make clean
```

### Compilação Manual (Padrão da Disciplina)

Caso queira compilar algum arquivo individualmente na mão:

```bash
gcc exec1.c -o exec1 -pthread
./exec1
```

> **Nota sobre os exercícios 4 e 7:** Como o enunciado pede execução infinita (`while (1)`), ao rodar manualmente pressione `Ctrl + C` no terminal para encerrar o programa.