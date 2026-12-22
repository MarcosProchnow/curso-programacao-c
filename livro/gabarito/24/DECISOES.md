# Decisões de projeto: sistema de chamados

## Cadastro: tabela hash com encadeamento
O cadastro é consultado pelo número do chamado. Na tabela hash, a busca olha só a lista de um balde, que é curta. Um vetor ordenado custaria O(n) para inserir, e uma lista, O(n) para buscar. Colisões ficam na lista do balde. Os 256 baldes são fixos para manter o código simples; com muitos milhares de chamados, a melhoria natural é redimensionar a tabela.

## Fila de espera: heap de mínimo com desempate
Quem sai primeiro é o mais urgente, e não o mais antigo. Por isso, uma fila comum não serve. No heap, o próximo está sempre na posição 0, e entrar e sair custam O(log n). O heap não garante a ordem entre iguais: cada chamado leva um número de ordem de entrada e a comparação é prioridade primeiro, ordem de entrada depois.

## Histórico: lista encadeada com ponteiro para o fim
Só se acrescenta no fim e se percorre do começo, sem saber o tamanho antes. Cada atendimento custa O(1).

## Arquivo: texto, `A` antes de `E`
Uma linha `situacao;numero;prioridade;titulo` é legível, fácil de editar e de conferir. Gravar os atendidos primeiro e depois os em espera, já na ordem de atendimento, permite recarregar só com as operações do sistema: cada `A` entra e sai na hora, e cada `E` entra, preservando a ordem entre iguais. Por isso um `A` depois de um `E` é tratado como linha defeituosa. O título não pode ter `;` nem quebra de linha, e isso é checado quando o chamado é aberto, para que nenhum chamado válido quebre o arquivo.

## Falhas: ignorar a linha, avisar e seguir
Um arquivo que alguém editou à mão não deve derrubar o sistema inteiro. A linha defeituosa é ignorada com o número da linha e o motivo, e o resto carrega. Para não perder dados, o arquivo é gravado em `.tmp` e só depois renomeado: se a gravação falhar, o arquivo anterior continua intacto. Ao salvar de novo, a linha ignorada desaparece. Por isso, o `main` guarda antes uma cópia do original em `chamados.defeitos.txt` e, se não conseguir, encerra sem gravar.
