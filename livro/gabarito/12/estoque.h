#ifndef ESTOQUE_H
#define ESTOQUE_H

#define MAX_PRODUTOS 100
#define TAM_NOME 31

typedef struct {
    int codigo;
    char nome[TAM_NOME];
    int quantidade;
    double preco;
} Produto;

int cadastrar(Produto lista[], int n, Produto novo);
int entrada(Produto lista[], int n, int codigo, int qtd);
int saida(Produto lista[], int n, int codigo, int qtd);
double valor_total(const Produto lista[], int n);
int salvar_estoque(const char caminho[],
                   const Produto lista[], int n);
int carregar_estoque(const char caminho[], Produto lista[],
                     int max);

#endif
