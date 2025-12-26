#include <stdio.h>
#include <stdlib.h>

int sort(int *v, int i, int f )
{
 int p= (v[i] + v[f] + v[(i+f)/2])/3;
 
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
 
  int aux = v[i];
  v[i]=v[f];
  v[f]=aux;


}
 return i;

}


void quicksort(int *v, int i, int f)
{
  

   if(i<f)
    {
       int  x = sort(v,i,f);
        quicksort(v,i,x-1);
        quicksort(v,x,f);
    }
}


int main()
{
    int tam;
    printf("digite o tam do vector:");
    scanf("%d",&tam);
    
    int ele,i,*x=(int*)malloc(tam*sizeof(int ));
    
    for(i=0;i<tam;i++)
    {
        printf("\ndigite o %d elemento:",i);
        scanf("%d",&ele);
        x[i]=ele;
    }
quicksort(x,0,tam-1);
    for(i=0;i<tam;i++)
    {
        printf("%d ",x[i]);
    }
    free(x);
}