#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ingresso.h"

float calcularValorIngresso(float valorBase, int tipo) {
    if (tipo == TIPO_MEIA) {
        return valorBase / 2.0f;
    }
    return valorBase;
}

const char* obterNomeFormaPagamento(int formaPagamento) {
    switch (formaPagamento) {
        case PAGAMENTO_DINHEIRO:
            return "Dinheiro";
        case PAGAMENTO_DEBITO:
            return "Debito";
        case PAGAMENTO_CREDITO:
            return "Credito";
        case PAGAMENTO_PIX:
            return "Pix";
        default:
            return "Nao informado";
    }
}

int gerarCodigoIngresso(Ingresso *ingressos, int quantidade) {
    if (quantidade == 0 || ingressos == NULL) {
        return 1;
    }
    return ingressos[quantidade - 1].codigo + 1;
}

int adicionarIngresso(Ingresso **ingressos, int *quantidade, Ingresso novo) {
    novo.codigo = gerarCodigoIngresso(*ingressos, *quantidade);
    novo.status = STATUS_ATIVO;

    Ingresso *temp = (Ingresso *) realloc(*ingressos, (*quantidade + 1) * sizeof(Ingresso));
    if (temp == NULL) {
        printf("Erro de alocacao! Nao foi possivel registrar o ingresso.\n");
        return 0;
    }

    *ingressos = temp;
    (*ingressos)[*quantidade] = novo;
    (*quantidade)++;

    salvarIngressos(*ingressos, *quantidade);
    return novo.codigo;
}

int salvarIngressos(Ingresso *ingressos, int quantidade) {
    FILE *arqIngressos = fopen(ARQ_INGRESSOS, "w");

    if (arqIngressos == NULL) {
        printf("Erro na abertura do arquivo de ingressos!\n");
        return 0;
    }

    fprintf(arqIngressos, "Lista de ingressos\n");

    for (int i = 0; i < quantidade; i++) {
        fprintf(arqIngressos, "%d Ingresso:\n", i + 1);
        fprintf(arqIngressos, "Codigo: %d\n", ingressos[i].codigo);
        fprintf(arqIngressos, "ID Sessao: %d\n", ingressos[i].idSessao);
        fprintf(arqIngressos, "Cliente: %s\n", ingressos[i].nomeCliente);
        fprintf(arqIngressos, "Fileira: %c\n", 'A' + ingressos[i].assento.fileira);
        fprintf(arqIngressos, "Coluna: %d\n", ingressos[i].assento.coluna);

        if (ingressos[i].tipo == TIPO_INTEIRA) {
            fprintf(arqIngressos, "Tipo: Inteira\n");
        } else {
            fprintf(arqIngressos, "Tipo: Meia\n");
        }

        fprintf(arqIngressos, "Valor pago: %.2f\n", ingressos[i].valorPago);
        fprintf(arqIngressos, "Forma de pagamento: %s\n",
                obterNomeFormaPagamento(ingressos[i].formaPagamento));
        fprintf(arqIngressos, "Data compra: %02d/%02d/%04d\n",
                ingressos[i].dataCompra.dia,
                ingressos[i].dataCompra.mes,
                ingressos[i].dataCompra.ano);
        fprintf(arqIngressos, "Horario compra: %02d:%02d\n",
                ingressos[i].horarioCompra.hora,
                ingressos[i].horarioCompra.minuto);

        if (ingressos[i].status == STATUS_ATIVO) {
            fprintf(arqIngressos, "Status: Ativo\n\n");
        } else {
            fprintf(arqIngressos, "Status: Cancelado\n\n");
        }
    }

    fclose(arqIngressos);
    return 1;
}

void carregarIngressos(Ingresso **ingressos, int *quantidade) {
    FILE *arqIngressos = fopen(ARQ_INGRESSOS, "r");
    *ingressos = NULL;
    *quantidade = 0;

    if (arqIngressos == NULL) {
        return;
    }

    char cabecalho[100];
    if (fgets(cabecalho, sizeof(cabecalho), arqIngressos) == NULL) {
        fclose(arqIngressos);
        return;
    }

    int numBloco;
    char letraFileira;
    char tipoTexto[30];
    char pagamentoTexto[30];
    char statusTexto[30];
    Ingresso temp;

    while (fscanf(arqIngressos, "%d Ingresso:\n", &numBloco) == 1) {
        fscanf(arqIngressos, "Codigo: %d\n", &temp.codigo);
        fscanf(arqIngressos, "ID Sessao: %d\n", &temp.idSessao);

        fscanf(arqIngressos, "Cliente:");
        fgetc(arqIngressos);
        fgets(temp.nomeCliente, sizeof(temp.nomeCliente), arqIngressos);
        temp.nomeCliente[strcspn(temp.nomeCliente, "\r\n")] = '\0';

        fscanf(arqIngressos, "Fileira: %c\n", &letraFileira);
        if (letraFileira >= 'a' && letraFileira <= 'z') {
            letraFileira = letraFileira - ('a' - 'A');
        }
        temp.assento.fileira = letraFileira - 'A';

        fscanf(arqIngressos, "Coluna: %d\n", &temp.assento.coluna);

        fscanf(arqIngressos, "Tipo:");
        fgetc(arqIngressos);
        fgets(tipoTexto, sizeof(tipoTexto), arqIngressos);
        tipoTexto[strcspn(tipoTexto, "\r\n")] = '\0';

        if (strcmp(tipoTexto, "Inteira") == 0) {
            temp.tipo = TIPO_INTEIRA;
        } else {
            temp.tipo = TIPO_MEIA;
        }

        fscanf(arqIngressos, "Valor pago: %f\n", &temp.valorPago);

        fscanf(arqIngressos, "Forma de pagamento:");
        fgetc(arqIngressos);
        fgets(pagamentoTexto, sizeof(pagamentoTexto), arqIngressos);
        pagamentoTexto[strcspn(pagamentoTexto, "\r\n")] = '\0';

        if (strcmp(pagamentoTexto, "Dinheiro") == 0) {
            temp.formaPagamento = PAGAMENTO_DINHEIRO;
        } else if (strcmp(pagamentoTexto, "Debito") == 0) {
            temp.formaPagamento = PAGAMENTO_DEBITO;
        } else if (strcmp(pagamentoTexto, "Credito") == 0) {
            temp.formaPagamento = PAGAMENTO_CREDITO;
        } else {
            temp.formaPagamento = PAGAMENTO_PIX;
        }

        fscanf(arqIngressos, "Data compra: %d/%d/%d\n",
               &temp.dataCompra.dia, &temp.dataCompra.mes, &temp.dataCompra.ano);
        fscanf(arqIngressos, "Horario compra: %d:%d\n",
               &temp.horarioCompra.hora, &temp.horarioCompra.minuto);

        fscanf(arqIngressos, "Status:");
        fgetc(arqIngressos);
        fgets(statusTexto, sizeof(statusTexto), arqIngressos);
        statusTexto[strcspn(statusTexto, "\r\n")] = '\0';

        if (strcmp(statusTexto, "Ativo") == 0) {
            temp.status = STATUS_ATIVO;
        } else {
            temp.status = STATUS_CANCELADO;
        }

        Ingresso *novoVetor = (Ingresso *) realloc(*ingressos, (*quantidade + 1) * sizeof(Ingresso));
        if (novoVetor == NULL) {
            printf("Erro de alocacao de memoria ao carregar ingressos!\n");
            break;
        }

        *ingressos = novoVetor;
        (*ingressos)[*quantidade] = temp;
        (*quantidade)++;
    }

    fclose(arqIngressos);
}

void exibirIngresso(Ingresso ing) {
    printf("Ingresso %d | Sessao: %d | Cliente: %s | Assento: %c%d | Tipo: ",
           ing.codigo,
           ing.idSessao,
           ing.nomeCliente,
           'A' + ing.assento.fileira,
           ing.assento.coluna);

    if (ing.tipo == TIPO_INTEIRA) {
        printf("Inteira");
    } else {
        printf("Meia");
    }

    printf(" | Valor: R$ %.2f | Pagamento: %s | Compra: %02d/%02d/%04d %02d:%02d | Status: ",
           ing.valorPago,
           obterNomeFormaPagamento(ing.formaPagamento),
           ing.dataCompra.dia, ing.dataCompra.mes, ing.dataCompra.ano,
           ing.horarioCompra.hora, ing.horarioCompra.minuto);

    if (ing.status == STATUS_ATIVO) {
        printf("Ativo\n");
    } else {
        printf("Cancelado\n");
    }
}

void listarIngressos(Ingresso *ingressos, int quantidade) {
    if (quantidade == 0) {
        printf("\nNenhum ingresso emitido no momento!\n");
        return;
    }

    printf("\n=== Lista de ingressos (%d) ===\n", quantidade);
    for (int i = 0; i < quantidade; i++) {
        exibirIngresso(ingressos[i]);
    }
}

void listarIngressosPorSessao(Ingresso *ingressos, int quantidade, int idSessao) {
    int encontrados = 0;

    printf("\n=== Ingressos da sessao %d ===\n", idSessao);
    for (int i = 0; i < quantidade; i++) {
        if (ingressos[i].idSessao == idSessao) {
            exibirIngresso(ingressos[i]);
            encontrados++;
        }
    }

    if (encontrados == 0) {
        printf("Nenhum ingresso encontrado para a sessao %d.\n", idSessao);
    }
}

Ingresso* buscarIngressoPorCodigo(Ingresso *ingressos, int quantidade, int codigo) {
    Ingresso *ptr = ingressos;
    for (int i = 0; i < quantidade; i++) {
        if ((ptr + i)->codigo == codigo) {
            return (ptr + i);
        }
    }

    printf("\nIngresso com o codigo %d nao encontrado!\n", codigo);
    return NULL;
}

int cancelarIngresso(Ingresso *ing) {
    if (ing == NULL) {
        return 0;
    }

    if (ing->status == STATUS_CANCELADO) {
        printf("\nO ingresso %d ja esta cancelado!\n", ing->codigo);
        return 0;
    }

    ing->status = STATUS_CANCELADO;
    printf("\nIngresso %d cancelado com sucesso!\n", ing->codigo);
    return 1;
}

int contarIngressosAtivos(Ingresso *ingressos, int quantidade, int indice) {
    if (indice >= quantidade) {
        return 0;
    }

    if (ingressos[indice].status == STATUS_ATIVO) {
        return 1 + contarIngressosAtivos(ingressos, quantidade, indice + 1);
    } else {
        return contarIngressosAtivos(ingressos, quantidade, indice + 1);
    }
}
