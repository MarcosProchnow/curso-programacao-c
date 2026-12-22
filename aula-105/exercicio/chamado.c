#include "chamado.h"

#include <string.h>

bool chamado_valido(const Chamado *c)
{
    if (c == NULL || c->numero <= 0)
    {
        return false;
    }
    if (c->prioridade < 1 || c->prioridade > PRIORIDADE_MAX)
    {
        return false;
    }
    if (memchr(c->titulo, '\0', TITULO_MAX) == NULL || c->titulo[0] == '\0')
    {
        return false;
    }
    return strpbrk(c->titulo, ";\n\r") == NULL;
}
