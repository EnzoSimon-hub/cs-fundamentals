#include <stdio.h>
#include <stdlib.h>

void troca (int *x,int *v)
{
    int aux;
    aux=*x;
    *x=*v;
    *v=aux;
}

void max_heap(int *arr, int i,int n)
{
  int r=2*i+2;
  int l=2*i+1;
  int m=i;

  if(r<n && arr[r]>arr[m])
    m=r;

    if(l<n && arr[l]>arr[m])
    m=l;

    if(m!=i)
    {
        troca(&arr[i],&arr[m]);
        max_heap(arr,m,n);
    }

}

void Heap_sort(int *arr, int n)
{
    for(int i=n/2-1;i>=0;i--)
    {
        max_heap(arr,i,n);
    }

    for(int i=n-1;i>=0;i--)
    {
        troca(&arr[i],&arr[0]);
        max_heap(arr,0,i);
    }
}





int main()
{
    int x[]={15, 3, 17, 10, 84, 19, 6, 22, 9};
int n =sizeof(x)/sizeof(int);
Heap_sort(x,n);

for(int i=0;i<n;i++)
{
  printf("[%d]",x[i]);
}
}








