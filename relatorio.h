#ifndef RELATORIOS_H
#define RELATORIOS_H

#include "ingresso.h"
#include "sessao.h"
#include "filme.h"

#define ARQ_RELATORIO "relatorio_geral.txt"

void relatorioResumoGeral(Ingresso *ingressos, int qtdIngressos);

void relatorioPorFormaPagamento(Ingresso *ingressos, int qtdIngressos);

void relatorioPorFilme(Filme *filmes, int qtdFilmes, Sessao *sessoes, int qtdSessoes, Ingresso *ingressos, int qtdIngressos);

void relatorioPorSessao(Sessao *sessoes, int qtdSessoes, Filme *filmes, int qtdFilmes, Ingresso *ingressos, int qtdIngressos);

void relatorioPorData(Ingresso *ingressos, int qtdIngressos);

int exportarRelatorioGeral(Filme *filmes, int qtdFilmes, Sessao *sessoes, int qtdSessoes, Ingresso *ingressos, int qtdIngressos);

#endif
