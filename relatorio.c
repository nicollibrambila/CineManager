#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "relatorio.h"

static void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static Sessao* buscarSessaoSilenciosa(Sessao *sessoes, int qtdSessoes, int idSessao) {
    if (sessoes == NULL) {
        return NULL;
    }

    for (int i = 0; i < qtdSessoes; i++) {
        if (sessoes[i].codigo == idSessao) {
            return &sessoes[i];
        }
    }
    return NULL;
}

static void obterTituloFilmeRelatorio(int codigoFilme, Filme *filmes, int qtdFilmes, char *destino, int tamanho) {
    strncpy(destino, "Filme nao encontrado", tamanho - 1);
    destino[tamanho - 1] = '\0';

    if (filmes == NULL) {
        return;
    }

    for (int i = 0; i < qtdFilmes; i++) {
        if (filmes[i].codigo == codigoFilme) {
            strncpy(destino, filmes[i].titulo, tamanho - 1);
            destino[tamanho - 1] = '\0';
            return;
        }
    }
}

static const char* obterTextoStatusSessao(int status) {
    if (status == 1) {
        return "Aberta";
    } else if (status == 2) {
        return "Esgotada";
    }
    return "Cancelada";
}

static float calcularFaturamentoSessao(int idSessao, Ingresso *ingressos, int qtdIngressos, int *qtdAtivosSessao) {
    float total = 0.0f;
    int ativos = 0;

    if (ingressos != NULL) {
        for (int i = 0; i < qtdIngressos; i++) {
            if (ingressos[i].idSessao == idSessao && ingressos[i].status == STATUS_ATIVO) {
                total += ingressos[i].valorPago;
                ativos++;
            }
        }
    }

    if (qtdAtivosSessao != NULL) {
        *qtdAtivosSessao = ativos;
    }
    return total;
}

void relatorioResumoGeral(Ingresso *ingressos, int qtdIngressos) {
    printf("\n==============================================\n");
    printf("          RELATORIO - RESUMO GERAL            \n");
    printf("==============================================\n");

    if (qtdIngressos == 0 || ingressos == NULL) {
        printf("Nenhum ingresso registrado no sistema.\n");
        return;
    }

    int ativos = 0;
    int cancelados = 0;
    int qtdInteira = 0;
    int qtdMeia = 0;
    float faturamentoTotal = 0.0f;
    float valorCancelado = 0.0f;
    float totalInteira = 0.0f;
    float totalMeia = 0.0f;

    for (int i = 0; i < qtdIngressos; i++) {
        if (ingressos[i].status == STATUS_ATIVO) {
            ativos++;
            faturamentoTotal += ingressos[i].valorPago;

            if (ingressos[i].tipo == TIPO_INTEIRA) {
                qtdInteira++;
                totalInteira += ingressos[i].valorPago;
            } else {
                qtdMeia++;
                totalMeia += ingressos[i].valorPago;
            }
        } else {
            cancelados++;
            valorCancelado += ingressos[i].valorPago;
        }
    }

    float ticketMedio = (ativos > 0) ? (faturamentoTotal / ativos) : 0.0f;

    printf("Total de ingressos emitidos : %d\n", qtdIngressos);
    printf("Ingressos ativos            : %d\n", ativos);
    printf("Ingressos cancelados        : %d\n", cancelados);
    printf("----------------------------------------------\n");
    printf("Inteiras (ativos)           : %d | R$ %.2f\n", qtdInteira, totalInteira);
    printf("Meias    (ativos)           : %d | R$ %.2f\n", qtdMeia, totalMeia);
    printf("----------------------------------------------\n");
    printf("Faturamento total (ativos)  : R$ %.2f\n", faturamentoTotal);
    printf("Valor estornado/cancelado   : R$ %.2f\n", valorCancelado);
    printf("Ticket medio                : R$ %.2f\n", ticketMedio);
    printf("==============================================\n");
}

void relatorioPorFormaPagamento(Ingresso *ingressos, int qtdIngressos) {
    printf("\n==============================================\n");
    printf("     FATURAMENTO POR FORMA DE PAGAMENTO       \n");
    printf("==============================================\n");

    if (qtdIngressos == 0 || ingressos == NULL) {
        printf("Nenhum ingresso registrado no sistema.\n");
        return;
    }

    int qtdPorForma[5] = {0};
    float valorPorForma[5] = {0.0f};
    int totalAtivos = 0;
    float faturamentoTotal = 0.0f;

    for (int i = 0; i < qtdIngressos; i++) {
        if (ingressos[i].status == STATUS_ATIVO) {
            int fp = ingressos[i].formaPagamento;
            if (fp >= PAGAMENTO_DINHEIRO && fp <= PAGAMENTO_PIX) {
                qtdPorForma[fp]++;
                valorPorForma[fp] += ingressos[i].valorPago;
            }
            totalAtivos++;
            faturamentoTotal += ingressos[i].valorPago;
        }
    }

    if (totalAtivos == 0) {
        printf("Nao ha ingressos ativos para contabilizar.\n");
        return;
    }

    for (int fp = PAGAMENTO_DINHEIRO; fp <= PAGAMENTO_PIX; fp++) {
        float percentual = (faturamentoTotal > 0.0f) ? (valorPorForma[fp] * 100.0f / faturamentoTotal) : 0.0f;
        printf("%-10s | Qtd: %4d | Total: R$ %9.2f | %5.1f%%\n",
               obterNomeFormaPagamento(fp),
               qtdPorForma[fp],
               valorPorForma[fp],
               percentual);
    }

    printf("----------------------------------------------\n");
    printf("%-10s | Qtd: %4d | Total: R$ %9.2f | 100.0%%\n",
           "TOTAL", totalAtivos, faturamentoTotal);
    printf("==============================================\n");
}

void relatorioPorFilme(Filme *filmes, int qtdFilmes, Sessao *sessoes, int qtdSessoes, Ingresso *ingressos, int qtdIngressos) {
    printf("\n==============================================================\n");
    printf("              PUBLICO E FATURAMENTO POR FILME                 \n");
    printf("==============================================================\n");

    if (qtdFilmes == 0 || filmes == NULL) {
        printf("Nenhum filme cadastrado no sistema.\n");
        return;
    }

    float faturamentoGeral = 0.0f;
    if (ingressos != NULL) {
        for (int i = 0; i < qtdIngressos; i++) {
            if (ingressos[i].status == STATUS_ATIVO) {
                faturamentoGeral += ingressos[i].valorPago;
            }
        }
    }

    int idxCampeao = -1;
    float maiorFaturamento = -1.0f;
    int maiorPublico = 0;

    for (int f = 0; f < qtdFilmes; f++) {
        int sessoesDoFilme = 0;
        int ingressosVendidos = 0;
        float faturamentoFilme = 0.0f;

        if (sessoes != NULL) {
            for (int s = 0; s < qtdSessoes; s++) {
                if (sessoes[s].codigoFilme == filmes[f].codigo) {
                    sessoesDoFilme++;
                }
            }
        }

        if (ingressos != NULL) {
            for (int i = 0; i < qtdIngressos; i++) {
                if (ingressos[i].status == STATUS_ATIVO) {
                    Sessao *ses = buscarSessaoSilenciosa(sessoes, qtdSessoes, ingressos[i].idSessao);
                    if (ses != NULL && ses->codigoFilme == filmes[f].codigo) {
                        ingressosVendidos++;
                        faturamentoFilme += ingressos[i].valorPago;
                    }
                }
            }
        }

        float participacao = (faturamentoGeral > 0.0f) ? (faturamentoFilme * 100.0f / faturamentoGeral) : 0.0f;

        printf("Cod %d | %s\n", filmes[f].codigo, filmes[f].titulo);
        printf("   Sessoes: %d | Ingressos ativos: %d | Faturamento: R$ %.2f (%.1f%%)\n",
               sessoesDoFilme, ingressosVendidos, faturamentoFilme, participacao);

        if (faturamentoFilme > maiorFaturamento && ingressosVendidos > 0) {
            maiorFaturamento = faturamentoFilme;
            maiorPublico = ingressosVendidos;
            idxCampeao = f;
        }
    }

    printf("--------------------------------------------------------------\n");
    if (idxCampeao != -1) {
        printf("Maior bilheteria: %s (%d ingressos | R$ %.2f)\n",
               filmes[idxCampeao].titulo, maiorPublico, maiorFaturamento);
    } else {
        printf("Nenhuma venda ativa registrada para os filmes cadastrados.\n");
    }
    printf("==============================================================\n");
}

void relatorioPorSessao(Sessao *sessoes, int qtdSessoes, Filme *filmes, int qtdFilmes, Ingresso *ingressos, int qtdIngressos) {
    printf("\n==============================================================\n");
    printf("              OCUPACAO E FATURAMENTO POR SESSAO               \n");
    printf("==============================================================\n");

    if (qtdSessoes == 0 || sessoes == NULL) {
        printf("Nenhuma sessao cadastrada no sistema.\n");
        return;
    }

    int totalOcupadosGeral = 0;
    int totalCapacidadeUtil = 0;
    float faturamentoGeral = 0.0f;

    for (int s = 0; s < qtdSessoes; s++) {
        sincronizarMapaSessaoComIngressos(&sessoes[s], ingressos, qtdIngressos);

        int livres = 0;
        int ocupados = 0;
        int manutencao = 0;

        for (int r = 0; r < sessoes[s].fileiras; r++) {
            for (int c = 0; c < sessoes[s].colunas; c++) {
                if (sessoes[s].mapa[r][c] == 'L') {
                    livres++;
                } else if (sessoes[s].mapa[r][c] == 'X') {
                    ocupados++;
                } else if (sessoes[s].mapa[r][c] == 'M') {
                    manutencao++;
                }
            }
        }

        int capacidadeUtil = livres + ocupados;
        float taxaOcupacao = (capacidadeUtil > 0) ? (ocupados * 100.0f / capacidadeUtil) : 0.0f;

        int qtdAtivosSessao = 0;
        float faturamentoSessao = calcularFaturamentoSessao(sessoes[s].codigo, ingressos, qtdIngressos, &qtdAtivosSessao);

        char tituloFilme[100];
        obterTituloFilmeRelatorio(sessoes[s].codigoFilme, filmes, qtdFilmes, tituloFilme, sizeof(tituloFilme));

        printf("Sessao %d | %s | Sala %d | %02d/%02d/%04d %02d:%02d | Status: %s\n",
               sessoes[s].codigo,
               tituloFilme,
               sessoes[s].numeroSala,
               sessoes[s].data.dia, sessoes[s].data.mes, sessoes[s].data.ano,
               sessoes[s].horario.hora, sessoes[s].horario.minuto,
               obterTextoStatusSessao(sessoes[s].status));
        printf("   Ocupados: %d/%d (%.1f%%) | Livres: %d | Manutencao: %d | Faturamento: R$ %.2f\n",
               ocupados, capacidadeUtil, taxaOcupacao, livres, manutencao, faturamentoSessao);

        totalOcupadosGeral += ocupados;
        totalCapacidadeUtil += capacidadeUtil;
        faturamentoGeral += faturamentoSessao;
    }

    float ocupacaoMedia = (totalCapacidadeUtil > 0) ? (totalOcupadosGeral * 100.0f / totalCapacidadeUtil) : 0.0f;

    printf("--------------------------------------------------------------\n");
    printf("Ocupacao media geral: %d/%d (%.1f%%) | Faturamento nas sessoes: R$ %.2f\n",
           totalOcupadosGeral, totalCapacidadeUtil, ocupacaoMedia, faturamentoGeral);
    printf("==============================================================\n");
}

void relatorioPorData(Ingresso *ingressos, int qtdIngressos) {
    printf("\n==============================================\n");
    printf("        RELATORIO DE VENDAS POR DATA          \n");
    printf("==============================================\n");

    if (qtdIngressos == 0 || ingressos == NULL) {
        printf("Nenhum ingresso registrado no sistema.\n");
        return;
    }

    Data busca;
    int lidos;
    do {
        printf("Informe a data da compra (DD/MM/AAAA): ");
        lidos = scanf("%d/%d/%d", &busca.dia, &busca.mes, &busca.ano);
        limparBuffer();

        if (lidos != 3) {
            busca.dia = 0;
        }

        if (!validarData(busca)) {
            printf("Data invalida! Use o formato DD/MM/AAAA (ano >= 2026).\n");
        }
    } while (!validarData(busca));

    int encontrados = 0;
    int canceladosDia = 0;
    float faturamentoDia = 0.0f;
    float porForma[5] = {0.0f};

    printf("\nVendas registradas em %02d/%02d/%04d:\n", busca.dia, busca.mes, busca.ano);
    for (int i = 0; i < qtdIngressos; i++) {
        if (ingressos[i].dataCompra.dia == busca.dia &&
            ingressos[i].dataCompra.mes == busca.mes &&
            ingressos[i].dataCompra.ano == busca.ano) {

            if (ingressos[i].status == STATUS_ATIVO) {
                exibirIngresso(ingressos[i]);
                encontrados++;
                faturamentoDia += ingressos[i].valorPago;

                int fp = ingressos[i].formaPagamento;
                if (fp >= PAGAMENTO_DINHEIRO && fp <= PAGAMENTO_PIX) {
                    porForma[fp] += ingressos[i].valorPago;
                }
            } else {
                canceladosDia++;
            }
        }
    }

    printf("----------------------------------------------\n");
    if (encontrados == 0 && canceladosDia == 0) {
        printf("Nenhuma venda encontrada para esta data.\n");
        return;
    }

    printf("Ingressos ativos no dia     : %d\n", encontrados);
    printf("Ingressos cancelados no dia : %d\n", canceladosDia);
    printf("Faturamento do dia          : R$ %.2f\n", faturamentoDia);
    for (int fp = PAGAMENTO_DINHEIRO; fp <= PAGAMENTO_PIX; fp++) {
        if (porForma[fp] > 0.0f) {
            printf("   %-10s: R$ %.2f\n", obterNomeFormaPagamento(fp), porForma[fp]);
        }
    }
    printf("==============================================\n");
}

int exportarRelatorioGeral(Filme *filmes, int qtdFilmes, Sessao *sessoes, int qtdSessoes, Ingresso *ingressos, int qtdIngressos) {
    FILE *arq = fopen(ARQ_RELATORIO, "w");
    if (arq == NULL) {
        printf("\nErro ao criar o arquivo %s!\n", ARQ_RELATORIO);
        return 0;
    }

    fprintf(arq, "==============================================================\n");
    fprintf(arq, "               RELATORIO GERENCIAL DO CINEMA                  \n");
    fprintf(arq, "==============================================================\n\n");

    int ativos = 0, cancelados = 0, qtdInteira = 0, qtdMeia = 0;
    int qtdPorForma[5] = {0};
    float faturamentoTotal = 0.0f, valorCancelado = 0.0f;
    float valorPorForma[5] = {0.0f};

    if (ingressos != NULL) {
        for (int i = 0; i < qtdIngressos; i++) {
            if (ingressos[i].status == STATUS_ATIVO) {
                ativos++;
                faturamentoTotal += ingressos[i].valorPago;
                if (ingressos[i].tipo == TIPO_INTEIRA) {
                    qtdInteira++;
                } else {
                    qtdMeia++;
                }
                int fp = ingressos[i].formaPagamento;
                if (fp >= PAGAMENTO_DINHEIRO && fp <= PAGAMENTO_PIX) {
                    qtdPorForma[fp]++;
                    valorPorForma[fp] += ingressos[i].valorPago;
                }
            } else {
                cancelados++;
                valorCancelado += ingressos[i].valorPago;
            }
        }
    }

    fprintf(arq, "1. RESUMO GERAL\n");
    fprintf(arq, "Ingressos emitidos : %d (Ativos: %d | Cancelados: %d)\n", qtdIngressos, ativos, cancelados);
    fprintf(arq, "Inteiras: %d | Meias: %d\n", qtdInteira, qtdMeia);
    fprintf(arq, "Faturamento total  : R$ %.2f\n", faturamentoTotal);
    fprintf(arq, "Valor cancelado    : R$ %.2f\n", valorCancelado);
    fprintf(arq, "Ticket medio       : R$ %.2f\n\n", (ativos > 0) ? (faturamentoTotal / ativos) : 0.0f);

    fprintf(arq, "2. FATURAMENTO POR FORMA DE PAGAMENTO\n");
    for (int fp = PAGAMENTO_DINHEIRO; fp <= PAGAMENTO_PIX; fp++) {
        float pct = (faturamentoTotal > 0.0f) ? (valorPorForma[fp] * 100.0f / faturamentoTotal) : 0.0f;
        fprintf(arq, "- %-10s | Qtd: %4d | R$ %9.2f (%.1f%%)\n",
                obterNomeFormaPagamento(fp), qtdPorForma[fp], valorPorForma[fp], pct);
    }
    fprintf(arq, "\n");

    fprintf(arq, "3. FATURAMENTO POR FILME\n");
    if (qtdFilmes == 0 || filmes == NULL) {
        fprintf(arq, "Nenhum filme cadastrado.\n");
    } else {
        for (int f = 0; f < qtdFilmes; f++) {
            int qtdVendidos = 0;
            float fatFilme = 0.0f;

            if (ingressos != NULL) {
                for (int i = 0; i < qtdIngressos; i++) {
                    if (ingressos[i].status == STATUS_ATIVO) {
                        Sessao *ses = buscarSessaoSilenciosa(sessoes, qtdSessoes, ingressos[i].idSessao);
                        if (ses != NULL && ses->codigoFilme == filmes[f].codigo) {
                            qtdVendidos++;
                            fatFilme += ingressos[i].valorPago;
                        }
                    }
                }
            }

            fprintf(arq, "- Cod %d | %s | Ingressos: %d | Faturamento: R$ %.2f\n",
                    filmes[f].codigo, filmes[f].titulo, qtdVendidos, fatFilme);
        }
    }
    fprintf(arq, "\n");

    fprintf(arq, "4. OCUPACAO E FATURAMENTO POR SESSAO\n");
    if (qtdSessoes == 0 || sessoes == NULL) {
        fprintf(arq, "Nenhuma sessao cadastrada.\n");
    } else {
        for (int s = 0; s < qtdSessoes; s++) {
            sincronizarMapaSessaoComIngressos(&sessoes[s], ingressos, qtdIngressos);

            int livres = 0, ocupados = 0, manutencao = 0;
            for (int r = 0; r < sessoes[s].fileiras; r++) {
                for (int c = 0; c < sessoes[s].colunas; c++) {
                    if (sessoes[s].mapa[r][c] == 'L') livres++;
                    else if (sessoes[s].mapa[r][c] == 'X') ocupados++;
                    else if (sessoes[s].mapa[r][c] == 'M') manutencao++;
                }
            }

            int capUtil = livres + ocupados;
            float taxa = (capUtil > 0) ? (ocupados * 100.0f / capUtil) : 0.0f;
            float fatSessao = calcularFaturamentoSessao(sessoes[s].codigo, ingressos, qtdIngressos, NULL);

            char titulo[100];
            obterTituloFilmeRelatorio(sessoes[s].codigoFilme, filmes, qtdFilmes, titulo, sizeof(titulo));

            fprintf(arq, "- Sessao %d | %s | Sala %d | %02d/%02d/%04d %02d:%02d | %s | Ocupacao: %d/%d (%.1f%%) | Manut: %d | R$ %.2f\n",
                    sessoes[s].codigo, titulo, sessoes[s].numeroSala,
                    sessoes[s].data.dia, sessoes[s].data.mes, sessoes[s].data.ano,
                    sessoes[s].horario.hora, sessoes[s].horario.minuto,
                    obterTextoStatusSessao(sessoes[s].status),
                    ocupados, capUtil, taxa, manutencao, fatSessao);
        }
    }

    fclose(arq);
    printf("\nRelatorio exportado com sucesso para '%s'!\n", ARQ_RELATORIO);
    return 1;
}
