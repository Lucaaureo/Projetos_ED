#include <stdio.h>
#include <stdlib.h> 
#include "pilha_sequencial.h" 

/**
 * @brief Cria e inicializa uma nova pilha.
 */
Pilha* criar_pilha() {

    Pilha* p = (Pilha*) malloc(sizeof(Pilha));
    if (p != NULL) {
        // 3. Inicializa o topo como -1, indicando que a pilha está vazia.
        p->topo = -1;
    }
    return p;
}

/**
 * @brief Libera a memória alocada para a pilha.
 */
void destruir_pilha(Pilha* p) {
    if (p != NULL) {
        free(p);
    }
}

/**
 * @brief Verifica se a pilha está vazia.
 */
int esta_vazia(Pilha* p) {
    // Se o topo é -1, a pilha está vazia. A expressão retorna 1 (verdadeiro).
    // Caso contrário, retorna 0 (falso).
    return (p->topo == -1);
}

/**
 * @brief Verifica se a pilha está cheia.
 */
int esta_cheia(Pilha* p) {
    // O array vai de 0 a MAX_TAM - 1. Se o topo atingir o último índice,
    // a pilha está cheia. Retorna 1 se for verdade, 0 se for falso.
    return (p->topo == MAX_TAM - 1);
}

/**
 * @brief Adiciona um elemento no topo da pilha (push).
 */
int empilhar(Pilha* p, double valor) {
    // 1. Verifica se a pilha já não está cheia (overflow).
    if (esta_cheia(p)) {
        printf("Erro: Pilha cheia (overflow)!\n");
        return 0; 
    }
    p->topo++; // 2. Incrementa o topo para a próxima posição livre.
    
    p->itens[p->topo] = valor; // 3. Coloca o novo valor no topo.
    
    return 1;
}

/**
 * @brief Remove e retorna o elemento do topo da pilha (pop).
 */
double desempilhar(Pilha* p) {
    // 1. Verifica se a pilha não está vazia (underflow).
    if (esta_vazia(p)) {
        printf("Erro: Pilha vazia (underflow)!\n");
        // Em um programa real, teríamos uma forma melhor de tratar o erro.
        // Por simplicidade, vamos retornar 0.0.
        return 0.0;
    }

    double valor = p->itens[p->topo];
    p->topo--;
    return valor;
}

/**
 * @brief Apenas retorna o valor do topo sem removê-lo (peek).
 */
double ver_topo(Pilha* p) {
    if (esta_vazia(p)) {
        printf("Erro: Pilha vazia!\n");
        return 0.0;
    }
    return p->itens[p->topo];
}