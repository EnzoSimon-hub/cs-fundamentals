#include <stdio.h>
#include <stdlib.h>

void single(int *x,int tam)
{
    int result=0;
    for(int i=0;i<tam;i++)
    {
       result^=x[i];
    }
    printf("%d",result);
}

void par_impar(int x)
{
    if(x&1)
    printf("impar");
    else
    printf("par");
}


int main()
{
int x[10];
for(int i=0;i<7;i++)
{
    scanf("%d", &x[i]);
} 
single(x,7);

}