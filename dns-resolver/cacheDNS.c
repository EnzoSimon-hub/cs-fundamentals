#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

typedef enum{
  VAZIO,
  CHEIO,
  EXPIRADO
}status;

typedef struct  {
char domain[100];
char ip [16];
int ttl_inicial;
time_t momento_cache;
status status;
} Entry;



typedef enum {
LINEAR,
QUADRATICA
} sondagem;

typedef struct {
int tamanho;
int qnt;
Entry *v;
sondagem tipo;
} tabela;

//************************************************************************************************
tabela* create(int tamanho,sondagem tipo)
{
    tabela *ha=(tabela*)malloc(sizeof(tabela));
    if(ha==NULL)
    {
        printf("erro ao alocar");
        return NULL;
    }
    
    ha->tamanho=tamanho;
    ha->tipo=tipo;
    ha->qnt=0;
    ha->v=(Entry*)calloc(ha->tamanho,sizeof(Entry));
    
    if(ha->v==NULL)
    {
        printf("erro ao alocar tamnho");
        free(ha);
        return NULL;
    }

    return ha;

}

//************************************************************************************************

bool expirou(const Entry *t)
{
   
    time_t a = time(NULL);
    int long tempo_passado = a-t->momento_cache;
    return t->ttl_inicial<=tempo_passado;
}
//************************************************************************************************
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
//************************************************************************************************

void put(char *domain,char* ip,tabela *ha,int ttl)
{
    if(ha->qnt==ha->tamanho)
    {
        printf("tabela cheia\n");
        return;
    }

    int key_base=hash(domain)%ha->tamanho;
    int pos,key=key_base;
    
    for(int i=0;i<ha->tamanho;i++)
    {
        pos=(ha->tipo)? i*i:i;
        key=(pos+key_base)%ha->tamanho;
       
        if(!ha->v[key].status)
        {
            ha->v[key].status=CHEIO;
            strcpy(ha->v[key].ip,ip);
            strcpy(ha->v[key].domain,domain);
            ha->qnt++;
            ha->v[key].ttl_inicial=ttl;
            ha->v[key].momento_cache=time(NULL);
            return;
        }
        else{
            if(strcmp(ha->v[key].domain,domain)==0)
              {
                strcpy(ha->v[key].ip,ip);
                ha->v[key].momento_cache=time(NULL);
                return;
              }

            else{  
                if(expirou(&ha->v[key]))
                {
                    ha->v[key].status=CHEIO;
                    strcpy(ha->v[key].ip,ip);
                    strcpy(ha->v[key].domain,domain);
                    ha->v[key].momento_cache=time(NULL);
                   return;
                }
             }
        }
       
    }

}
//************************************************************************************************




//************************************************************************************************
char* get(char *domain, tabela *ha)
{
    if(ha->qnt==0)
    {
        printf("tabela vazia\n");
        return NULL;
    }

    int key_base=hash(domain)%ha->tamanho;
    int pos,key=key_base;

    for(int i=0;i<ha->tamanho;i++)
    {
         pos=(ha->tipo)? i*i:i;
        key=(pos+key_base)%ha->tamanho;
       
       if (ha->v[key].status == VAZIO) {
            return NULL;
        }
       
        if(strcmp(ha->v[key].domain,domain)==0)
        {
            if(expirou(&ha->v[key]))
            {
                printf("expirado");
                return NULL;
            }
            return ha->v[key].ip;
        }
    }
    return NULL;
}

int main()
{
    printf("teste");
}