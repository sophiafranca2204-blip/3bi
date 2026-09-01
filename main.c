#include <stdio.h>
#include <stdlib.h>
#include "pessoa.h"

// Protótipos das funções auxiliares do menu (locais da main.c)
static void exibirMenu(void);
static int lerOpcao(void);

int main(void) {
    TListaPessoas lista;
    inicializarLista(&lista);
    carregarArquivo(&lista); //Para recuperar os dados salvos anteriormente

    int opcao;

    do {
        exibirMenu();
        opcao = lerOpcao();

        switch (opcao) {
            case 1: {
                printf("\n--- Cadastrar Pessoa ---\n");
                TPessoa nova = lerPessoa();
                
                if( adicionarPessoa(&lista, nova)){
                    salvarArquivo(&lista);
                    printf("Pessoa cadastrada com sucesso.\n");
                }
                break;
            }
            case 2:
                listarPessoas(&lista);
                break;

            case 3:
                excluirPessoa(&lista);
                salvarArquivo(&lista);
                break;

            case 4:
                editarPessoa(&lista);
                salvarArquivo(&lista);
                break;

            case 0:
                salvarArquivo(&lista);
                printf("\nEncerrando o programa...\n");
                break;

            default:
                printf("\nOpcao invalida! Tente novamente.\n");
                break;
        }

    } while (opcao != 0);

    salvarArquivo(&lista);

    // Garante que a memória seja liberada ao fechar o programa
    destruirLista(&lista);

    return 0;
}

// --- FUNÇÕES DE INTERFACE DO MENU ---

static void exibirMenu(void) {
    printf("\n=============================\n");
    printf("     SISTEMA DE CADASTRO     \n");
    printf("=============================\n");
    printf("1. Cadastrar Pessoa\n");
    printf("2. Listar Pessoas\n");
    printf("3. Remover Pessoa\n");
    printf("4. Editar Pessoa\n");
    printf("0. Sair\n");
    printf("-----------------------------\n");
    printf("Escolha uma opcao: ");
}

static int lerOpcao(void) {
    int opcao;
    
    if (scanf("%d", &opcao) != 1) {
        opcao = -1; // Retorna opção inválida se o usuário digitar letras
    }

    // Limpa o '\n' solto pelo scanf para não travar leituras futuras de texto
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    return opcao;
}