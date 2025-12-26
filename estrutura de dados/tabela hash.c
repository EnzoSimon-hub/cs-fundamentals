#include <stdlib.h>
#include <stdio.h>
#include "TabelaHash.h"

struct hash{
    int qtd;
    int tamanho;
    struct dados **itens;
};

Hash* criaHash(int tamanho){
    if(tamanho <= 0 ) {
        tamanho = 1;
    }

    Hash* ha = (Hash*)malloc(sizeof(Hash));
    if(ha == NULL){
        return NULL;
    }
    ha->qtd = 0;
    ha->tamanho = tamanho;
    ha->itens = (struct dados**) calloc((size_t)ha->tamanho,sizeof(struct dados*));
    if(ha->itens == NULL){
        free(ha);
        return NULL;
    }
    return ha;
}
//---------------------------------------------------------------------------
void liberaHash(Hash* ha){
    if(ha == NULL) return;
    if(ha->itens !=NULL){
        for(int i=0;i<ha->tamanho;i++){
            free(ha->itens[i]);
        }
    }
    free(ha);
    
}
//---------------------------------------------------------------------------
int key(int chave,int size)
{
    return(chave&0x7FFFFFF)%size;
}
//---------------------------------------------------------------------------
void inserir(Hash* ha,struct dados x )
{
   if(ha->qtd>=ha->tamanho)
   {
    printf("cheio");
    return;
   }
    int y= key(x.info,ha->tamanho);
    
    for(int i=0;i<ha->tamanho;i++)
    {
        int pos=(y+i)%ha->tamanho;
       
        if(ha->itens[pos]==NULL)
        {
            ha->itens[pos]=(struct dados*)malloc(sizeof(struct dados));
            if(ha->itens[pos]==NULL)
             {
               printf("erro ao alocar");
               return;
             }
            ha->itens[pos]->valor=x.valor;
            ha->itens[pos]->info=x.info;
            ha->qtd++;
            return;
        }
    }

    printf("nenhuma vaga disponivel");
    return;
}
//---------------------------------------------------------------------------
struct dados * busca(Hash *ha,int x)
{
    if(ha->qtd==0)
    {
        printf("tabela vazia");
        return NULL;
    }
    int y= key(x,ha->tamanho);
    for(int i=0;i<ha->tamanho;i++)
    {
        int pos=(y+i)%ha->tamanho;
        if(ha->itens[pos]==NULL)
        {
            printf("n esta na tabela");
            return NULL;
        }
        
            if(ha->itens[pos]->info==x)
            return ha->itens[pos];
        
    }
    return NULL;
}

//---------------------------------------------------------------------------
int main(){
    Hash* ha = criaHash(13);
    if(ha != NULL){
        printf("Tabela HASH criada com Sucesso!!!");
    }
    liberaHash(ha);
struct dados x;





    return 0;
}


