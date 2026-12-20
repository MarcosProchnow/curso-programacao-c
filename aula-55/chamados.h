#ifndef CHAMADOS_H
#define CHAMADOS_H

#define MAX_CHAMADOS 100

typedef struct
{
    int id;
    char titulo[41];
    int aberto;
} Chamado;

int adicionar(Chamado lista[], int n, Chamado novo);
int fechar(Chamado lista[], int n, int id);
void listar(const Chamado lista[], int n);

#endif
