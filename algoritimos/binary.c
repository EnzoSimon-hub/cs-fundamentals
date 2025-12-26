/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
#include <stdio.h>

int binary(int x, int *v,int i,int f)
{
    if(i>f){     
    printf("deu ruim");return 0;
    }
    
  int m=(i+f)/2;
  if(v[m]==x)
    return v[m];

if(x<v[m])
return binary(x,v,i,m-1);
else{
return binary(x,v,m+1,f);
}
}


int main()
{\
    int v[]={0,1,2,3,4,5,6};
    int x=5;
    int z= binary(x,v,0,6);
    printf("%d",z);

}