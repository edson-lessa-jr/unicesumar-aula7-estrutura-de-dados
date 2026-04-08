// Inclui o cabeçalho com as declarações das funções utilitárias presentes neste arquivo.
#include "utils.h"

// Biblioteca de entrada e saída padrão, usada para a função puts.
#include <stdio.h>
// Biblioteca utilitária padrão, usada para funções de números pseudoaleatórios (rand, srand).
#include <stdlib.h>

// Função que imprime uma linha horizontal no console, servindo como separador visual.
void imprimir_linha(void) {
    // Usa 'puts' para imprimir a string seguida automaticamente de uma quebra de linha ('\n').
    puts("------------------------------------------------------------");
}

// Função que imprime um texto de forma destacada, com linhas horizontais acima e abaixo.
void utils_imprimir_titulo(const char *title) {
    // Imprime a linha separadora superior.
    imprimir_linha();
    // Imprime o texto do título passado por parâmetro.
    puts(title);
    // Imprime a linha separadora inferior.
    imprimir_linha();
}

// Função que embaralha os elementos de um array de inteiros utilizando o algoritmo Fisher-Yates.
void utils_embaralhar_vetor_int(int *array, size_t size, unsigned int seed) {
    // Inicializa o gerador de números aleatórios com a 'seed' fornecida.
    // Usar uma semente específica garante que o embaralhamento seja o mesmo em diferentes execuções (útil para testes reprodutíveis).
    srand(seed);

    // Se o array tiver menos de 2 elementos, não há o que embaralhar.
    if (size < 2) {
        return;
    }

    // Laço começa do último elemento e vai até o segundo elemento (índice 1).
    for (size_t i = size - 1; i > 0; --i) {
        // Gera um índice aleatório 'j' entre 0 e 'i' (inclusive).
        size_t j = (size_t) (rand() % (int) (i + 1));

        // Troca o elemento na posição 'i' com o elemento na posição 'j' gerada aleatoriamente.
        // Armazena o valor atual de array[i] em uma variável temporária.
        int tmp = array[i];
        // Substitui o valor em array[i] pelo valor em array[j].
        array[i] = array[j];
        // Substitui o valor em array[j] pelo valor temporário salvo.
        array[j] = tmp;
    }
}

// Função que realiza uma busca linear (sequencial) em um array de inteiros.
// Conta também o número de comparações realizadas, útil para medir eficiência.
int utils_linear_search(const int *array, size_t size, int key, int *comparisons) {
    // Variável local para contar as comparações efetuadas.
    int local_comparisons = 0;

    // Percorre cada elemento do array do início ao fim (índice 0 até size - 1).
    for (size_t i = 0; i < size; ++i) {
        // Incrementa o contador de comparações, pois iremos realizar uma comparação abaixo.
        local_comparisons++;

        // Verifica se o elemento atual do array é igual à chave que estamos buscando.
        if (array[i] == key) {
            // Se o ponteiro 'comparisons' não for nulo (ou seja, se o chamador da função estiver interessado nesse dado),
            if (comparisons != NULL) {
                // Atualiza o valor apontado por 'comparisons' com a quantidade de comparações locais feitas.
                *comparisons = local_comparisons;
            }
            // Retorna o índice onde o elemento foi encontrado (converte para 'int' pois índices em C usam size_t).
            return (int) i;
        }
    }

    // Se o laço terminar e a chave não for encontrada, atualiza o ponteiro 'comparisons' (se não for nulo).
    if (comparisons != NULL) {
        // O número de comparações nesse caso será igual ao tamanho do array (percorreu tudo).
        *comparisons = local_comparisons;
    }

    // Retorna -1 para indicar que a chave não foi encontrada no array.
    return -1;
}
