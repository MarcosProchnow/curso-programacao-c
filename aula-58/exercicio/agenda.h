#ifndef AGENDA_H
#define AGENDA_H

#define MAX_CONTATOS 100
#define TAM_NOME 41
#define TAM_TELEFONE 21

typedef struct
{
    char nome[TAM_NOME];
    char telefone[TAM_TELEFONE];
} Contato;

int adicionar(Contato lista[], int n, Contato novo);
int buscar(const Contato lista[], int n, const char nome[]);
int salvar(const char caminho[], const Contato lista[], int n);
int carregar(const char caminho[], Contato lista[], int max);

#endif
