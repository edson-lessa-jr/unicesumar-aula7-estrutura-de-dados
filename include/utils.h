// Evita múltiplas inclusões do arquivo de cabeçalho 'utils.h' (Header Guard).
#ifndef UTILS_H
// Define o macro UTILS_H indicando que o arquivo já foi incluído pelo compilador.
#define UTILS_H

// Inclui a biblioteca 'stddef.h' para usar o tipo genérico size_t, usado como tamanho.
#include <stddef.h>

// Função auxiliar que imprime uma linha horizontal no console, útil como divisória entre as seções do menu.
void imprimir_linha(void);

// Função auxiliar que imprime um texto centralizado ou destacado dentro de um bloco, usando a linha divisória.
// O parâmetro 'title' é um ponteiro para a string (texto) do título.
void utils_imprimir_titulo(const char *title);

// Função auxiliar que embaralha aleatoriamente (shuffle) os elementos de um array de inteiros.
// É útil para criar um conjunto de dados aleatório para testes de inserção.
// O ponteiro 'array' aponta para o array, 'size' define a quantidade de elementos, e a 'seed' é o número para inicializar a aleatoriedade (gerador pseudo-aleatório).
void utils_embaralhar_vetor_int(int *array, size_t size, unsigned int seed);

// Função auxiliar que realiza a busca linear tradicional num array de inteiros (visitando um elemento por vez, do primeiro ao último).
// Retorna a posição (índice) se o número 'key' foi encontrado no 'array' de tamanho 'size', caso contrário, -1.
// O parâmetro 'comparisons' é um ponteiro de inteiro onde a função salva quantas comparações no total foram feitas.
int utils_linear_search(const int *array, size_t size, int key, int *comparisons);

// Fecha a condição de diretiva de pré-processador iniciada no início deste arquivo.
#endif
