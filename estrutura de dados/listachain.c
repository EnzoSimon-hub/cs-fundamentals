#include "listachain.h"

int main()
{

    No *lista=NULL;
    
lista= inserir_ini(lista,10);
lista= inserir_final(lista,20);
lista= inserir_final(lista,30);
lista= inserir_final(lista,40);
lista= inserir_final(lista,50);
lista= inserir_final(lista,60);
printf("\n");
impri(lista);
 
int i,f;
scanf("%d",&i);
scanf("%d",&f);

lista=invert(lista,i,f);
impri(lista);

    



}