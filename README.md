# Disciplina: Estruturas, Pesquisa e Ordenacao de Dados
**Ciclo:** 51  
**Professor:** Edson Orivaldo Lessa Junior  
**Tema:** Árvores B

## Estrutura do projeto

```text
btree_clion_project/
├── CMakeLists.txt
├── README.md
├── include/
│   ├── btree.h
│   ├── demos.h
│   └── utils.h
└── src/
    ├── btree.c
    ├── demos.c
    ├── main.c
    └── utils.c
```

## O que o menu executa

### 1. Exemplo de como a busca funciona na árvore B
- monta uma árvore B com vários valores;
- imprime a árvore por nível;
- executa buscas com rastreamento do caminho percorrido;
- mostra quantidade de nós visitados e comparações realizadas.

### 2. Inserção ordenada no nó na árvore B
- mostra, isoladamente, como um único nó mantém as chaves em ordem;
- útil para explicar o conceito antes de falar de split.

### 3. Exemplo que demonstra o que é um split
- parte de uma raiz cheia;
- executa a divisão do nó;
- mostra a mediana subindo e os dois filhos resultantes.

### 4. Simulação completa com volume de dados que mostra a eficiência
- insere **30.000** chaves;
- executa **10.000** buscas;
- compara busca linear em vetor com busca em árvore B;
- mostra tempo, comparações médias e nós visitados.

## Observação didática importante

O projeto usa uma **árvore B com grau mínimo 2**, isto é:
- até **3 chaves por nó**;
- até **4 filhos por nó**.

Essa escolha deixa o exemplo visualmente menor e mais fácil de explicar em aula.

## Como abrir no CLion

1. Abra o CLion.
2. Escolha **Open**.
3. Selecione a pasta `btree_clion_project`.
4. O CLion reconhecerá o `CMakeLists.txt`.
5. Compile e execute o alvo `aula7_arvore_b`.

## Sugestão de uso na aula

- Comece pela opção **2** para mostrar ordenação interna do nó.
- Em seguida, use a opção **3** para mostrar o split.
- Depois, rode a opção **1** para explicar busca por intervalos.
- Feche com a opção **4** para comparar com a busca linear e discutir eficiência.
