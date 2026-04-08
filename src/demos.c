// Inclui o arquivo de cabeçalho 'demos.h' com as declarações das funções destas demonstrações.
#include "demos.h"

// Inclui o cabeçalho 'btree.h' para ter acesso a toda a estrutura e funções da Árvore B.
#include "btree.h"
// Inclui o cabeçalho 'utils.h' para usar as funções utilitárias (desenho de linha, embaralhar array, busca linear).
#include "utils.h"

// Biblioteca de entrada e saída padrão para imprimir na tela (printf, puts).
#include <stdio.h>
// Biblioteca para usar as funções de alocação de memória (malloc, free) e randômicas (rand, srand).
#include <stdlib.h>
// Biblioteca para medir e manipular tempo, usada para cronometrar a performance do código.
#include <time.h>

// Função auxiliar estática para construir uma pequena árvore B pré-definida com dados fixos para demonstrações.
static void criar_simples_arvore(BTree *tree) {
    // Define um array constante com valores fixos que serão inseridos na árvore.
    const int values[] = {20, 5, 10, 15, 25, 30, 35, 1, 8, 12, 18, 22, 28, 40};
    // Calcula a quantidade de elementos no array (tamanho total em bytes / tamanho do primeiro elemento em bytes).
    const size_t size = sizeof(values) / sizeof(values[0]);
    // Laço que percorre todos os valores do array.
    for (size_t i = 0; i < size; ++i) {
        // Insere o valor atual na Árvore B através da função padrão de inserção.
        btree_inserir(tree, values[i]);
    }
}

// Opção 1 do Menu: Demonstra o mecanismo de busca dentro da Árvore B já povoada.
void busca_arvore_b(void) {
    // Imprime o título da demonstração.
    utils_imprimir_titulo("1 - Exemplo de como a busca funciona na arvore B");

    // Declara uma variável para a Árvore B (neste caso, na pilha de execução).
    BTree tree;
    // Inicializa a árvore (raiz = NULL).
    btree_inicializar(&tree);
    // Popula a árvore com os dados de exemplo usando a função auxiliar definida acima.
    criar_simples_arvore(&tree);

    // Informa ao usuário que a árvore foi montada.
    puts("Arvore montada para a demonstracao:");
    // Imprime a estrutura da árvore na tela.
    btree_imprimir(&tree);
    // Imprime uma linha de separação.
    imprimir_linha();

    // Define dois valores (chaves) que tentaremos buscar (o primeiro existe, o segundo não).
    const int targets[] = {28, 17};
    // Laço para iterar pelas chaves que queremos buscar.
    for (size_t i = 0; i < sizeof(targets) / sizeof(targets[0]); ++i) {
        // Pega a chave alvo da vez.
        int target = targets[i];
        // Imprime qual chave está sendo buscada.
        printf("Buscando a chave %d...\n", target);
        // Executa a busca na árvore. O terceiro parâmetro (true) liga o modo verboso para mostrar os nós visitados.
        BTreeBusca stats = btree_busca(&tree, target, true);
        // Imprime se a chave foi encontrada ou não usando um operador ternário.
        printf("Resultado: %s\n", stats.found ? "ENCONTRADA" : "NAO ENCONTRADA");
        // Imprime quantos nós a busca precisou ler/visitar para terminar.
        printf("Nos visitados: %d\n", stats.visited_nodes);
        // Imprime a quantidade de comparações entre chaves realizadas.
        printf("Comparacoes de chave: %d\n", stats.key_comparisons);
        // Linha divisória.
        imprimir_linha();
    }

    // Libera a memória alocada para os nós da árvore, evitando memory leak (vazamento de memória).
    btree_free(&tree);
}

// Opção 2 do Menu: Demonstra que, ao inserir dados em um nó, as chaves permanecem ordenadas dentro dele.
void insercao_ordenada_no(void) {
    // Imprime o título.
    utils_imprimir_titulo("2 - Insercao ordenada no no da arvore B");

    // Cria e aloca um nó folha solto, sem fazer parte de uma árvore completa.
    BTreeNo *node = btree_criar_no(true);
    // Define um array com valores desordenados a serem inseridos.
    const int values[] = {20, 5, 15};
    // Quantidade de elementos.
    const size_t size = sizeof(values) / sizeof(values[0]);

    // Mensagem explicativa inicial.
    puts("Vamos inserir chaves em um unico no, sem split, para observar a ordenacao interna.");
    // Imprime o estado inicial do nó (vazio).
    btree_imprimir_no(node, "Estado inicial do no:");
    imprimir_linha();

    // Laço para inserir cada valor.
    for (size_t i = 0; i < size; ++i) {
        // Exibe o número que está sendo inserido no momento.
        printf("Inserindo %d...\n", values[i]);
        // Insere o valor no nó simulando apenas a inserção que mantém a ordem.
        btree_inserir_chave_ordenada_no(node, values[i]);
        // Imprime o nó após a inserção para provar que a ordem foi mantida (5, depois 5, 20, depois 5, 15, 20).
        btree_imprimir_no(node, "No apos a insercao:");
        imprimir_linha();
    }

    // Conclusão da demonstração.
    puts("Observe que o no permaneceu ordenado independentemente da ordem de entrada.");

    // Destrói (libera) o nó da memória para evitar vazamento.
    btree_destruir_no(node);
}

// Opção 3 do Menu: Demonstra de forma isolada e explícita como ocorre o Split (divisão) da raiz.
void exemplo_split(void) {
    // Imprime o título.
    utils_imprimir_titulo("3 - Exemplo que demonstra o que e um split");

    // Inicializa uma árvore B.
    BTree tree;
    btree_inicializar(&tree);
    // Cria manualmente o nó raiz da árvore definindo-o como folha.
    tree.root = btree_criar_no(true);

    // Insere valores de forma bruta (sem usar as funções padrão) para lotar a raiz deliberadamente.
    tree.root->keys[0] = 10;
    tree.root->keys[1] = 20;
    tree.root->keys[2] = 30;
    // Força a capacidade para 3 (que no código base com grau mínimo 2, é a capacidade máxima suportada).
    tree.root->key_count = 3;

    // Mostra o estado da árvore (apenas a raiz) antes de dividi-la.
    puts("Estado antes do split:");
    btree_imprimir(&tree);
    imprimir_linha();

    // Mensagens explicativas detalhando o que acontece no 'split'.
    puts("A raiz esta cheia (3 chaves). Ao dividir o no:");
    puts("- a chave mediana sobe para a nova raiz;");
    puts("- as menores ficam no filho da esquerda;");
    puts("- as maiores ficam no filho da direita.");
    imprimir_linha();

    // Chama o helper especial que quebra apenas a raiz em três partes (nova raiz, filho da esquerda, filho da direita).
    btree_split_raiz_exemplo(&tree);

    // Mostra como ficou a árvore agora com 2 níveis.
    puts("Estado apos o split:");
    btree_imprimir(&tree);
    imprimir_linha();

    // Informa que continuaremos a operação inserindo um novo valor (25).
    puts("Agora vamos inserir 25 para mostrar a continuidade da operacao.");
    // Agora usando a inserção normal, a chave 25 será acomodada no filho da direita (junto com o 30).
    btree_inserir(&tree, 25);
    // Imprime o resultado final.
    btree_imprimir(&tree);

    // Libera a memória da árvore.
    btree_free(&tree);
}

// Opção 4 do Menu: Simulação com muitos dados comparando tempo e comparações de uma Busca Linear vs Busca na Árvore B.
void simulacao_eficiencia(void) {
    // Imprime o título da simulação.
    utils_imprimir_titulo("4 - Simulacao completa com volume de dados");

    // Define constantes usando enum: 30 mil dados na árvore, 10 mil buscas a serem testadas.
    enum { DATA_SIZE = 30000, SEARCHES = 10000 };

    // Aloca dois vetores grandes: um com os dados a serem inseridos, e outro com os valores (queries) a serem procurados.
    int *dataset = (int *) malloc(sizeof(int) * DATA_SIZE);
    int *queries = (int *) malloc(sizeof(int) * SEARCHES);

    // Verifica se a alocação falhou por falta de memória.
    if (dataset == NULL || queries == NULL) {
        fprintf(stderr, "Erro de alocacao na simulacao.\n");
        // Libera qualquer vetor que tenha alocado antes de abortar.
        free(dataset);
        free(queries);
        return;
    }

    // Preenche o vetor 'dataset' com valores sequenciais de 1 a 30.000.
    for (int i = 0; i < DATA_SIZE; ++i) {
        dataset[i] = i + 1;
    }
    // Embaralha o vetor para as inserções não serem ordenadas (o pior/melhor cenário da árvore muda se for ordenado). Semente = 42.
    utils_embaralhar_vetor_int(dataset, DATA_SIZE, 42u);

    // Inicializa a Árvore B de teste.
    BTree tree;
    btree_inicializar(&tree);

    // Registra o tempo inicial (marca 0).
    clock_t t0 = clock();
    // Laço inserindo todos os 30 mil dados na Árvore B.
    for (int i = 0; i < DATA_SIZE; ++i) {
        btree_inserir(&tree, dataset[i]);
    }
    // Registra o tempo final da montagem da árvore.
    clock_t t1 = clock();

    // Define uma semente randômica para gerar as queries de busca.
    srand(2026);
    // Preenche o vetor de buscas ('queries') que testaremos contra a árvore e contra o vetor puro.
    for (int i = 0; i < SEARCHES; ++i) {
        // Metade das vezes (índices pares) procuraremos um número que SABEMOS que existe na árvore.
        if (i % 2 == 0) {
            queries[i] = (rand() % DATA_SIZE) + 1; /* existe */
        } else {
            // A outra metade (índices ímpares) procuraremos um número que é maior que 30.000 (logo, que NÃO existe na árvore).
            // Assim testamos como as estruturas se comportam no melhor e pior caso.
            queries[i] = DATA_SIZE + 1 + (rand() % DATA_SIZE); /* nao existe */
        }
    }

    // Variáveis (como long long para suportar números enormes) para acumular os resultados de esforço do programa.
    long long total_linear_comparisons = 0;
    long long total_btree_comparisons = 0;
    long long total_btree_nodes = 0;

    // Registra tempo de início da busca linear (procurar os 10 mil itens em um array comum).
    clock_t linear_start = clock();
    for (int i = 0; i < SEARCHES; ++i) {
        int comparisons = 0;
        // Executa a busca linear para cada query. Salva quantas comparações ocorreram.
        (void) utils_linear_search(dataset, DATA_SIZE, queries[i], &comparisons);
        // Soma as comparações ao total geral do teste linear.
        total_linear_comparisons += comparisons;
    }
    // Tempo de fim da busca linear.
    clock_t linear_end = clock();

    // Registra tempo de início da busca na Árvore B.
    clock_t btree_start = clock();
    for (int i = 0; i < SEARCHES; ++i) {
        // Realiza a busca sem ser verboso (não queremos que imprima nada senão vai travar o console com 10 mil buscas).
        BTreeBusca stats = btree_busca(&tree, queries[i], false);
        // Acumula total de comparações e nós que precisaram ser lidos da memória (visitados).
        total_btree_comparisons += stats.key_comparisons;
        total_btree_nodes += stats.visited_nodes;
    }
    // Tempo de fim da busca na Árvore B.
    clock_t btree_end = clock();

    // Converte a diferença dos tempos em ciclos do processador ('clock_t') para milissegundos reais (double).
    double build_ms = 1000.0 * (double) (t1 - t0) / CLOCKS_PER_SEC;
    double linear_ms = 1000.0 * (double) (linear_end - linear_start) / CLOCKS_PER_SEC;
    double btree_ms = 1000.0 * (double) (btree_end - btree_start) / CLOCKS_PER_SEC;

    // Imprime as características gerais de como foi construída a árvore da simulação.
    printf("Total de dados inseridos: %d\n", DATA_SIZE);
    printf("Total de buscas executadas: %d\n", SEARCHES);
    printf("Tempo de construcao da arvore B: %.2f ms\n", build_ms);
    // Mostra o número de níveis da árvore (demonstração poderosa que com 30k de dados a altura é bem pequena).
    printf("Altura da arvore B: %d\n", btree_altura(&tree));
    // Confirma que os 30 mil dados realmente estão dentro da árvore.
    printf("Quantidade de chaves armazenadas: %d\n", btree_conta_chaves(&tree));
    imprimir_linha();

    // Mostra os resultados efetivos comparativos.
    puts("Comparativo de busca:");
    // Resultado da busca linear: tempo em ms e média de elementos testados a cada busca.
    printf("Busca linear -> tempo: %.2f ms | comparacoes medias: %.2f\n",
           linear_ms,
           (double) total_linear_comparisons / SEARCHES);
    // Resultado da árvore: tempo, comparações médias e, fundamentalmente para banco de dados, blocos/nós em média lidos do HD/Memória.
    printf("Arvore B     -> tempo: %.2f ms | comparacoes medias: %.2f | nos visitados medios: %.2f\n",
           btree_ms,
           (double) total_btree_comparisons / SEARCHES,
           (double) total_btree_nodes / SEARCHES);
    imprimir_linha();

    // Imprime uma rápida mensagem teórica e conclusiva da diferença dos métodos.
    puts("Leitura didatica:");
    puts("- a busca linear percorre a lista ate encontrar ou esgotar os dados;");
    puts("- a arvore B reduz o espaco de busca por blocos de chaves;");
    puts("- com mais dados, a diferenca tende a ficar mais evidente.");

    // Finalização com limpeza de memória da árvore e dos dois grandes vetores de dados e queries alocados no começo.
    btree_free(&tree);
    free(dataset);
    free(queries);
}
