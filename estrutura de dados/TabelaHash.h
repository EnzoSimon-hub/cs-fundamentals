#ifndef TABELA_HASH_H
#define TABELA_HASH_H

struct dados {
    int info;
    double valor;
};

typedef struct hash Hash;
Hash* criaHash(int tamanho);
void liberaHash(Hash* ha);
void inserir(Hash* ha,struct dados x );
int key(int cahve,int size);
struct dados * busca(Hash *ha,int x);


#endif // TABELA_HASH_H
