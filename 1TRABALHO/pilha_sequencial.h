#ifndef PILHA_SEQUENCIAL_H
#define PILHA_SEQUENCIAL_H

// Define o tamanho máximo que a nossa pilha pode ter
#define MAX_TAM 50

// --- Estrutura da Pilha ---
// 'topo' para controlar a posição do último elemento inserido
typedef struct {
    double itens[MAX_TAM]; 
    int topo;              
} Pilha;

// --- Protótipos das Funções da Pilha ---

/**
 * @brief Cria e inicializa uma nova pilha.
 * @return Um ponteiro para a Pilha criada na memória. Retorna NULL se falhar.
 */
Pilha* criar_pilha();

/**
 * @brief Libera a memória alocada para a pilha.
 * @param p Um ponteiro para a pilha que será destruída.
 */
void destruir_pilha(Pilha* p);

/**
 * @brief Verifica se a pilha está vazia.
 * @param p A pilha a ser verificada.
 * @return 1 se a pilha estiver vazia, 0 caso contrário.
 */
int esta_vazia(Pilha* p);

/**
 * @brief Verifica se a pilha está cheia.
 * @param p A pilha a ser verificada.
 * @return 1 se a pilha estiver cheia, 0 caso contrário.
 */
int esta_cheia(Pilha* p);

/**
 * @brief Adiciona um elemento no topo da pilha (push).
 * @param p A pilha onde o elemento será inserido.
 * @param valor O valor (double) a ser inserido.
 * @return 1 se a operação for bem-sucedida, 0 se a pilha estiver cheia.
 */
int empilhar(Pilha* p, double valor);

/**
 * @brief Remove e retorna o elemento do topo da pilha (pop).
 * @param p A pilha de onde o elemento será removido.
 * @return O valor do topo da pilha. 
 */
double desempilhar(Pilha* p);

/**
 * @brief Apenas retorna o valor do topo sem removê-lo (peek).
 * @param p A pilha a ser consultada.
 * @return O valor do topo da pilha.
 */
double ver_topo(Pilha* p);


#endif // PILHA_SEQUENCIAL_H