// Evita múltiplas inclusões deste arquivo de cabeçalho (Header Guard).
#ifndef BTREE_H
// Define o macro BTREE_H para indicar que este arquivo já foi incluído.
#define BTREE_H

// Inclui a biblioteca stdbool.h para utilizar o tipo booleano (bool, true, false).
#include <stdbool.h>
// Inclui a biblioteca stddef.h para utilizar o tipo genérico de tamanho (size_t) e NULL.
#include <stddef.h>

// Define o grau mínimo (t) da Árvore B.
// Uma Árvore B de grau mínimo t pode ter no máximo 2t - 1 chaves por nó e 2t filhos por nó.
#define BTREE_MIN_DEGREE 2

// Calcula e define o número máximo de chaves que um nó pode conter: 2 * t - 1.
// Para t=2, o máximo é 3 chaves.
#define BTREE_MAX_KEYS (2 * BTREE_MIN_DEGREE - 1)

// Calcula e define o número máximo de filhos que um nó pode ter: 2 * t.
// Para t=2, o máximo é 4 filhos.
#define BTREE_MAX_CHILDREN (2 * BTREE_MIN_DEGREE)

// Definição da estrutura que representa um nó na Árvore B.
typedef struct BTreeNo {
    // Indica se o nó é uma folha (true) ou se é um nó interno (false).
    bool leaf;
    // Contador que indica a quantidade atual de chaves armazenadas neste nó.
    int key_count;
    // Array para armazenar as chaves do nó, no máximo BTREE_MAX_KEYS.
    int keys[BTREE_MAX_KEYS];
    // Array de ponteiros para os nós filhos, no máximo BTREE_MAX_CHILDREN.
    struct BTreeNo *children[BTREE_MAX_CHILDREN];
} BTreeNo;

// Definição da estrutura principal da Árvore B, que apenas armazena um ponteiro para o nó raiz.
typedef struct {
    // Ponteiro que aponta para a raiz (o nó do topo) da árvore.
    BTreeNo *root;
} BTree;

// Definição da estrutura que coleta e armazena estatísticas de uma operação de busca na Árvore B.
typedef struct {
    // Indica se a chave procurada foi encontrada na árvore (true) ou não (false).
    bool found;
    // A chave que foi alvo da busca.
    int key;
    // Número total de nós (BTreeNo) que foram visitados (lidos) durante a busca.
    int visited_nodes;
    // Número total de comparações individuais de chaves realizadas dentro dos nós.
    int key_comparisons;
    // Ponteiro constante para o último nó que foi visitado na busca (onde a chave foi encontrada ou deveria estar).
    const BTreeNo *last_node;
} BTreeBusca;

// Declara a função para inicializar uma nova Árvore B vazia.
void btree_inicializar(BTree *tree);

// Declara a função para inserir uma nova chave em uma Árvore B.
void btree_inserir(BTree *tree, int key);

// Declara a função para realizar a busca de uma chave na Árvore B, retornando suas estatísticas.
// O parâmetro 'verbose_trace' se true, imprime na tela cada passo e nó visitado na busca.
BTreeBusca btree_busca(const BTree *tree, int key, bool verbose_trace);

// Declara a função para imprimir toda a estrutura da Árvore B no console de forma visual (indentada).
void btree_imprimir(const BTree *tree);

// Declara a função para liberar toda a memória alocada dinamicamente pela Árvore B, destruindo-a.
void btree_free(BTree *tree);

// Declara a função para calcular a altura total (número de níveis) da Árvore B.
int btree_altura(const BTree *tree);

// Declara a função para contar recursivamente o número total de chaves inseridas na Árvore B.
int btree_conta_chaves(const BTree *tree);

/* Helpers didáticos (Funções auxiliares) usados especificamente nas demonstrações (demos.c). */

// Declara a função para alocar dinamicamente um novo nó, informando se ele deve ser inicialmente uma folha.
BTreeNo *btree_criar_no(bool leaf);

// Declara a função para desalocar (free) a memória de um nó específico da Árvore B.
void btree_destruir_no(BTreeNo *node);

// Declara a função para inserir uma chave de forma que as chaves dentro de um único nó permaneçam ordenadas (usado nas demos).
void btree_inserir_chave_ordenada_no(BTreeNo *node, int key);

// Declara a função para imprimir as informações e as chaves de um único nó na tela, com um rótulo textual ('label').
void btree_imprimir_no(const BTreeNo *node, const char *label);

// Declara a função que força o 'split' (divisão) especificamente no nó raiz para fins de demonstração.
void btree_split_raiz_exemplo(BTree *tree);

// Fim da checagem de múltipla inclusão.
#endif
