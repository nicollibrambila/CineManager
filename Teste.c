#include <stdio.h>
#include <stdlib.h>
#include "filme.h"

int main() {

    Filme *filmes = NULL;

    int quantidadeFilmes = 0;
    int opcao;

    do {
        printf("\n============================\n");
        printf("       CINEMANAGER\n");
        printf("============================\n");
        printf("1 - Cadastrar filme\n");
        printf("2 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {

            case 1:
                cadastrarFilme(
                    &filmes,
                    &quantidadeFilmes
                );
                break;

            case 2:
                printf("\nEncerrando o sistema...\n");
                break;

            default:
                printf("\nOpcao invalida!\n");
        }

    } while (opcao != 2);

    free(filmes);

    return 0;
}
