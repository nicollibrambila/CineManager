#include <stdio.h>
#include <stdlib.h>
#include "filme.h"

int cadastrarFilme(Filme **filmes, int *quantidade){
    Filme novo;

    novo.codigo = *quantidade + 1;

    printf("\n === Ficha de cadastro de filme === \n");
    printf("Codigo: %d\n", novo.codigo);
    printf("Titulo: ");
    scanf(" %[^\n]", novo.titulo);
    printf ("Genero: ");
    scanf(" %[^\n]", novo.genero);
    printf("Duracao (minutos): ");
    scanf("%d", &novo.duracao);

     do {
        printf("\n Classificacao indicativa: \n");
        printf("0  - Livre\n");
        printf("6  - 6 anos\n");
        printf("10 - 10 anos\n");
        printf("12 - 12 anos\n");
        printf("14 - 14 anos\n");
        printf("16 - 16 anos\n");
        printf("18 - 18 anos\n");
        printf("Classificacaoo: ");
        scanf("%d", &novo.classificacao);

        if (novo.classificacao != 0 && novo.classificacao != 6 && novo.classificacao != 10 && novo.classificacao != 12 && novo.classificacao != 14 && novo.classificacao != 16 && novo.classificacao != 18) {

            printf("Classificacao invalida! Insira uma classificacao valida\n");
        }

    } while (novo.classificacao != 0 && novo.classificacao != 6 && novo.classificacao != 10 && novo.classificacao != 12 && novo.classificacao != 14 && novo.classificacao != 16 && novo.classificacao != 18);


    do {
        printf("\n Status do filme: \n");
        printf("1 - Em cartaz\n");
        printf("0 - Fora de cartaz\n");
        printf("Status: ");
        scanf("%d", &novo.status);

        if (novo.status != 0 && novo.status != 1) {
            printf("Status invalido! Insira uma status valido.\n");
        }
    } while (novo.status != 0 && novo.status != 1);

    Filme *temp = realloc (*filmes, (*quantidade + 1) * sizeof(Filme));

    if (temp == NULL){
        printf("Erro de alocacao! Não foi possivel cadastrar esse filme!\n");
        return 0;

    }

    *filmes = temp;

    (*filmes)[*quantidade] = novo;
    (*quantidade)++;

    printf("\n Filme cadastrado com sucesso!\n");
    printf("Codigo do filme: %d\n", novo.codigo);

    return 1;
}

