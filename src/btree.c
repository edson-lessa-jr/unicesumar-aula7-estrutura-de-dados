// Inclui o cabeçalho com as definições e declarações da Árvore B.
#include "btree.h"

// Biblioteca padrão de entrada e saída, usada para impressão no console (printf, fprintf).
#include <stdio.h>
// Biblioteca padrão de utilitários, usada para alocação de memória (calloc, free) e controle de processos (exit).
#include <stdlib.h>
// Biblioteca para manipulação de strings (embora não esteja sendo usada de forma extensiva neste arquivo, é comum incluí-la).
#include <string.h>

// Função auxiliar (estática, visível apenas neste arquivo) para alocar memória zerada de forma segura.
static void *xcalloc(size_t count, size_t size) {
    // Tenta alocar 'count' elementos de tamanho 'size' bytes, inicializando com zeros.
    void *ptr = calloc(count, size);
    // Se 'ptr' for NULL, ocorreu falha na alocação de memória.
    if (ptr == NULL) {
        // Exibe mensagem de erro na saída padrão de erro (stderr).
        fprintf(stderr, "Erro de alocacao de memoria.\n");
        // Encerra a execução do programa indicando falha.
        exit(EXIT_FAILURE);
    }
    // Retorna o ponteiro alocado com sucesso.
    return ptr;
}

// Cria um novo nó da Árvore B dinamicamente.
BTreeNo *btree_criar_no(bool leaf) {
    // Aloca memória para um nó BTreeNo usando o auxiliar seguro.
    BTreeNo *no = (BTreeNo *) xcalloc(1, sizeof(BTreeNo));
    // Define se o nó será uma folha ou não, baseado no parâmetro.
    no->leaf = leaf;
    // Inicialmente, o nó é criado vazio, com zero chaves.
    no->key_count = 0;
    // Retorna o nó alocado e inicializado.
    return no;
}

// Inicializa a estrutura da Árvore B, configurando a raiz como nula (árvore vazia).
void btree_inicializar(BTree *tree) {
    // Define a raiz como ponteiro nulo.
    tree->root = NULL;
}

// Função auxiliar interna para realizar o 'split' (divisão) de um nó filho que atingiu a capacidade máxima.
// 'parent' é o nó pai, e 'child_index' é a posição (índice) do nó filho cheio em relação ao pai.
static void split_child(BTreeNo *parent, int child_index) {
    // Ponteiro para o filho cheio que será dividido.
    BTreeNo *full_child = parent->children[child_index];
    // Cria um novo nó irmão à direita, que terá o mesmo status de folha que o filho original.
    BTreeNo *right_sibling = btree_criar_no(full_child->leaf);

    /* O grau mínimo (t) determina o ponto médio. Se t=2, max_keys=3. Mediana no índice 1. */
    // O irmão direito receberá as chaves da metade superior do nó cheio (t - 1 chaves).
    right_sibling->key_count = BTREE_MIN_DEGREE - 1;
    // Copia a chave que estava após a mediana no filho original para o irmão direito.
    // O laço foi substituído no código original por uma simples atribuição para t=2, mas a ideia geral é transferir as chaves.
    right_sibling->keys[0] = full_child->keys[BTREE_MIN_DEGREE];

    // Se o filho cheio não for folha, ele também tem ponteiros de filhos que precisam ser transferidos.
    if (!full_child->leaf) {
        // Laço para copiar os filhos da metade superior para o irmão direito.
        for (int i = 0; i < BTREE_MIN_DEGREE; ++i) {
            // Copia o ponteiro de filho.
            right_sibling->children[i] = full_child->children[i + BTREE_MIN_DEGREE];
            // Remove o ponteiro do nó original (apenas por segurança e limpeza).
            full_child->children[i + BTREE_MIN_DEGREE] = NULL;
        }
    }

    // Identifica a chave mediana, que subirá para o nó pai.
    int median = full_child->keys[BTREE_MIN_DEGREE - 1];
    // Atualiza a contagem de chaves no nó original, que agora fica apenas com a metade inferior (t - 1 chaves).
    full_child->key_count = BTREE_MIN_DEGREE - 1;

    // Desloca os filhos do nó pai uma posição para a direita, abrindo espaço para o novo irmão direito.
    for (int i = parent->key_count; i > child_index; --i) {
        parent->children[i + 1] = parent->children[i];
    }
    // Insere o novo irmão direito no array de filhos do pai.
    parent->children[child_index + 1] = right_sibling;

    // Desloca as chaves do nó pai uma posição para a direita, abrindo espaço para a chave mediana que sobe.
    for (int i = parent->key_count - 1; i >= child_index; --i) {
        parent->keys[i + 1] = parent->keys[i];
    }
    // Insere a chave mediana no nó pai.
    parent->keys[child_index] = median;
    // Incrementa a contagem de chaves do nó pai.
    parent->key_count++;
}

// Função auxiliar recursiva para inserir uma chave em um nó que já sabemos que *não está cheio*.
static void insert_non_full(BTreeNo *node, int key) {
    // Começa analisando da última chave do nó em direção à primeira (da direita para a esquerda).
    int i = node->key_count - 1;

    // Se o nó atual é uma folha, a inserção ocorrerá diretamente nele.
    if (node->leaf) {
        // Desloca as chaves maiores que a nova chave para a direita.
        while (i >= 0 && key < node->keys[i]) {
            node->keys[i + 1] = node->keys[i];
            i--;
        }
        // Insere a nova chave na posição correta, mantendo a ordenação.
        node->keys[i + 1] = key;
        // Incrementa a contagem de chaves neste nó folha.
        node->key_count++;
        return;
    }

    // Se o nó NÃO é folha, precisa encontrar o filho adequado para descer na árvore.
    // Localiza o índice 'i' do filho correto onde a chave deve ser inserida.
    while (i >= 0 && key < node->keys[i]) {
        i--;
    }
    // Corrige o índice do filho (pula para o filho à direita da chave comparada).
    i++;

    // Antes de descer para o filho, verifica se ele está cheio.
    if (node->children[i]->key_count == BTREE_MAX_KEYS) {
        // Se estiver cheio, faz o 'split' (divisão) desse filho.
        split_child(node, i);
        // Após a divisão, a chave mediana subiu. Precisa reavaliar se a chave a ser inserida
        // deve descer no filho da esquerda ou da direita em relação à nova chave inserida no pai.
        if (key > node->keys[i]) {
            i++;
        }
    }
    // Continua a inserção de forma recursiva no filho adequado, que agora com certeza não está cheio.
    insert_non_full(node->children[i], key);
}

// Função principal pública para inserir uma chave na Árvore B.
void btree_inserir(BTree *tree, int key) {
    // Caso especial: a árvore está completamente vazia.
    if (tree->root == NULL) {
        // Cria um novo nó que será a raiz e também uma folha.
        tree->root = btree_criar_no(true);
        // Insere a primeira chave na primeira posição.
        tree->root->keys[0] = key;
        // Define que a raiz possui 1 chave.
        tree->root->key_count = 1;
        return;
    }

    // Verifica se a raiz está completamente cheia.
    // Na Árvore B, o 'split' preventivo garante que o nó a ser inserido nunca esteja cheio ao descer na árvore.
    if (tree->root->key_count == BTREE_MAX_KEYS) {
        // Salva a raiz antiga.
        BTreeNo *old_root = tree->root;
        // Cria uma nova raiz vazia, que NÃO é folha. A árvore ganha um novo nível de altura.
        BTreeNo *new_root = btree_criar_no(false);
        // O primeiro filho da nova raiz será a antiga raiz cheia.
        new_root->children[0] = old_root;
        // Atualiza o ponteiro da árvore para a nova raiz.
        tree->root = new_root;
        // Faz o 'split' da antiga raiz, agora tratada como filho no índice 0.
        split_child(new_root, 0);
    }

    // Agora que sabemos que a raiz definitivamente não está cheia, prosseguimos com a inserção padrão.
    insert_non_full(tree->root, key);
}

// Função auxiliar interna (estática) que realiza a busca em um nó específico da Árvore B de forma recursiva/iterativa.
// Retorna estatísticas de performance e se encontrou a chave.
static BTreeBusca search_in_node(const BTreeNo *node, int key, bool verbose_trace, int depth) {
    // Inicializa as estatísticas com zeros (false/0).
    BTreeBusca stats = {0};
    // Salva a chave alvo da busca nas estatísticas.
    stats.key = key;

    // Ponteiro iterador que percorrerá a árvore a partir do nó inicial.
    const BTreeNo *current = node;
    // Laço que desce na árvore enquanto houver um nó válido.
    while (current != NULL) {
        // Incrementa o número de nós visitados.
        stats.visited_nodes++;

        // Se a busca verbosa (detalhada) estiver ativada, imprime informações do nó atual.
        if (verbose_trace) {
            // Imprime o nível de profundidade e o início do array de chaves.
            printf("Nivel %d -> [", depth);
            for (int j = 0; j < current->key_count; ++j) {
                // Imprime a chave.
                printf("%d", current->keys[j]);
                // Se não for a última chave do nó, adiciona uma vírgula e espaço.
                if (j < current->key_count - 1) {
                    printf(", ");
                }
            }
            // Fecha a representação do nó.
            printf("]\n");
        }

        // Variável de índice para procurar a chave ou o filho adequado dentro do nó atual.
        int i = 0;
        // Percorre linearmente as chaves do nó atual enquanto a chave procurada for maior.
        while (i < current->key_count && key > current->keys[i]) {
            // Incrementa o contador de comparações de chaves.
            stats.key_comparisons++;
            i++;
        }

        // Se 'i' não ultrapassou os limites, significa que 'key' <= current->keys[i] (talvez a tenhamos encontrado ou passado dela).
        if (i < current->key_count) {
            // Conta mais uma comparação para a condição de igualdade abaixo.
            stats.key_comparisons++;
            // Se a chave atual no nó for exatamente a que procuramos:
            if (key == current->keys[i]) {
                // Marca como encontrada nas estatísticas.
                stats.found = true;
                // Salva o ponteiro do nó onde foi encontrada.
                stats.last_node = current;
                // Retorna as estatísticas. Fim da busca!
                return stats;
            }
        }

        // Se chegamos num nó folha e não encontramos a chave, então a chave não existe na árvore.
        if (current->leaf) {
            // Salva o último nó visitado nas estatísticas, útil para relatórios ou para saber onde ela deveria estar.
            stats.last_node = current;
            // Retorna as estatísticas com found=false.
            return stats;
        }

        // Se não for folha, atualiza o ponteiro 'current' para descer para o filho apropriado.
        current = current->children[i];
        // Incrementa a profundidade para o próximo nó.
        depth++;
    }

    // Retorna as estatísticas no caso de a árvore estar anormal ou erro (loop não alcançou a folha adequadamente, ou nó nulo).
    return stats;
}

// Função pública que inicia a busca de uma chave partindo da raiz da Árvore B.
BTreeBusca btree_busca(const BTree *tree, int key, bool verbose_trace) {
    // Inicializa estatísticas base.
    BTreeBusca stats = {0};
    stats.key = key;

    // Se a árvore estiver vazia, não há o que buscar, retorna falso.
    if (tree->root == NULL) {
        return stats;
    }

    // Delega a execução da busca e retorno das estatísticas para a função auxiliar.
    return search_in_node(tree->root, key, verbose_trace, 0);
}

// Função auxiliar interna para imprimir recursivamente a árvore, nivelando por profundidade.
static void print_node_recursive(const BTreeNo *node, int level) {
    // Condição de parada: se o nó for nulo, apenas retorna.
    if (node == NULL) {
        return;
    }

    // Imprime o nível atual e abre as chaves do nó.
    printf("Nivel %d: [", level);
    for (int i = 0; i < node->key_count; ++i) {
        // Imprime o valor da chave.
        printf("%d", node->keys[i]);
        if (i < node->key_count - 1) {
            printf(", ");
        }
    }
    // Fecha as chaves do nó.
    printf("]\n");

    // Se não for um nó folha, chama a impressão recursivamente para todos os seus filhos.
    if (!node->leaf) {
        // O número de filhos válidos é sempre key_count + 1.
        for (int i = 0; i <= node->key_count; ++i) {
            print_node_recursive(node->children[i], level + 1);
        }
    }
}

// Função pública que imprime toda a estrutura visual de níveis da Árvore B na tela.
void btree_imprimir(const BTree *tree) {
    // Caso especial de árvore vazia.
    if (tree->root == NULL) {
        printf("(arvore vazia)\n");
        return;
    }
    // Inicia a recursão pela raiz a partir do nível 0.
    print_node_recursive(tree->root, 0);
}

// Helper didático: imprime o conteúdo de um único nó formatado em uma linha com um rótulo.
void btree_imprimir_no(const BTreeNo *node, const char *label) {
    // Imprime o rótulo antes do array de chaves.
    printf("%s [", label);
    for (int i = 0; i < node->key_count; ++i) {
        printf("%d", node->keys[i]);
        if (i < node->key_count - 1) {
            printf(", ");
        }
    }
    // Finaliza com uma quebra de linha.
    printf("]\n");
}

// Helper didático: insere uma chave num nó preservando a ordem. Ignora o mecanismo de filhos e limite máximo (embora tenha uma checagem).
// Usado exclusivamente em `demos.c` para fins didáticos (ex: demonstrar inserção em nó isolado).
void btree_inserir_chave_ordenada_no(BTreeNo *node, int key) {
    // Verifica se o nó atingiu o máximo de chaves possível para a estrutura.
    if (node->key_count >= BTREE_MAX_KEYS) {
        printf("Aviso: o no ja esta cheio; esta funcao e apenas para demonstracao sem split.\n");
        return;
    }

    // Inicia pelo índice da última chave.
    int i = node->key_count - 1;
    // Empurra as chaves maiores que a nova 'key' para a direita.
    while (i >= 0 && key < node->keys[i]) {
        node->keys[i + 1] = node->keys[i];
        i--;
    }
    // Insere a nova chave no espaço aberto.
    node->keys[i + 1] = key;
    // Aumenta a quantidade total de chaves neste nó.
    node->key_count++;
}

// Helper didático: Força o split (divisão) apenas do nó raiz, sem inserir chaves.
// Usado em demonstrações (`demos.c`) para evidenciar a mecânica do split da raiz.
void btree_split_raiz_exemplo(BTree *tree) {
    // Valida se há uma raiz e se ela tem chaves suficientes para justificar o 'split' simulado.
    if (tree->root == NULL || tree->root->key_count < BTREE_MAX_KEYS) {
        printf("A raiz precisa estar cheia para demonstrar o split.\n");
        return;
    }

    // Salva a referência da raiz antiga.
    BTreeNo *old_root = tree->root;
    // Cria uma nova raiz que se tornará um nó interno (não folha).
    BTreeNo *new_root = btree_criar_no(false);
    // Configura a raiz antiga como primeiro filho da nova raiz.
    new_root->children[0] = old_root;
    // Executa a operação de divisão na raiz antiga, passando o novo pai e o índice do filho.
    split_child(new_root, 0);
    // Atualiza a árvore para apontar para a nova raiz recém-criada (que agora tem uma chave e dois filhos).
    tree->root = new_root;
}

// Função auxiliar interna para liberar a memória de todos os nós recursivamente de baixo para cima.
static void free_recursive(BTreeNo *node) {
    // Caso base: se o nó é nulo, encerra a recursão neste galho.
    if (node == NULL) {
        return;
    }
    // Se o nó não é uma folha, percorre todos os filhos primeiro (pós-ordem).
    if (!node->leaf) {
        // Itera por todos os ponteiros de filhos.
        for (int i = 0; i <= node->key_count; ++i) {
            // Chama a recursão para liberar os filhos antes de liberar o pai.
            free_recursive(node->children[i]);
        }
    }
    // Libera a memória alocada para o nó atual propriamente dito.
    free(node);
}

// Helper didático: destrói (libera memória) a partir de um nó específico.
void btree_destruir_no(BTreeNo *node) {
    // Invoca a função de liberação recursiva, limpando o nó e, se aplicável, seus filhos.
    free_recursive(node);
}

// Função pública para limpar e destruir a Árvore B inteira.
void btree_free(BTree *tree) {
    // Libera recursivamente a partir da raiz.
    free_recursive(tree->root);
    // Para segurança, anula o ponteiro raiz após a liberação.
    tree->root = NULL;
}

// Função auxiliar interna que calcula a altura da árvore recursivamente.
static int height_recursive(const BTreeNo *node) {
    // Se o nó for nulo (árvore ou galho vazio), altura é 0.
    if (node == NULL) {
        return 0;
    }
    // Se for uma folha (caso base da recursão com profundidade), a altura a partir daqui é 1.
    if (node->leaf) {
        return 1;
    }
    // Como a Árvore B é perfeitamente balanceada, todos os caminhos da raiz às folhas têm a mesma altura.
    // Basta descer sempre pelo primeiro filho (índice 0) somando 1 para cada nível.
    return 1 + height_recursive(node->children[0]);
}

// Função pública que retorna a altura da Árvore B.
int btree_altura(const BTree *tree) {
    // Aciona a recursão começando na raiz.
    return height_recursive(tree->root);
}

// Função auxiliar interna para contar o número total de chaves na árvore recursivamente.
static int count_recursive(const BTreeNo *node) {
    // Caso base: nó nulo contribui com 0 chaves.
    if (node == NULL) {
        return 0;
    }
    // Começa o total somando a quantidade de chaves do nó atual.
    int total = node->key_count;
    // Se não for folha, precisamos contar as chaves dos filhos também.
    if (!node->leaf) {
        for (int i = 0; i <= node->key_count; ++i) {
            // Adiciona ao total a contagem recursiva do nó filho atual.
            total += count_recursive(node->children[i]);
        }
    }
    // Retorna o total acumulado.
    return total;
}

// Função pública que retorna a quantidade de chaves armazenadas em toda a Árvore B.
int btree_conta_chaves(const BTree *tree) {
    // Inicia a contagem a partir da raiz.
    return count_recursive(tree->root);
}
