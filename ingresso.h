#ifndef INGRESSO_H
#define INGRESSO_H

#include "tempo.h"

#define ARQ_INGRESSOS "ingressos.txt"

#define STATUS_CANCELADO 0
#define STATUS_ATIVO 1

#define TIPO_INTEIRA 1
#define TIPO_MEIA 2

#define PAGAMENTO_DINHEIRO 1
#define PAGAMENTO_DEBITO 2
#define PAGAMENTO_CREDITO 3
#define PAGAMENTO_PIX 4

typedef struct {
    int fileira;
    int coluna;
} Assento;

typedef struct {
    int codigo;
    int idSessao;
    char nomeCliente[100];
    Assento assento;
    int tipo;
    float valorPago;
    int formaPagamento;
    Data dataCompra;
    Horario horarioCompra;
    int status;
} Ingresso;

float calcularValorIngresso(float valorBase, int tipo);

const char* obterNomeFormaPagamento(int formaPagamento);

int gerarCodigoIngresso(Ingresso *ingressos, int quantidade);

int adicionarIngresso(Ingresso **ingressos, int *quantidade, Ingresso novo);

int salvarIngressos(Ingresso *ingressos, int quantidade);

void carregarIngressos(Ingresso **ingressos, int *quantidade);

void exibirIngresso(Ingresso ing);

void listarIngressos(Ingresso *ingressos, int quantidade);

void listarIngressosPorSessao(Ingresso *ingressos, int quantidade, int idSessao);

Ingresso* buscarIngressoPorCodigo(Ingresso *ingressos, int quantidade, int codigo);

int cancelarIngresso(Ingresso *ing);

int contarIngressosAtivos(Ingresso *ingressos, int quantidade, int indice);

#endif
