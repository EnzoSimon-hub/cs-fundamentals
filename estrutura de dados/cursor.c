
#include <stdlib.h>

typedef struct no {
   char letra;
   struct no * ant;
   struct no * prox;
}
No;

typedef struct pi {
   char instrução, letra;
}
Pi;

#define tam 50000

Pi pilha[tam];
int top = -1;

int vazia() {
   return top == -1;
}

void empilhar(char instrução, char letra) {
   if (top < tam - 1) {
      top++;
      pilha[top].instrução = instrução;
      pilha[top].letra = letra;
   }
}

Pi desempilhar() {
   return pilha[top--];
}

No * head = NULL;
No * tail = NULL;
No * cursor = NULL;

No * create(char letra) {
   No * p = (No * ) malloc(sizeof(No));
   if (p == NULL) {
      printf("erro ao alocar");
      return NULL;
   }
   p -> prox = NULL;
   p -> letra = letra;
   p -> ant = NULL;
   return p;
}

void ini_edi() {
   head = create('\0');
   tail = create('\0');
   head -> prox = tail;
   head -> ant = NULL;

   tail -> ant = head;
   tail -> prox = NULL;
   cursor = tail;
}

void inserir(char c) {
   No * novo_no = create(c);
   if (novo_no == NULL) {
      return;
   }

   novo_no -> prox = cursor;
   novo_no -> ant = cursor -> ant;
   cursor -> ant -> prox = novo_no;
   cursor -> ant = novo_no;

   empilhar('i', c);

}

void mov(char pos) {
   if (pos == 'r' || pos == 'R') {
      if (cursor != tail) {
         cursor = cursor -> prox;
         empilhar('r', '\0');
      }
   } else {
      if (pos == 'L' || pos == 'l') {
         if (cursor->ant != head) {
            cursor = cursor -> ant;
            empilhar('l', '\0');
         }
      } else {
         printf("pos invalida");
      }
   }
}

void delet() {
   if (cursor -> ant != head) {
      No * remover = cursor -> ant;
      empilhar('d', remover -> letra);
      cursor -> ant = remover -> ant;
      remover -> ant -> prox = cursor;
      free(remover);
   } else {
      printf("erro");
   }

}

void undo() {
   if (vazia()) {
      printf("nada a desfazer");
      return;
   }

   Pi x = desempilhar();

   switch (x.instrução) {
   case 'i': {
      if (cursor -> ant != head) {
         No * remover = cursor -> ant;
         cursor -> ant = remover -> ant;
         remover -> ant -> prox = cursor;
         free(remover);
      } else {
         printf("erro");
      }
      break;
   }

   case 'd': {
      No * novo_no = create(x.letra);
      if (novo_no == NULL) {
         return;
      }

      novo_no -> prox = cursor;
      novo_no -> ant = cursor -> ant;
      cursor -> ant -> prox = novo_no;
      cursor -> ant = novo_no;
      break;
   }

   case 'r': {
      if (cursor->ant != head) {
         cursor = cursor -> ant;
      }

      break;
   }

   case 'l': {

      if (cursor != tail) {
         cursor = cursor -> prox;

      }
      break;

   }
   }

}