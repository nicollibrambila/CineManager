#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "vendaIngresso.h"

static void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static void lerTexto(char *destino, int tamanho) {
    if (fgets(destino, tamanho, stdin) != NULL) {
        destino[strcspn(destino, "\r\n")] = '\0';
    }
}

static void obterDataHoraAtual(Data *data, Horario *horario) {
    time_t agora = time(NULL);
    struct tm *info = localtime(&agora);

    data->dia = info->tm_mday;
    data->mes = info->tm_mon + 1;
    data->ano = info->tm_year + 1900;

    horario->hora = info->tm_hour;
    horario->minuto = info->tm_min;
}

static void obterTituloFilme(int codigoFilme, Filme *filmes, int qtdFilmes, char *destino, int tamanho) {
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

void sincronizarTodasSessoes(Sessao *sessoes, int qtdSessoes, Ingresso *ingressos, int qtdIngressos) {
    if (sessoes == NULL) {
        return;
    }

    for (int i = 0; i < qtdSessoes; i++) {
        sincronizarMapaSessaoComIngressos(&sessoes[i], ingressos, qtdIngressos);
    }
}

void imprimirComprovanteVenda(Ingresso ing, Sessao *sessao, Filme *filmes, int qtdFilmes) {
    printf("\n========================================\n");
    printf("         COMPROVANTE DE INGRESSO        \n");
    printf("========================================\n");
    printf("Codigo do ingresso : %d\n", ing.codigo);
    printf("Codigo da sessao   : %d\n", ing.idSessao);

    if (sessao != NULL) {
        char tituloFilme[100];
        obterTituloFilme(sessao->codigoFilme, filmes, qtdFilmes, tituloFilme, sizeof(tituloFilme));
        printf("Filme              : %s\n", tituloFilme);
        printf("Sala               : %d\n", sessao->numeroSala);
        printf("Sessao em          : %02d/%02d/%04d as %02d:%02d\n",
               sessao->data.dia, sessao->data.mes, sessao->data.ano,
               sessao->horario.hora, sessao->horario.minuto);
    }

    printf("Cliente            : %s\n", ing.nomeCliente);
    printf("Assento            : %c%d\n", 'A' + ing.assento.fileira, ing.assento.coluna);
    printf("Tipo               : %s\n", (ing.tipo == TIPO_INTEIRA) ? "Inteira" : "Meia");

    if (sessao != NULL) {
        printf("Valor base sessao  : R$ %.2f\n", sessao->valorIngresso);
    }

    printf("Valor pago         : R$ %.2f\n", ing.valorPago);
    printf("Forma de pagamento : %s\n", obterNomeFormaPagamento(ing.formaPagamento));
    printf("Data da compra     : %02d/%02d/%04d\n",
           ing.dataCompra.dia, ing.dataCompra.mes, ing.dataCompra.ano);
    printf("Horario da compra  : %02d:%02d\n",
           ing.horarioCompra.hora, ing.horarioCompra.minuto);
    printf("Status             : %s\n",
           (ing.status == STATUS_ATIVO) ? "Ativo" : "Cancelado");
    printf("========================================\n");
}

void realizarVendaIngresso(Sessao *sessoes, int qtdSessoes, Filme *filmes, int qtdFilmes, Ingresso **ingressos, int *qtdIngressos) {
    if (qtdSessoes == 0 || sessoes == NULL) {
        printf("\nNenhuma sessao cadastrada! Cadastre uma sessao antes de vender ingressos.\n");
        return;
    }

    sincronizarTodasSessoes(sessoes, qtdSessoes, *ingressos, *qtdIngressos);

    printf("\n=== Venda de Ingresso ===\n");
    listarSessoes(sessoes, qtdSessoes, filmes, qtdFilmes);

    int idSessao;
    printf("\nInforme o codigo da sessao (0 para cancelar): ");
    if (scanf("%d", &idSessao) != 1) {
        limparBuffer();
        printf("Codigo invalido!\n");
        return;
    }
    limparBuffer();

    if (idSessao == 0) {
        printf("Venda cancelada.\n");
        return;
    }

    Sessao *sessao = buscarSessaoPorCodigo(sessoes, qtdSessoes, idSessao);
    if (sessao == NULL) {
        return;
    }

    if (sessao->status == 0) {
        printf("\nA sessao %d esta cancelada! Nao e possivel vender ingressos para ela.\n", idSessao);
        return;
    }

    sincronizarMapaSessaoComIngressos(sessao, *ingressos, *qtdIngressos);

    if (sessao->status == 2 || sessao->assentosDisponiveis == 0) {
        printf("\nA sessao %d esta esgotada! Nao ha assentos disponiveis.\n", idSessao);
        return;
    }

    printf("\nValor inteira: R$ %.2f | Valor meia: R$ %.2f\n",
           calcularValorIngresso(sessao->valorIngresso, TIPO_INTEIRA),
           calcularValorIngresso(sessao->valorIngresso, TIPO_MEIA));

    exibirMapaSessao(*sessao);

    Ingresso novo;
    novo.idSessao = idSessao;

    while (1) {
        char letraFileira;
        int coluna;
        char ultimaFileira = 'A' + sessao->fileiras - 1;

        printf("\nEscolha a fileira (A ate %c): ", ultimaFileira);
        if (scanf(" %c", &letraFileira) != 1) {
            limparBuffer();
            printf("Entrada invalida! Tente novamente.\n");
            continue;
        }
        limparBuffer();

        if (letraFileira >= 'a' && letraFileira <= 'z') {
            letraFileira = letraFileira - ('a' - 'A');
        }

        int fileira = letraFileira - 'A';
        if (fileira < 0 || fileira >= sessao->fileiras) {
            printf("Fileira invalida! Informe uma letra entre A e %c.\n", ultimaFileira);
            continue;
        }

        printf("Escolha a coluna (1 ate %d): ", sessao->colunas);
        if (scanf("%d", &coluna) != 1) {
            limparBuffer();
            printf("Entrada invalida! Informe um numero.\n");
            continue;
        }
        limparBuffer();

        if (coluna < 1 || coluna > sessao->colunas) {
            printf("Coluna invalida! Informe um numero entre 1 e %d.\n", sessao->colunas);
            continue;
        }

        if (!assentoDisponivelNaSessao(*sessao, letraFileira, coluna)) {
            if (sessao->mapa[fileira][coluna - 1] == 'M') {
                printf("O assento %c%d esta em manutencao! Escolha outro assento.\n", letraFileira, coluna);
            } else {
                printf("O assento %c%d ja esta ocupado! Escolha outro assento.\n", letraFileira, coluna);
            }
            continue;
        }

        novo.assento.fileira = fileira;
        novo.assento.coluna = coluna;
        break;
    }

    do {
        printf("Nome do cliente: ");
        lerTexto(novo.nomeCliente, sizeof(novo.nomeCliente));
        if (strlen(novo.nomeCliente) == 0) {
            printf("O nome do cliente nao pode ficar vazio!\n");
        }
    } while (strlen(novo.nomeCliente) == 0);

    do {
        printf("\nTipo de ingresso:\n");
        printf("1 - Inteira (R$ %.2f)\n", calcularValorIngresso(sessao->valorIngresso, TIPO_INTEIRA));
        printf("2 - Meia    (R$ %.2f)\n", calcularValorIngresso(sessao->valorIngresso, TIPO_MEIA));
        printf("Opcao: ");
        if (scanf("%d", &novo.tipo) != 1) {
            limparBuffer();
            novo.tipo = 0;
            printf("Opcao invalida!\n");
            continue;
        }
        limparBuffer();

        if (novo.tipo != TIPO_INTEIRA && novo.tipo != TIPO_MEIA) {
            printf("Escolha 1 (Inteira) ou 2 (Meia).\n");
        }
    } while (novo.tipo != TIPO_INTEIRA && novo.tipo != TIPO_MEIA);

    novo.valorPago = calcularValorIngresso(sessao->valorIngresso, novo.tipo);

    do {
        printf("\nForma de pagamento:\n");
        printf("1 - Dinheiro\n");
        printf("2 - Debito\n");
        printf("3 - Credito\n");
        printf("4 - Pix\n");
        printf("Opcao: ");
        if (scanf("%d", &novo.formaPagamento) != 1) {
            limparBuffer();
            novo.formaPagamento = 0;
            printf("Opcao invalida!\n");
            continue;
        }
        limparBuffer();

        if (novo.formaPagamento < PAGAMENTO_DINHEIRO || novo.formaPagamento > PAGAMENTO_PIX) {
            printf("Opcao invalida! Escolha entre 1 e 4.\n");
        }
    } while (novo.formaPagamento < PAGAMENTO_DINHEIRO || novo.formaPagamento > PAGAMENTO_PIX);

    char confirmacao;
    printf("\n--- Resumo da Compra ---\n");
    printf("Sessao: %d | Sala: %d | Assento: %c%d | Cliente: %s\n",
           novo.idSessao, sessao->numeroSala,
           'A' + novo.assento.fileira, novo.assento.coluna, novo.nomeCliente);
    printf("Tipo: %s | Pagamento: %s | Total: R$ %.2f\n",
           (novo.tipo == TIPO_INTEIRA) ? "Inteira" : "Meia",
           obterNomeFormaPagamento(novo.formaPagamento),
           novo.valorPago);
    printf("Confirmar venda? (S/N): ");
    scanf(" %c", &confirmacao);
    limparBuffer();

    if (confirmacao != 'S' && confirmacao != 's') {
        printf("\nVenda cancelada pelo operador.\n");
        return;
    }

    obterDataHoraAtual(&novo.dataCompra, &novo.horarioCompra);

    int codigoGerado = adicionarIngresso(ingressos, qtdIngressos, novo);
    if (codigoGerado == 0) {
        printf("\nFalha ao registrar a venda.\n");
        return;
    }

    sincronizarMapaSessaoComIngressos(sessao, *ingressos, *qtdIngressos);
    salvarSessoes(sessoes, qtdSessoes);

    Ingresso *emitido = buscarIngressoPorCodigo(*ingressos, *qtdIngressos, codigoGerado);
    if (emitido != NULL) {
        printf("\nVenda realizada com sucesso!\n");
        imprimirComprovanteVenda(*emitido, sessao, filmes, qtdFilmes);
    }
}

void cancelarVendaIngresso(Sessao *sessoes, int qtdSessoes, Ingresso **ingressos, int *qtdIngressos) {
    if (*qtdIngressos == 0 || *ingressos == NULL) {
        printf("\nNenhum ingresso registrado para cancelar.\n");
        return;
    }

    int codigo;
    printf("\n=== Cancelamento de Ingresso ===\n");
    printf("Informe o codigo do ingresso: ");
    if (scanf("%d", &codigo) != 1) {
        limparBuffer();
        printf("Codigo invalido!\n");
        return;
    }
    limparBuffer();

    Ingresso *ing = buscarIngressoPorCodigo(*ingressos, *qtdIngressos, codigo);
    if (ing == NULL) {
        return;
    }

    if (ing->status == STATUS_CANCELADO) {
        printf("\nO ingresso %d ja esta cancelado.\n", ing->codigo);
        return;
    }

    printf("\nDados do ingresso encontrado:\n");
    exibirIngresso(*ing);

    char confirmacao;
    printf("Deseja realmente cancelar este ingresso? (S/N): ");
    scanf(" %c", &confirmacao);
    limparBuffer();

    if (confirmacao != 'S' && confirmacao != 's') {
        printf("\nOperacao cancelada.\n");
        return;
    }

    if (cancelarIngresso(ing)) {
        salvarIngressos(*ingressos, *qtdIngressos);

        Sessao *sessao = buscarSessaoPorCodigo(sessoes, qtdSessoes, ing->idSessao);
        if (sessao != NULL) {
            sincronizarMapaSessaoComIngressos(sessao, *ingressos, *qtdIngressos);
            salvarSessoes(sessoes, qtdSessoes);
        }

        printf("Assento %c%d liberado novamente na sessao %d.\n",
               'A' + ing->assento.fileira, ing->assento.coluna, ing->idSessao);
    }
}

void consultarComprovanteIngresso(Sessao *sessoes, int qtdSessoes, Filme *filmes, int qtdFilmes, Ingresso *ingressos, int qtdIngressos) {
    if (qtdIngressos == 0 || ingressos == NULL) {
        printf("\nNenhum ingresso registrado no momento.\n");
        return;
    }

    int codigo;
    printf("\n=== Consultar Comprovante ===\n");
    printf("Informe o codigo do ingresso: ");
    if (scanf("%d", &codigo) != 1) {
        limparBuffer();
        printf("Codigo invalido!\n");
        return;
    }
    limparBuffer();

    Ingresso *ing = buscarIngressoPorCodigo(ingressos, qtdIngressos, codigo);
    if (ing == NULL) {
        return;
    }

    Sessao *sessao = buscarSessaoPorCodigo(sessoes, qtdSessoes, ing->idSessao);
    imprimirComprovanteVenda(*ing, sessao, filmes, qtdFilmes);
}
