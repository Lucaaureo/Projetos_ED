#include "listaSequencial.h"

Lista *novaLista()
{
    Lista *l = (Lista *) malloc(sizeof(Lista));
    if (l == NULL){
        printf("falha na alocaçao\n");
        return NULL;
    }
    l->quantidade = 0;
    return l;
}

int buscar(Item x, Lista *l)
{
    if (l == NULL){
        return -1;
    }
    int i;
    for(i=0; i< l->quantidade; i++){
        if(l->itens[i] == x){
            return i; 
        }

    }
    return -1;

}

bool inserir(Item x, Lista *l)
{
    if (l == NULL){
        return false;
    }
    if (l->quantidade >= MAX){
        return false;
    }
    l->itens[l->quantidade]= x;
    l->quantidade++;
    return true;
}

bool remover(Item x, Lista *l)
{
    if(l == NULL || l->quantidade == 0){
        return false;
    }
    int indice = buscar(x,l);
    if(indice == -1){
        return false;
    }    
    int i;
    for(i = indice; i < l->quantidade - 1; i++){
        l->itens[i] = l->itens[i + 1];
    }
    l->quantidade--;
    return true;
}


void imprimir(Lista *l)
{
    if (l == NULL){
        printf("lista nula\n");
        return;
    }
    printf("lista(quantidade=%d): ", l->quantidade);
    int i;
    for(i=0; i< l->quantidade; i++){
        printf("%d ", l->itens[i]);
    }
    printf("\n");
}

void liberarLista(Lista *l)
{
    if (l != NULL){
        free(l);
    }
}