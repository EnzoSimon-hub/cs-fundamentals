#include <stdio.h>
#include <time.h>
#include <stdlib.h>
int main()
{
    srand(time(NULL));
    int i,j,x[10],maior,pm,aux;
 for(i=0;i<10;i++)
 {
    x[i]=rand()%100;
    printf("%d ",x[i]);
 }
  
  for(i=0;i<9;i++)
  {
    maior=x[i];
    pm=i;
    for(j=i+1;j<10;j++)
    {
      if(maior<x[j])
      {
        maior=x[j];
        pm=j;
      }
    }
    aux=x[i];
    x[i]=x[pm];
    x[pm]=aux;
  }

printf("\n");
for(i=0;i<10;i++)
 {
    printf("%d ",x[i]);
 }

}