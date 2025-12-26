#include <stdio.h>
#include <stdlib.h>
#include <math.h>


void merge(int *v,int i, int m, int f)
{
    int aux[f-i+1];
    int l=i, j=m+1, k=0;
    
    
    while(l<=m && j<=f)
    {
      if(v[l] <= v[j])
      {
        aux[k++]=v[l++];      
      }

      else{ 
        aux[k++]=v[j++];
      }
    }

    while(l<=m)
    {
        aux[k++]=v[l++];
    }

    while(j<=f)
    {
        aux[k++]=v[j++];
    }

for(l=i,k=0;l<=f;l++,k++)
{
    v[l]=aux[k];
}

}


void mergesort(int *v, int i, int f)
{
   int m;
    m=floor((i+f)/2);
    if(i<f)
    {
        mergesort(v,i,m);
        mergesort(v,m+1,f);
        merge(v,i,m,f);
    }
}



int main()
{
    int *a;
    int i, j;

    a = (int *)malloc(10000 * sizeof(int));
    if (a == NULL) {
        printf("Erro ao alocar memória!\n");
        return 1;
    }

    for (i = 0; i < 10000; i++) {
        a[i] = 9999-i;
    }

     mergesort(a,0,9999);

    for (i = 0; i < 10000; i++) {
        printf("%d ", a[i]);
    }

    free(a);

    return 0;
}
