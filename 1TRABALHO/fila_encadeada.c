#include <stdio.h>
#include <stdlib.h> 
#include <string.h> // Para strdup(), que duplica uma string
#include "fila_encadeada.h"

Fila* criar_fila() {
    Fila* f = (Fila*) malloc(sizeof(Fila));
    if (f != NULL) {
        // Uma fila vazia tem o início e o fim apontando para NULL.
        f->inicio = NULL;
        f->fim = NULL;
    }
    return f;
}

int esta_vazia_fila(Fila* f) {
    // Se o início é NULL, não há nenhum elemento na fila.
    return (f->inicio == NULL);
}

void enfileirar(Fila* f, const char* valor) {
    // 1. Cria um novo nó para armazenar o valor.
    No* novo_no = (No*) malloc(sizeof(No));
    if (novo_no == NULL) return; // Falha na alocação de memória

    // 2. Aloca memória para o valor (string) e copia o conteúdo.
    // strdup faz malloc + strcpy de uma vez só. É mais seguro.
    novo_no->valor = strdup(valor); 
    novo_no->proximo = NULL; // O novo nó será o último, então seu 'proximo' é NULL.

    // 3. Insere o nó na fila.
    if (esta_vazia_fila(f)) {
        // Se a fila está vazia, o novo nó é tanto o início quanto o fim.
        f->inicio = novo_no;
        f->fim = novo_no;
    } else {
        // Se a fila já tem elementos, o 'proximo' do antigo 'fim' aponta para o novo nó.
        f->fim->proximo = novo_no;
        // O ponteiro 'fim' da fila é atualizado para o novo nó.
        f->fim = novo_no;
    }
}

/**
 * @brief Remove e retorna o elemento do início da fila (dequeue).
 */
char* desenfileirar(Fila* f) {
    if (esta_vazia_fila(f)) {
        printf("Erro: Fila vazia (underflow)!\n");
        return NULL; // Retorna NULL para indicar erro.
    }

    // 1. Guarda o nó que será removido (o início da fila).
    No* no_removido = f->inicio;
    // 2. Guarda o valor que será retornado.
    char* valor_retorno = no_removido->valor;

    // 3. Atualiza o início da fila para o próximo elemento.
    f->inicio = f->inicio->proximo;

    // 4. Caso especial: se a fila ficou vazia após a remoção.
    // O 'fim' também deve ser atualizado para NULL.
    if (f->inicio == NULL) {
        f->fim = NULL;
    }

    // 5. Libera a memória apenas do NÓ removido.
    // O VALOR (string) não é liberado aqui, pois estamos retornando-o.
    free(no_removido);

    return valor_retorno;
}

/**
 * @brief Libera toda a memória alocada para a fila e seus nós.
 */
void destruir_fila(Fila* f) {
    // Enquanto a fila não estiver vazia, remove um elemento e libera a memória da string retornada.
    while (!esta_vazia_fila(f)) {
        char* valor = desenfileirar(f);
        free(valor); // Libera a string que foi alocada com strdup()
    }
    // No final, libera a memória da própria estrutura da fila.
    free(f);
}

/**
 * @brief Imprime todos os elementos da fila (útil para depuração).
 */
void imprimir_fila(Fila* f) {
    printf("Fila: [ ");
    No* atual = f->inicio; // Começa a percorrer a partir do início
    while (atual != NULL) {
        printf("%s ", atual->valor);
        atual = atual->proximo; // Avança para o próximo nó
    }
    printf("]\n");
}