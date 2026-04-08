// Evita múltiplas inclusões do arquivo de cabeçalho 'demos.h'
#ifndef DEMOS_H
// Define o macro DEMOS_H indicando que o arquivo já foi incluído pelo compilador.
#define DEMOS_H

// Declaração da função responsável pela primeira opção do menu.
// Mostra na tela como funciona a busca passo a passo por chaves dentro de uma Árvore B de exemplo.
void busca_arvore_b(void);

// Declaração da função responsável pela segunda opção do menu.
// Demonstra de forma isolada como um único nó de Árvore B mantém suas chaves ordenadas após cada inserção.
void insercao_ordenada_no(void);

// Declaração da função responsável pela terceira opção do menu.
// Simula a divisão (split) de um nó que atingiu a capacidade máxima (transbordo) em dois novos nós.
void exemplo_split(void);

// Declaração da função responsável pela quarta opção do menu.
// Realiza uma simulação com um grande volume de inserções na Árvore B e comparações de eficiência de buscas.
void simulacao_eficiencia(void);

// Fecha a condição de diretiva de pré-processador iniciada no início deste arquivo.
#endif
