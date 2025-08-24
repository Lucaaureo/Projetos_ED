#include <stdio.h>
#include "listaSequencial.h"


int main (int argc, char *argv[])
{
    (void)argc;
    (void)argv;
    Lista *l = novaLista();
    
    Item x = 1;
    Item y = 5;
    Item z = 2;
    inserir(x, l);
    inserir(y, l);
    inserir(z, l);
    imprimir(l);
    
    remover(x, l);s
    imprimir(l);

    //é preciso liberar o espaço com a função free (que foi requisitado coma função malloc)
    liberarLista(l);

    printf("\nFIM\n\n");

    return 0;
}
