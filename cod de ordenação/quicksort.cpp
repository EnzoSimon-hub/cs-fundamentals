#include <stdio.h>
#include <stdlib.h>

int quick(int *v,int i, int f)
{
    int p=((v[i]+v[f]+v[(i+f)/2])/3);

    while(i<f)
    {
            while(i<f && v[i]<=p) 
            {
                i++;
            }
            while(i<f && v[f]>p) 
            {
                f--;
            }
    
            int aux=v[i];
            v[i]=v[f];    //maior pra esquerda e menor pra direita
            v[f]=aux;
     }
   return i;
}

void quicksort(int *v,int i,int f)
{
    if(i<f)
    {
        int x=quick(v,i,f);
        quicksort(v,i,x-1);
        quicksort(v,x,f);
    }
}



int main ()
{
  int *a,i,j;
  a=(int*)malloc(1000*sizeof(int));
  if (a == NULL) {
    printf("Erro ao alocar memória!\n");
    return 1;
}

for(i=0;i<1000;i++)
{
    a[i]=i;
}
quicksort(a,0,999);

for(i=0;i<1000;i++)
{
    printf("%d ", a[i]);
}
return 0;

}