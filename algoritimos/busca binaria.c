void print(int i, int f, int *x) {
    for (int k = i; k <= f; k++) {
        printf("|%d|", x[k]);
    }
    printf("\n");
}


int bisearch(int i,int f,int *v,int x)
{
   // print(i,f,v);
   if(i>f) 
   {
    printf("not here"); 
    return -1;
   }

    int m=(f+i)/2;
    
    if(v[m]==x) return v[m];
    
      if(x>v[m])      
       return bisearch(m+1,f,v,x);

    else{
       return bisearch(i,m,v,x);
    }
        
 }



int main() {
     int *x = malloc(4000000 * sizeof(int));
if (!x) {
    printf("Erro: memoria insuficiente\n");
    return 1;
}

    for (int i = 0; i < 4000000; i++) {
        x[i] = i; 
    }
int y;
scanf("%d",&y);

int z= bisearch(0,3999999,x,y);
printf("%d",z);
    free(x);
}
