// Inclui o cabeçalho 'demos.h' que contém as declarações das funções de demonstração da Árvore B.
#include "include/demos.h"
// Inclui o cabeçalho 'utils.h' que possui funções utilitárias, como para desenhar o menu.
#include "include/utils.h"

// Inclui a biblioteca padrão de entrada e saída, necessária para usar printf, puts e scanf.
#include <stdio.h>

// Função estática (acessível apenas neste arquivo) que imprime o menu de opções na tela.
static void exibir_menu(void) {
    // Chama a função utilitária para imprimir o título do projeto.
    utils_imprimir_titulo("Projeto em C - Aula 7 - Arvore B");
    // Exibe a mensagem pedindo para o usuário escolher uma opção.
    puts("Escolha uma opcao:");
    // Exibe a opção 1: Demonstração da busca em uma Árvore B.
    puts("1 - Exemplo de como a busca funciona na arvore B");
    // Exibe a opção 2: Demonstração da inserção ordenada de chaves em um nó da Árvore B.
    puts("2 - Insercao ordenada no no na arvore B");
    // Exibe a opção 3: Demonstração de um 'split' (divisão de nó) quando o nó atinge a capacidade máxima.
    puts("3 - Exemplo que demonstra o que e um split");
    // Exibe a opção 4: Simulação de eficiência usando uma grande quantidade de dados na Árvore B.
    puts("4 - Simulacao completa com volume de dados que mostra a eficiencia");
    // Exibe a opção 0 para encerrar o programa.
    puts("0 - Sair");
    // Imprime uma linha separadora para melhorar a visualização do menu.
    imprimir_linha();
    // Imprime o texto "Opcao: " aguardando a entrada do usuário ao lado, sem quebrar a linha.
    printf("Opcao: ");
}

// Função principal do programa em C, onde a execução começa.
int main(void) {
    // Variável que irá armazenar a opção escolhida pelo usuário; inicializada com -1.
    int opcao = -1;

    // Inicia um laço 'do-while', garantindo que o menu seja exibido ao menos uma vez.
    do {
        // Chama a função definida acima para desenhar o menu na tela.
        exibir_menu();

        // Lê a opção digitada pelo usuário usando scanf.
        // scanf retorna o número de itens lidos com sucesso. Se não for 1, a entrada é inválida (ex: uma letra).
        if (scanf("%d", &opcao) != 1) {
            // Imprime mensagem de erro na saída de erro (stderr) informando entrada inválida.
            fprintf(stderr, "Entrada invalida. Encerrando.\n");
            // Retorna 1 para o sistema operacional, indicando que o programa terminou com erro.
            return 1;
        }

        // Imprime uma linha em branco (pula uma linha) após o usuário inserir a opção.
        puts("");

        // Verifica o valor da variável 'opcao' para determinar qual função executar.
        switch (opcao) {
            // Caso o usuário tenha digitado 1:
            case 1:
                // Chama a função que demonstra como a busca na Árvore B funciona.
                busca_arvore_b();
                // Sai do bloco switch.
                break;
            // Caso o usuário tenha digitado 2:
            case 2:
                // Chama a função que demonstra a inserção ordenada dentro de um nó da Árvore B.
                insercao_ordenada_no();
                // Sai do bloco switch.
                break;
            // Caso o usuário tenha digitado 3:
            case 3:
                // Chama a função que demonstra como ocorre o 'split' (divisão) de um nó.
                exemplo_split();
                // Sai do bloco switch.
                break;
            // Caso o usuário tenha digitado 4:
            case 4:
                // Chama a simulação completa para mostrar a eficiência de buscas na Árvore B.
                simulacao_eficiencia();
                // Sai do bloco switch.
                break;
            // Caso o usuário tenha digitado 0:
            case 0:
                // Imprime mensagem de encerramento do programa.
                puts("Encerrando o projeto.\n");
                // Sai do bloco switch.
                break;
            // Caso o usuário digite um número que não é nenhuma das opções listadas:
            default:
                // Avisa que a opção é inválida e o menu será reexibido.
                puts("Opcao invalida.\n");
                // Sai do bloco switch.
                break;
        }

        // Se o usuário não escolheu a opção de sair (0), pausa a execução antes de reexibir o menu.
        if (opcao != 0) {
            // Imprime uma linha para separar o conteúdo.
            imprimir_linha();
            // Pede para o usuário pressionar ENTER para continuar.
            puts("Pressione ENTER para voltar ao menu...");
            // O primeiro getchar() consome o caractere de nova linha '\n' deixado pelo scanf anterior.
            getchar();
            // O segundo getchar() espera efetivamente que o usuário pressione ENTER para prosseguir.
            getchar();
        }
    // O laço se repete desde que a opção escolhida não seja 0 (Sair).
    } while (opcao != 0);

    // Retorna 0 para o sistema operacional, indicando que o programa terminou com sucesso.
    return 0;
}
