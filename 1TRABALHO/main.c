#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h> // Para a função isdigit()
#include <windows.h>

#include "pilha_sequencial.h"
#include "fila_encadeada.h"

// Função auxiliar para verificar se um token é um operador válido
int eh_operador(const char* token) {
    return strcmp(token, "+") == 0 || strcmp(token, "-") == 0 || // comparações de strings
           strcmp(token, "*") == 0 || strcmp(token, "/") == 0;
}

int main() {
    SetConsoleOutputCP(65001);
    char expressao[300];
    
    printf(" Calculadora de Notacaoo Polonesa Reversa (RPN) \n");
    printf("Digite a expressao com espaços entre numeros e operadores (ex: 5 10 + 2 *): \n");
    printf("Expressao: ");
    fgets(expressao, sizeof(expressao), stdin);

    // Cria as estruturas de dados que vamos usar
    Fila* fila_expressao = criar_fila();
    Pilha* pilha_calculo = criar_pilha();

    // --- Parte 1: Tokenizar a entrada e enfileirar ---

    // strtok quebra a string em tokens usando espaços e nova linha como delimitadores
    char* token = strtok(expressao, " \n");
    while (token != NULL) {
        enfileirar(fila_expressao, token);
        token = strtok(NULL, " \n");
    }

    printf("\nFila de tokens lida da expressao:\n");
    imprimir_fila(fila_expressao);
    printf("\nIniciando o calculo...\n");


    // --- Parte 2: Processar a fila e calcular ---

    while (!esta_vazia_fila(fila_expressao)) {
        token = desenfileirar(fila_expressao);

        if (eh_operador(token)) {
            // Se é um operador, desempilha dois operandos
            // Nota: op2 vem primeiro por causa da ordem LIFO (Last-In, First-Out)
            double op2 = desempilhar(pilha_calculo);
            double op1 = desempilhar(pilha_calculo);
            double resultado = 0.0;

            switch (token[0]) {
                case '+': resultado = op1 + op2; break;
                case '-': resultado = op1 - op2; break;
                case '*': resultado = op1 * op2; break;
                case '/': resultado = op1 / op2; break;
            }
            // Empilha o resultado da operação
            empilhar(pilha_calculo, resultado);
            printf("Operacao: %f %s %f = %f. Pilha atualizada.\n", op1, token, op2, resultado);

        } else { // Se não é um operador, deve ser um número
            // Converte o token (string) para double e empilha
            double numero = atof(token);
            empilhar(pilha_calculo, numero);
            printf("Numero %f empilhado.\n", numero);
        }

        // Libera a memória do token que foi alocado por strdup() em enfileirar/desenfileirar
        free(token);
    }


    // --- Parte 3: Exibir o resultado e limpar a memória ---

    double resultado_final = desempilhar(pilha_calculo);

    if (!esta_vazia(pilha_calculo)) {
        printf("\nErro: A expressao esta mal formada!\n");
    } else {
        printf("\n----------------------------------\n");
        printf("Resultado Final: %.2f\n", resultado_final);
        printf("----------------------------------\n");
    }

    // Libera toda a memória alocada para as estruturas
    destruir_fila(fila_expressao);
    destruir_pilha(pilha_calculo);

    return 0;
}