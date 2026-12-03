#include <stdio.h>
#include <stdlib.h>
#include "menu.h"

static void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static int lerInteiro(const char *mensagem) {
    int valor;
    while (1) {
        printf("%s", mensagem);
        if (scanf("%d", &valor) == 1) {
            limparBuffer();
            return valor;
        }
        printf("Entrada invalida! Digite um numero inteiro.\n");
        limparBuffer();
    }
}

void menuFilmes(Filme **filmes, int *qtdFilmes) {
    int opcao;

    do {
        printf("\n================ MENU DE FILMES ================\n");
        printf("1 - Cadastrar filme\n");
        printf("2 - Listar filmes\n");
        printf("3 - Buscar filme por codigo\n");
        printf("4 - Buscar filme por titulo\n");
        printf("5 - Editar filme\n");
        printf("6 - Contar filmes em cartaz\n");
        printf("0 - Voltar ao menu principal\n");
        printf("================================================\n");

        opcao = lerInteiro("Escolha uma opcao: ");

        switch (opcao) {
            case 1:
                if (cadastrarFilme(filmes, qtdFilmes)) {
                    salvarFilmes(*filmes, *qtdFilmes);
                }
                break;

            case 2:
                listarFilmes(*filmes, *qtdFilmes);
                break;

            case 3: {
                int codigo = lerInteiro("Digite o codigo do filme: ");
                Filme *f = buscarFilmePorCodigo(*filmes, *qtdFilmes, codigo);
                if (f != NULL) {
                    exibirFilme(*f);
                }
                break;
            }

            case 4:
                buscarFilmePorTitulo(*filmes, *qtdFilmes);
                break;

            case 5: {
                int codigo = lerInteiro("Digite o codigo do filme para editar: ");
                Filme *f = buscarFilmePorCodigo(*filmes, *qtdFilmes, codigo);
                if (f != NULL) {
                    editarFilme(f);
                    salvarFilmes(*filmes, *qtdFilmes);
                }
                break;
            }

            case 6: {
                int emCartaz = contarFilmesEmCartaz(*filmes, *qtdFilmes, 0);
                printf("Total de filmes em cartaz: %d\n", emCartaz);
                break;
            }

            case 0:
                break;

            default:
                printf("Opcao invalida!\n");
                break;
        }
    } while (opcao != 0);
}

void menuSalas(Sala **salas, int *qtdSalas, Sessao *sessoes, int qtdSessoes) {
    int opcao;

    do {
        printf("\n================ MENU DE SALAS =================\n");
        printf("1 - Cadastrar sala\n");
        printf("2 - Listar salas\n");
        printf("3 - Buscar sala por numero\n");
        printf("4 - Exibir mapa da sala\n");
        printf("5 - Gerenciar assentos em manutencao\n");
        printf("6 - Editar sala\n");
        printf("0 - Voltar ao menu principal\n");
        printf("================================================\n");

        opcao = lerInteiro("Escolha uma opcao: ");

        switch (opcao) {
            case 1:
                if (cadastrarSala(salas, qtdSalas)) {
                    salvarSalas(*salas, *qtdSalas);
                }
                break;

            case 2:
                listarSalas(*salas, *qtdSalas);
                break;

            case 3: {
                int numero = lerInteiro("Digite o numero da sala: ");
                Sala *s = buscarSalaPorNumero(*salas, *qtdSalas, numero);
                if (s != NULL) {
                    exibirSala(*s);
                }
                break;
            }

            case 4: {
                int numero = lerInteiro("Digite o numero da sala: ");
                Sala *s = buscarSalaPorNumero(*salas, *qtdSalas, numero);
                if (s != NULL) {
                    exibirMapaSala(*s);
                }
                break;
            }

            case 5: {
                int numero = lerInteiro("Digite o numero da sala: ");
                Sala *s = buscarSalaPorNumero(*salas, *qtdSalas, numero);
                if (s != NULL) {
                    gerenciarAssentosManutencao(s);
                    salvarSalas(*salas, *qtdSalas);
                    sincronizarManutencaoSalaNasSessoes(*s, sessoes, qtdSessoes);
                }
                break;
            }

            case 6: {
                int numero = lerInteiro("Digite o numero da sala para editar: ");
                Sala *s = buscarSalaPorNumero(*salas, *qtdSalas, numero);
                if (s != NULL) {
                    editarSala(s);
                    salvarSalas(*salas, *qtdSalas);
                    sincronizarManutencaoSalaNasSessoes(*s, sessoes, qtdSessoes);
                }
                break;
            }

            case 0:
                break;

            default:
                printf("Opcao invalida!\n");
                break;
        }
    } while (opcao != 0);
}

void menuSessoes(Sessao **sessoes, int *qtdSessoes, Filme *filmes, int qtdFilmes, Sala *salas, int qtdSalas, Ingresso *ingressos, int qtdIngressos) {
    int opcao;

    do {
        printf("\n=============== MENU DE SESSOES ================\n");
        printf("1 - Cadastrar sessao\n");
        printf("2 - Listar sessoes\n");
        printf("3 - Buscar sessao por codigo\n");
        printf("4 - Exibir mapa de assentos da sessao\n");
        printf("5 - Editar sessao\n");
        printf("0 - Voltar ao menu principal\n");
        printf("================================================\n");

        opcao = lerInteiro("Escolha uma opcao: ");

        switch (opcao) {
            case 1:
                if (cadastrarSessao(sessoes, qtdSessoes, filmes, qtdFilmes, salas, qtdSalas)) {
                    salvarSessoes(*sessoes, *qtdSessoes);
                }
                break;

            case 2:
                listarSessoes(*sessoes, *qtdSessoes, filmes, qtdFilmes);
                break;

            case 3: {
                int codigo = lerInteiro("Digite o codigo da sessao: ");
                Sessao *ses = buscarSessaoPorCodigo(*sessoes, *qtdSessoes, codigo);
                if (ses != NULL) {
                    exibirSessao(*ses, filmes, qtdFilmes);
                }
                break;
            }

            case 4: {
                int codigo = lerInteiro("Digite o codigo da sessao: ");
                Sessao *ses = buscarSessaoPorCodigo(*sessoes, *qtdSessoes, codigo);
                if (ses != NULL) {
                    sincronizarMapaSessaoComIngressos(ses, ingressos, qtdIngressos);
                    exibirMapaSessao(*ses);
                }
                break;
            }

            case 5: {
                int codigo = lerInteiro("Digite o codigo da sessao para editar: ");
                Sessao *ses = buscarSessaoPorCodigo(*sessoes, *qtdSessoes, codigo);
                if (ses != NULL) {
                    editarSessao(ses, *sessoes, *qtdSessoes, filmes, qtdFilmes);
                    salvarSessoes(*sessoes, *qtdSessoes);
                }
                break;
            }

            case 0:
                break;

            default:
                printf("Opcao invalida!\n");
                break;
        }
    } while (opcao != 0);
}

void menuVendaIngressos(Sessao *sessoes, int qtdSessoes, Filme *filmes, int qtdFilmes, Ingresso **ingressos, int *qtdIngressos) {
    int opcao;

    do {
        printf("\n========================================\n");
        printf("        MENU - VENDA DE INGRESSOS       \n");
        printf("========================================\n");
        printf("Ingressos ativos no sistema: %d\n",
               contarIngressosAtivos(*ingressos, *qtdIngressos, 0));
        printf("----------------------------------------\n");
        printf("1 - Vender ingresso\n");
        printf("2 - Cancelar ingresso\n");
        printf("3 - Consultar comprovante por codigo\n");
        printf("4 - Listar todos os ingressos\n");
        printf("5 - Listar ingressos por sessao\n");
        printf("0 - Voltar ao menu principal\n");
        printf("========================================\n");

        opcao = lerInteiro("Escolha uma opcao: ");

        switch (opcao) {
            case 1:
                realizarVendaIngresso(sessoes, qtdSessoes, filmes, qtdFilmes, ingressos, qtdIngressos);
                break;
            case 2:
                cancelarVendaIngresso(sessoes, qtdSessoes, ingressos, qtdIngressos);
                break;
            case 3:
                consultarComprovanteIngresso(sessoes, qtdSessoes, filmes, qtdFilmes, *ingressos, *qtdIngressos);
                break;
            case 4:
                listarIngressos(*ingressos, *qtdIngressos);
                break;
            case 5: {
                int idSessao = lerInteiro("\nInforme o codigo da sessao: ");
                listarIngressosPorSessao(*ingressos, *qtdIngressos, idSessao);
                break;
            }
            case 0:
                break;
            default:
                printf("Opcao invalida! Tente novamente.\n");
                break;
        }
    } while (opcao != 0);
}

void menuRelatorios(Filme *filmes, int qtdFilmes, Sessao *sessoes, int qtdSessoes, Ingresso *ingressos, int qtdIngressos) {
    int opcao;

    do {
        printf("\n==============================================\n");
        printf("              MENU - RELATORIOS               \n");
        printf("==============================================\n");
        printf("1 - Resumo geral e faturamento total\n");
        printf("2 - Faturamento por forma de pagamento\n");
        printf("3 - Publico e faturamento por filme\n");
        printf("4 - Ocupacao e faturamento por sessao\n");
        printf("5 - Vendas por data de compra\n");
        printf("6 - Exportar relatorio geral para arquivo (.txt)\n");
        printf("0 - Voltar ao menu principal\n");
        printf("==============================================\n");

        opcao = lerInteiro("Escolha uma opcao: ");

        switch (opcao) {
            case 1:
                relatorioResumoGeral(ingressos, qtdIngressos);
                break;
            case 2:
                relatorioPorFormaPagamento(ingressos, qtdIngressos);
                break;
            case 3:
                relatorioPorFilme(filmes, qtdFilmes, sessoes, qtdSessoes, ingressos, qtdIngressos);
                break;
            case 4:
                relatorioPorSessao(sessoes, qtdSessoes, filmes, qtdFilmes, ingressos, qtdIngressos);
                break;
            case 5:
                relatorioPorData(ingressos, qtdIngressos);
                break;
            case 6:
                exportarRelatorioGeral(filmes, qtdFilmes, sessoes, qtdSessoes, ingressos, qtdIngressos);
                break;
            case 0:
                break;
            default:
                printf("Opcao invalida! Tente novamente.\n");
                break;
        }
    } while (opcao != 0);
}
