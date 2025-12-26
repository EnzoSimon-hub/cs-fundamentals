#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

typedef struct bloom{
    int tamanho;
    int hash;
    bool *v; 
} Bloom;


//---------------------------------------------------------------------------
Bloom* criar(int tamanho, int hash)
{
  Bloom *s=(Bloom*)malloc(sizeof(Bloom));
  if(s==NULL)
  return NULL;
  
  s->v= (bool*)malloc(sizeof(bool)*tamanho);
  if(s->v==NULL)
  return NULL;
  
s->tamanho=tamanho;
s->hash=hash;

return s;
}
//---------------------------------------------------------------------------
 
int hash(int semente, char *str)
{
  unsigned int cons = 5381+semente; 
  int c;

 
while((c=*str++))
{  
   cons=(cons*33)+c;
}
return cons;

}

//---------------------------------------------------------------------------
void inserir(Bloom *s, char *str)
{
    for(int i=0;i<s->hash;i++)
    {
       s->v[ hash(i,str)%s->tamanho]=true;
    }
}
//---------------------------------------------------------------------------


//---------------------------------------------------------------------------
bool verificar(Bloom *s, char *str)
{
  
  
  for(int i=0;i<s->hash;i++)
    {
       int x=hash(i,str)%s->tamanho;
    if(s->v[x]==false)
    return false;    
    }
 
    return true; 

  }


//---------------------------------------------------------------------------
int main(){
   Bloom *x= criar(10,3);
inserir(x,"puc.goias@gmail.com");
bool q=verificar(x,"puc.goias@gmail.com");

bool q2 =verificar(x,"salomas@gmail.com");
printf("%d\n",q);
printf("%d",q2);

}


