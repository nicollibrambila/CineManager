#include <stdio.h>
#include <stdlib.h>

#include "menu.h"

static int lerOpcaoPrincipal(void){
    int valor, c;
    while(1){
        printf("Escolha uma opcao: ");
        if (scanf("%d", &valor) == 1){
            while ((c = getchar()) != '\n' && c != EOF){}
            return valor;
        }
        printf("Entrada invalida! Digite um numero inteiro.\n");
        while ((c = getchar()) != '\n' && c != EOF){}
    }
}

int main(void) {
    Filme *filmes = NULL;
    int qtdFilmes = 0;

    Sala *salas = NULL;
    int qtdSalas = 0;

    Sessao *sessoes = NULL;
    int qtdSessoes = 0;

    Ingresso *ingressos = NULL;
    int qtdIngressos = 0;

    carregarFilmes(&filmes, &qtdFilmes);
    carregarSalas(&salas, &qtdSalas);
    carregarSessoes(&sessoes, &qtdSessoes);
    carregarIngressos(&ingressos, &qtdIngressos);

    sincronizarTodasSessoes(sessoes, qtdSessoes, ingressos, qtdIngressos);

    printf("================================================\n");
    printf("        SISTEMA DE GESTAO DE CINEMA\n");
    printf("================================================\n");
    printf("Dados carregados: %d filme(s) | %d sala(s) | %d sessao(oes) | %d ingresso(s)\n", qtdFilmes, qtdSalas, qtdSessoes, qtdIngressos);

    int opcao;
    do {
        printf("\n================ MENU PRINCIPAL ================\n");
        printf("1 - Gerenciar Filmes\n");
        printf("2 - Gerenciar Salas\n");
        printf("3 - Gerenciar Sessoes\n");
        printf("4 - Venda de Ingressos\n");
        printf("5 - Relatorios\n");
        printf("0 - Salvar e Sair\n");
        printf("================================================\n");

        opcao = lerOpcaoPrincipal();

        switch (opcao) {
            case 1:
                menuFilmes(&filmes, &qtdFilmes);
                break;

            case 2:
                menuSalas(&salas, &qtdSalas, sessoes, qtdSessoes);
                break;

            case 3:
                menuSessoes(&sessoes, &qtdSessoes, filmes, qtdFilmes, salas, qtdSalas, ingressos, qtdIngressos);
                break;

            case 4:
                menuVendaIngressos(sessoes, qtdSessoes, filmes, qtdFilmes, &ingressos, &qtdIngressos);
                break;

            case 5:
                menuRelatorios(filmes, qtdFilmes, sessoes, qtdSessoes, ingressos, qtdIngressos);
                break;

            case 0:
                salvarFilmes(filmes, qtdFilmes);
                salvarSalas(salas, qtdSalas);
                salvarSessoes(sessoes, qtdSessoes);
                salvarIngressos(ingressos, qtdIngressos);
                printf("Dados salvos com sucesso. Encerrando o sistema...\n");
                break;

            default:
                printf("Opcao invalida!\n");
                break;
        }
    } while (opcao != 0);

    free(filmes);
    free(salas);
    free(sessoes);
    free(ingressos);

    return 0;
}
