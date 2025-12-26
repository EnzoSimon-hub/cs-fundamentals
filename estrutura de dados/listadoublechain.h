#ifndef listadoublechain_h_
#define listadoublechain_h_
#include <stdio.h>
#include <stdlib.h>

typedef struct no
{
    int dado;
    struct no *prox, *ant;
}No;

No* create(int dado)
{
  No* p=(No*)malloc(sizeof(No*));
  if(p==NULL)
  {
    printf("Error");
    return NULL;
  }

  p->prox=NULL;
  p->dado=dado;
  p->ant=NULL;
  return p;
}



No* inserir_ini(No* List,int dado)
{
   No* novo_no=create(dado);
   
    if(List==NULL)
    {
        return novo_no;
    }

    novo_no->prox=List;
    List->ant=novo_no;
    return novo_no;
}

No* inserir_final(No* List, int dado)
{
  No* novo_no=create(dado);
  if(List==NULL)
  {
    return novo_no;
  }

  No*aux=List;
  while(aux->prox!=NULL)
  {
    aux=aux->prox;
  }
  aux->prox=novo_no;
  novo_no->ant=aux;
  return List;
}

No* retirar_ini(No* List) {
  if (List == NULL) {
      printf("Lista vazia!\n");
      return NULL;
  }

  No* novo_ini = List->prox; 

  if (novo_ini != NULL) {   
      novo_ini->ant = NULL;  
  }

  free(List); 
  return novo_ini; 
}

No* retirar_fim(No* List)
{
  if(List==NULL)
  {
    printf("vazia");
    return NULL;
  }
  
  if(List->prox==NULL)
  {
    free(List);
    return NULL;
  }
  
  No*aux=List;
  while(aux->prox!=NULL)
  {
    aux=aux->prox;
  }

  aux->ant->prox=NULL;
  free(aux);
  return List;

}

No* insrir_pos(No* List, int dado,int pos)
{
  No *novo_no=create(dado);
  int cout=0;
  if(pos==0)
  {
    novo_no->prox=List;
    if(List!=NULL)
    {List->ant=novo_no;}
    return novo_no;
  }
  No *aux=List;
  while(aux!=NULL && cout<pos)
  {
    aux=aux->prox;
    cout++;
  }
  if(aux==NULL)
  {
    printf("pos invalida");
    free(novo_no);
    return List;  
  }


novo_no->prox=aux;
novo_no->ant=aux->ant;
aux->ant->prox=novo_no;
aux->ant=novo_no;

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
    No* novo_ini=List->prox;
    if(novo_ini!=NULL)
    {
      novo_ini->ant=NULL;
    }
    free(List);
    return novo_ini;
  }
  
  No* aux=List;
  int cout=0;
  
  while(aux!=NULL && cout<pos)
  {
    aux=aux->prox;
    cout++;
  }
  if(aux==NULL)
  {
    printf("posição invalida");
    return List;
  }
  
  aux->ant->prox=aux->prox;
  if(aux->prox!=NULL)
  {aux->prox->ant=aux->ant;}
  
  free(aux);
  return List;
}
#endif