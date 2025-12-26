#include<stdio.h>
#include<string.h>
#include<stdbool.h>


typedef struct no{
    char senha[65];
    struct no*prox;
} No;

typedef struct{
    int tam;
    No **v;
    int qtd;
} Tabela;

Tabela* create(int tam)
{
    Tabela *t = (Tabela*)malloc(sizeof(Tabela));
    if(t==NULL)
    return NULL;
    
    t->tam=tam;
    t->qtd=0;
    t->v=(No**)calloc(tam,sizeof(No*));
    

    if(t->v==NULL)
    {
        free(t);
        return NULL;
    }  
    return t;
}

int hash(char *str)
{
  unsigned int cons = 5381; 
  int c;

while((c=*str++))
{  
   cons=(cons*33)+c;
}
return cons;
}


void inserir(Tabela* t, char *x)
{
    int key=hash(x);
    No* novo=(No*)malloc(sizeof(No));
    // ADICIONE ESTA VERIFICAÇÃO
    if (novo == NULL) {
        printf("Erro: Falha ao alocar memoria para o no.\n");
        return;
    }

    strcpy(novo->senha,x);
    key=key%t->tam;
       
           novo->prox=t->v[key];
           t->v[key]=novo;
           t->qtd++;    
}

bool verificar(Tabela *t,char *chave)
{
 int key=hash(chave)%t->tam;
 if(t->v[key]==NULL)
    return false;
 
//
No* atual=t->v[key];

 while( atual!=NULL)
 {
   if(strcmp(atual->senha,chave)==0)
   return true;

   atual=atual->prox;
 }

 return false;

}


