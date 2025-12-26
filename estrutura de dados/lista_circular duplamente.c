#include <stdio.h>
#include <stdlib.h>
 
typedef struct no
{
    int dado;
    struct no *prox, *ant;
}No;
 
No* create(int dado)
{
  No* p=(No*)malloc(sizeof(No));
  if(p==NULL)
  {
    printf("Error");
    return NULL;
  }
 
  p->prox=p;
  p->dado=dado;
  p->ant=p;
  return p;
}
 
void impri(No *List)
{
  No* aux = List;
 
  while(aux->prox != List)
  {
    printf("%d->",aux->dado);
    aux=aux->prox;
  }
  printf("%d",aux->dado);
}
 
No* inserir_final(No* List, int dado)
{
  No* novo_no=create(dado);
  if(List==NULL)
  {
    return novo_no;
  }
 
  No* ultimo=List->ant;
  
  ultimo->prox=novo_no;
  novo_no->ant=ultimo;
  novo_no->prox=List;
  List->ant=novo_no;
  return List;
}
 
No* remover_pos(No*List,int pos)
{
  if(List==NULL)
  {
    return NULL;
  }
 
  if(pos==0)
  {
    if(List->prox==List)
    {
      free(List);
      return NULL;
    } 
    No* ultimo = List->ant;
    No* nova_cabeca = List->prox;

    ultimo->prox = nova_cabeca;
    nova_cabeca->ant = ultimo;
    free(List);
    return nova_cabeca;
  }
  
 
  No* aux=List;
  int cout=0;
 
  while(cout<pos)
  {
    aux=aux->prox;
    cout++;
  
    if (aux == List)
  {
    printf("posição invalida");
    return List;
  }
}
  aux->ant->prox=aux->prox;
  aux->prox->ant=aux->ant;
 
  free(aux);
  return List;

}

int main()
{

No* list=NULL;
int n,x,i,k;
 printf("me fala qnt ai:\n");
 scanf("%d",&n);
 
 for(i=0;i<n;i++)
 {
  printf("digite o number ai:\n");
  scanf("%d:",&x);
  list=inserir_final(list,x);
 }
 
 
 impri(list);
 printf("\n");
for(i=0;i<n.;i++)
{
    printf("qual vai de f:\n");
    scanf("%d",&k);
    list=remover_pos(list,k);
    impri(list);
}
printf("\n");

impri(list); 
 return 0;
 
}