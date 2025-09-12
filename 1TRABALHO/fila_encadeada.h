#ifndef FILA_ENCADEADA_H
#define FILA_ENCADEADA_H

typedef struct No {
    char* valor;           // (string)
    struct No* proximo;    
} No; // no da fila

typedef struct {
    No* inicio; 
    No* fim;   
} Fila;

/**
 * @brief Cria e inicializa uma nova fila vazia.
 * @return Um ponteiro para a Fila criada.
 */
Fila* criar_fila();

/**
 * @brief Libera toda a memória alocada para a fila e seus nós.
 * @param f A fila a ser destruída.
 */
void destruir_fila(Fila* f);

/**
 * @brief Verifica se a fila está vazia.
 * @param f A fila a ser verificada.
 * @return 1 se estiver vazia, 0 caso contrário.
 */
int esta_vazia_fila(Fila* f);

/**
 * @brief Adiciona um novo elemento no fim da fila (enqueue).
 * @param f A fila onde o elemento será inserido.
 * @param valor O texto a ser armazenado no novo nó.
 */
void enfileirar(Fila* f, const char* valor);

/**
 * @brief Remove e retorna o elemento do início da fila (dequeue).
 * @param f A fila de onde o elemento será removido.
 * @return O texto que estava no início da fila. O chamador é responsável por liberar a memória deste texto.
 */
char* desenfileirar(Fila* f);

/**
 * @brief Imprime todos os elementos da fila (útil para depuração).
 * @param f A fila a ser impressa.
 */
void imprimir_fila(Fila* f);


#endif // FILA_ENCADEADA_H