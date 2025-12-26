#ifndef listachain_h_
#define listachain_h_
#include <stdio.h>
#include <stdlib.h>


//----------------------------------------------------------------------
typedef struct no {
  int dado;
  struct no* prox;
} No;
//----------------------------------------------------------------------
No* create_no(int dado)
{
  No *novo =(No*)malloc(sizeof(No));
  if (novo == NULL) {
    printf("Erro na alocação de memória!\n");
    return NULL;
}
  novo->prox=NULL;
  novo->dado=dado;
  return novo;
}
//----------------------------------------------------------------------
No* mesclagem_ordenada(No* l1,No*l2)
{
  
  if (l1 == NULL) return l2;
  if (l2 == NULL) return l1;

  No*nova_list;
  if(l1->dado>l2->dado)
  {
    nova_list=l2;
    l2=l2->prox;
  }
   else{
     nova_list=l1;
     l1=l1->prox;
   } 
   No* aux = nova_list;
    while(l1!=NULL && l2!=NULL)
    {
      if(l1->dado>=l2->dado)
      {
        aux->prox=l2;
        l2=l2->prox;
        aux=aux->prox;
      }

      else{
      
        aux->prox=l1;
        l1=l1->prox;
        aux=aux->prox;
      }
    }

    while(l1!=NULL)
    {
      aux->prox=l1;
        l1=l1->prox;
        aux=aux->prox;
    }

    while(l2!=NULL)
    {
      aux->prox=l2;
        l2=l2->prox;
        aux=aux->prox;
    }
    return nova_list;
}
//----------------------------------------------------------------------
/*No *invert(No* list,int i,int f)
{
  int cout=1;
  int v[f-i+1];
  int k=0;
  No*aux = list;
if(i>f || i<0)
{
  printf("posição invalida");
}

  while(list!= NULL && cout<=f)
  {
    if(cout>=i)
    {
      v[k++]=list->dado;
    }
    list=list->prox;
    cout++;
  }
cout=1;
k=f-i;
 list=aux;
while(list!= NULL && cout<=f)
  {
    if(cout>=i)
    {
      list->dado=v[k--];
    }
    list=list->prox;
    cout++;
  }
  return aux;
}*/
No *invert(No* list,int i,int f)
{
  int cout=1;
  No* v[f-i+1];
  int k=0;
  No*aux = list;
if(i>f || i<0)
{
  printf("posição invalida");
  return list;
}

  while(list!= NULL && cout<=f)
  {
    if(cout>=i)
    {
      v[k++]=list;
    }
    list=list->prox;
    cout++;
  }
  No*aux2=list;
  cout=1;
  k=f-i;
  list=aux;
while(list!= NULL && cout<f)
  {
    if(cout>=i-1)
    {
      list->prox=v[k--];
    }
    
    
      list=list->prox;
    
    
    cout++;
  }
list->prox=aux2; 

  return aux;
}
//----------------------------------------------------------------------
int busca(No*List,int x )
{
  No* aux=List;
  int count=0;
  while(aux->prox != NULL && aux->dado!=x)
  {
    aux=aux->prox;
    count++;
  }
  if(aux->dado==x)
  {
    return count;
  }
  
  return -1;
}
//----------------------------------------------------------------------
No* retirar_ini(No* List)
{
  if(List==NULL)
  {
    return NULL;
  }
  if(List->prox==NULL)
  {
    free(List);
    return List; 
  }
  No* novo_ini=List->prox;
  free(List);
  return novo_ini;
}
//----------------------------------------------------------------------
No* retirar_final(No* List)
{
  if(List==NULL)
  {
    return NULL;
  }

  if(List->prox==NULL)
  {
    return NULL;
  }
No* aux =List;
while(aux->prox->prox!=NULL)
{
  aux=aux->prox;
}
free(aux->prox);
aux->prox=NULL;
return List;

}
//----------------------------------------------------------------------
void impri(No* List)
{
  No* aux = List;

  while(aux!=NULL)
  {
    printf("%d->",aux->dado);
    aux = aux->prox;
  }
  printf("NULL");
}
//----------------------------------------------------------------------
No* inserir_ini(No *List, int dado)
{
  No *novo_no=create_no(dado);
  novo_no->prox = List;
return novo_no;
}
//----------------------------------------------------------------------
No* inserir_final(No* List, int dado)
{
  No* aux=List;
  while(aux->prox!=NULL)
  {
    aux=aux->prox;
  }

  No* novo= create_no(dado);
  aux->prox=novo;
  novo->prox=NULL;
  return List;
}
//----------------------------------------------------------------------
No* cliclo_no(No* List)
{
    if (List == NULL || List->prox == NULL)
    return NULL;
  
   No* fast=List;
   No* slow=List;

   while(fast!=NULL && fast->prox!=NULL)
   {
    fast=fast->prox->prox;
    slow=slow->prox;
    if(fast==slow)
    break;
   }   
   
   if(fast==NULL || fast->prox==NULL)
    {
        return NULL;
    }

    slow=List;
    while(fast!=slow)
    {
        fast=fast->prox;
        slow=slow->prox;
    }

    return fast;
  }

  /*No* cliclo_no(No* List)
  {
      No* aux=List;
      No* aux2;
      int i=0,j;
      
  while(aux->prox!=NULL)
  {
      if(aux->prox==aux)
      {
        return aux;
      } 
      aux2=List;
      j=0;
      while(j<i)
      {
          if(aux->prox==aux2)
          {
              return aux2;
          }  
          aux2=aux2->prox;
          j++;
      }
  
      i++;
    aux=aux->prox;
  }
  
  return NULL;
  } */
//----------------------------------------------------------------------
No* sobreposicao(No*list,No*list2)
  {
    No*aux=list;
    No*aux2;
    
    while(aux!=NULL)
    {
      aux2=list2;
      while(aux2!=NULL)
      {
        if(aux==aux2)
        {
          return aux;
        }
        aux2=aux2->prox;
      }
      aux=aux->prox;
    }
    return NULL;
  }


  No* sobreposicao_foda(No* l1, No* l2)
  {
    //caso 1
    if (l1 == NULL || l2 == NULL) return NULL;

    No* ciclo_l1 = detectar_ciclo(l1);
    No* ciclo_l2 = detectar_ciclo(l2);

    if (ciclo_l1 == NULL && ciclo_l2 == NULL)  //ngm tem ciclo
    {  
      return sobreposicao(l1,l2);
    }

  
      if((ciclo_l1==NULL)!=(ciclo_l2==NULL)) //se algum dos dois possui ciclo e o outro não
      {
        return NULL;
      }
    
  
  //caso3
  No* temp = ciclo_l1;
    while (1) 
    {  
        if (temp == ciclo_l2) //se possuem o msm ciclo.
        {
            return x(l1, l2, ciclo_l1);
        }
        temp = temp->prox;
        if (temp == ciclo_l1) break;  // Completa uma volta no ciclo
    }

    
    return NULL;
}
  
No* x(No* l1, No* l2, No* inicio_ciclo) {
  // Passo 1: Calcular o comprimento de cada lista até o início do ciclo
  int len_l1 = 0, len_l2 = 0;
  No* a = l1;
  No* b = l2;

  while (a != inicio_ciclo) {
      len_l1++;
      a = a->prox;
  }
  while (b != inicio_ciclo) {
      len_l2++;
      b = b->prox;
  }

  // Passo 2: Ajustar os ponteiros para começar na mesma distância do ciclo
  a = l1;
  b = l2;
  while (len_l1 > len_l2) {
      a = a->prox;
      len_l1--;
  }
  while (len_l2 > len_l1) {
      b = b->prox;
      len_l2--;
  }

  // Passo 3: Percorrer juntos até encontrar a sobreposição ou chegar no ciclo
  while (a != b && a != inicio_ciclo && b != inicio_ciclo) {
      a = a->prox;
      b = b->prox;
  }

  // Passo 4: Retornar o nó comum (ou o início do ciclo se não houver antes)
  return (a == b) ? a : inicio_ciclo;
}
#endif 