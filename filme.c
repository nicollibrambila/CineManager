#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "filme.h"

int salvarFilmes(Filme *filmes, int quantidade){
    FILE *arqFilmes = fopen(ARQ_FILMES, "w");

    if(arqFilmes == NULL){
        printf("Erro na abertura do arquivo. Fim do programa!\n");
        return 0;
    } else {
        printf("Abertura do arquivo realizada com sucesso!\n");
    }

    fprintf(arqFilmes, "Lista de filmes\n");

    for (int i = 0; i < quantidade; i++){
        fprintf(arqFilmes, "%d Filme:\n", i+1);
        fprintf(arqFilmes, "Codigo: %d\n", filmes[i].codigo);
        fprintf(arqFilmes, "Titulo: %s\n", filmes[i].titulo);
        fprintf(arqFilmes, "Diretor: %s\n", filmes[i].ficha.diretor);
        fprintf(arqFilmes, "Genero: %s\n", filmes[i].ficha.genero);
        fprintf(arqFilmes, "Duracao (min): %d\n", filmes[i].ficha.duracao);

        if (filmes[i].ficha.classificacao == 0){
            fprintf(arqFilmes, "Classificacao: Livre\n");
        } else {
            fprintf(arqFilmes, "Classificacao: +%d anos\n", filmes[i].ficha.classificacao);
        }

        if (filmes[i].status == 1){
            fprintf(arqFilmes, "Status: Em cartaz\n\n");
        } else {
            fprintf(arqFilmes, "Status: Fora de cartaz\n\n");
        }
    }

    fclose(arqFilmes);
    return 1;
}

void carregarFilmes(Filme **filmes, int *quantidade){
    FILE *arqFilmes = fopen(ARQ_FILMES, "r");
    *filmes = NULL;
    *quantidade = 0;

    if (arqFilmes == NULL){
        return;
    }

    char cabecalho[100];
    if(fgets(cabecalho, sizeof (cabecalho), arqFilmes) == NULL){
        fclose(arqFilmes);
        return;
    }

    int numFilme;
    char classifTexto[30];
    char statusTexto[30];
    Filme temp;

    while (fscanf(arqFilmes, "%d Filme:\n", &numFilme) == 1){
        fscanf(arqFilmes, "Codigo: %d\n", &temp.codigo);

        fscanf(arqFilmes, "Titulo:");
        fgetc(arqFilmes);
        fgets(temp.titulo, 100, arqFilmes);
        temp.titulo[strcspn(temp.titulo, "\r\n")] = '\0';

        fscanf(arqFilmes, "Diretor:");
        fgetc(arqFilmes);
        fgets(temp.ficha.diretor, 100, arqFilmes);
        temp.ficha.diretor[strcspn(temp.ficha.diretor, "\r\n")] = '\0';

        fscanf(arqFilmes, "Genero:");
        fgetc(arqFilmes);
        fgets(temp.ficha.genero, 100, arqFilmes);
        temp.ficha.genero[strcspn(temp.ficha.genero, "\r\n")] = '\0';

        fscanf(arqFilmes, "Duracao (min): %d\n", &temp.ficha.duracao);

        fscanf(arqFilmes, "Classificacao:");
        fgetc(arqFilmes);
        fgets(classifTexto, sizeof(classifTexto), arqFilmes);
        classifTexto[strcspn(classifTexto, "\r\n")] = '\0';

        if (strcmp(classifTexto, "Livre") == 0) {
            temp.ficha.classificacao = 0;
        } else if (strcmp(classifTexto, "+6 anos") == 0) {
            temp.ficha.classificacao = 6;
        } else if (strcmp(classifTexto, "+10 anos") == 0) {
            temp.ficha.classificacao = 10;
        } else if (strcmp(classifTexto, "+12 anos") == 0) {
            temp.ficha.classificacao = 12;
        } else if (strcmp(classifTexto, "+14 anos") == 0) {
            temp.ficha.classificacao = 14;
        } else if (strcmp(classifTexto, "+16 anos") == 0) {
            temp.ficha.classificacao = 16;
        } else {
            temp.ficha.classificacao = 18;
        }

        fscanf(arqFilmes, "Status:");
        fgetc(arqFilmes);
        fgets(statusTexto, sizeof(statusTexto), arqFilmes);
        statusTexto[strcspn(statusTexto, "\r\n")] ='\0';

        if (strcmp(statusTexto, "Em cartaz") == 0){
            temp.status = 1;
        } else {
            temp.status = 0;
        }

        Filme *novoVetor = (Filme *) realloc(*filmes, (*quantidade + 1) * sizeof(Filme));
        if (novoVetor == NULL) {
            printf("Erro de alocacao de memoria ao carregar filmes!\n");
            break;
        }

        *filmes = novoVetor;
        (*filmes)[*quantidade] = temp;
        (*quantidade)++;
    }

    fclose(arqFilmes);
}

int cadastrarFilme(Filme **filmes, int *quantidade){
    Filme novo;

    if (*quantidade == 0) {
        novo.codigo = 1;
    } else {
        novo.codigo = (*filmes)[*quantidade - 1].codigo + 1;
    }

    printf("\n === Ficha de cadastro de filme === \n");
    printf("Codigo: %d\n", novo.codigo);

    printf("Titulo: ");
    scanf(" %99[^\n]", novo.titulo);

    printf("Diretor: ");
    scanf(" %99[^\n]", novo.ficha.diretor);

    printf ("Genero: ");
    scanf(" %99[^\n]", novo.ficha.genero);

    do {
        printf("Duracao (minutos): ");
        scanf("%d", &novo.ficha.duracao);
        if (novo.ficha.duracao <= 0){
            printf("Duracao invalida! Digite um valor maior que zero!\n");
        }
    } while (novo.ficha.duracao <=0);

     do {
        printf("\n Classificacao indicativa: \n");
        printf("0  - Livre\n");
        printf("6  - 6 anos\n");
        printf("10 - 10 anos\n");
        printf("12 - 12 anos\n");
        printf("14 - 14 anos\n");
        printf("16 - 16 anos\n");
        printf("18 - 18 anos\n");
        printf("Classificacao: ");
        scanf("%d", &novo.ficha.classificacao);

        if (novo.ficha.classificacao != 0 && novo.ficha.classificacao != 6 && novo.ficha.classificacao != 10 && novo.ficha.classificacao != 12 && novo.ficha.classificacao != 14 && novo.ficha.classificacao != 16 && novo.ficha.classificacao != 18) {

            printf("Classificacao invalida! Insira uma classificacao valida\n");
        }

    } while (novo.ficha.classificacao != 0 && novo.ficha.classificacao != 6 && novo.ficha.classificacao != 10 && novo.ficha.classificacao != 12 && novo.ficha.classificacao != 14 && novo.ficha.classificacao != 16 && novo.ficha.classificacao != 18);


    do {
        printf("\n Status do filme: \n");
        printf("1 - Em cartaz\n");
        printf("0 - Fora de cartaz\n");
        printf("Status: ");
        scanf("%d", &novo.status);

        if (novo.status != 0 && novo.status != 1) {
            printf("Status invalido! Insira um status valido.\n");
        }
    } while (novo.status != 0 && novo.status != 1);

    Filme *temp = (Filme *) realloc(*filmes, (*quantidade + 1) * sizeof(Filme));

    if (temp == NULL){
        printf("Erro de alocacao! Nao foi possivel cadastrar esse filme!\n");
        return 0;
    }

    *filmes = temp;

    (*filmes)[*quantidade] = novo;
    (*quantidade)++;

    printf("\n Filme cadastrado com sucesso!\n");
    printf("Codigo do filme: %d\n", novo.codigo);

    return 1;
}

int obterDuracaoFilme(Filme *filmes, int quantidade, int codigoFilme) {
    if (filmes == NULL) {
        return 0;
    }

    for (int i = 0; i < quantidade; i++) {
        if (filmes[i].codigo == codigoFilme) {
            return filmes[i].ficha.duracao;
        }
    }

    return 0;
}

void exibirFilme(Filme f){
    printf("Codigo: %d | Titulo: %s | Diretor: %s | Genero: %s | %d min | Classificacao: ", f.codigo, f.titulo, f.ficha.diretor, f.ficha.genero, f.ficha.duracao);

    if (f.ficha.classificacao == 0){
        printf("Livre");
    } else {
        printf("+%d anos", f.ficha.classificacao);
    }

    printf(" | Status: ");

     if (f.status == 0){
        printf("Fora de cartaz\n");
    } else {
        printf("Em cartaz\n");
    }
}

void listarFilmes(Filme *filmes, int quantidade){
    if (quantidade == 0){
        printf("\nNenhum filme cadastrado no momento!\n");
        return;
    }

    printf("\n=== Lista de filmes (%d) ===\n", quantidade);
    for (int i = 0; i < quantidade; i++){
        exibirFilme(filmes[i]);
    }
}

Filme* buscarFilmePorCodigo(Filme *filmes, int quantidade, int codigo){
    Filme *ptr = filmes;
    for (int i = 0; i < quantidade; i++){
        if ((ptr + i )->codigo == codigo){
            return (ptr + i);
        }
    }
    printf("\nFilme com o codigo %d nao encontrado!\n", codigo);
    return NULL;
}

void buscarFilmePorTitulo(Filme *filmes, int quantidade){
    if (quantidade == 0){
        printf("\nNenhum filme cadastrado para buscar!\n");
        return;
    }
    char termo[100];
    int encontrados = 0;
    printf("Digite o titulo do filme: ");
    scanf(" %99[^\n]", termo);

    printf("\n=== Resultados da busca ===\n");
    for (int i = 0; i < quantidade; i++){
        if (strstr(filmes[i].titulo, termo) != NULL){
            exibirFilme(filmes[i]);
            encontrados++;
        }
    }

    if (encontrados == 0){
        printf("Nenhum filme encontrado com o termo '%s'!\n", termo);
    }
}

void editarFilme(Filme *f){
    if (f == NULL){
        return;
    }

    int opcao;

    do {
        printf("\n=== Editando filme: %s (codigo: %d) ===\n", f->titulo, f->codigo);
        exibirFilme(*f);
        printf("\nO que deseja alterar?\n");
        printf("1 - Titulo\n");
        printf("2 - Diretor\n");
        printf("3 - Genero\n");
        printf("4 - Duracao\n");
        printf("5 - Classificacao indicativa\n");
        printf("6 - Status\n");
        printf("0 - Concluir edicao\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                printf("Novo Titulo: ");
                scanf(" %99[^\n]", f->titulo);
                printf("Titulo atualizado!\n");
                break;

            case 2:
                printf("Novo Diretor: ");
                scanf(" %99[^\n]", f->ficha.diretor);
                printf("Diretor atualizado!\n");
                break;

            case 3:
                printf("Novo Genero: ");
                scanf(" %99[^\n]", f->ficha.genero);
                printf("Genero atualizado!\n");
                break;

            case 4:
                do {
                    printf("Nova Duracao (minutos): ");
                    scanf("%d", &f->ficha.duracao);
                    if (f->ficha.duracao <= 0) {
                        printf("Duracao invalida! Digite um valor maior que zero!\n");
                    }
                } while (f->ficha.duracao <= 0);
                printf("Duracao atualizada!\n");
                break;

            case 5:
                do {
                    printf("\nClassificacao indicativa:\n");
                    printf("0  - Livre\n");
                    printf("6  - 6 anos\n");
                    printf("10 - 10 anos\n");
                    printf("12 - 12 anos\n");
                    printf("14 - 14 anos\n");
                    printf("16 - 16 anos\n");
                    printf("18 - 18 anos\n");
                    printf("Nova Classificacao: ");
                    scanf("%d", &f->ficha.classificacao);

                    if (f->ficha.classificacao != 0 && f->ficha.classificacao != 6 && f->ficha.classificacao != 10 && f->ficha.classificacao != 12 && f->ficha.classificacao != 14 && f->ficha.classificacao != 16 && f->ficha.classificacao != 18) {
                        printf("Classificacao invalida! Insira uma classificacao valida\n");
                    }
                } while (f->ficha.classificacao != 0 && f->ficha.classificacao != 6 && f->ficha.classificacao != 10 && f->ficha.classificacao != 12 && f->ficha.classificacao != 14 && f->ficha.classificacao != 16 && f->ficha.classificacao != 18);
                printf("Classificacao atualizada!\n");
                break;

            case 6:
                do {
                    printf("\nStatus do filme:\n");
                    printf("1 - Em cartaz\n");
                    printf("0 - Fora de cartaz\n");
                    printf("Novo Status: ");
                    scanf("%d", &f->status);

                    if (f->status != 0 && f->status != 1) {
                        printf("Status invalido! Insira um status valido.\n");
                    }
                } while (f->status != 0 && f->status != 1);
                printf("Status atualizado!\n");
                break;

            case 0:
                printf("Edicao concluida!\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }
    } while (opcao != 0);
}

int contarFilmesEmCartaz(Filme *filmes, int quantidade, int indice){
    if (indice >= quantidade){
        return 0;
    }
    if (filmes[indice].status == 1){
        return 1 + contarFilmesEmCartaz(filmes, quantidade, indice + 1);
    } else {
        return contarFilmesEmCartaz(filmes, quantidade, indice + 1);
    }
}

