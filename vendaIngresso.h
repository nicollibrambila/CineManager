#ifndef VENDA_INGRESSOS_H
#define VENDA_INGRESSOS_H

#include "ingresso.h"
#include "sessao.h"
#include "filme.h"

void sincronizarTodasSessoes(Sessao *sessoes, int qtdSessoes, Ingresso *ingressos, int qtdIngressos);

void imprimirComprovanteVenda(Ingresso ing, Sessao *sessao, Filme *filmes, int qtdFilmes);

void realizarVendaIngresso(Sessao *sessoes, int qtdSessoes, Filme *filmes, int qtdFilmes, Ingresso **ingressos, int *qtdIngressos);

void cancelarVendaIngresso(Sessao *sessoes, int qtdSessoes, Ingresso **ingressos, int *qtdIngressos);

void consultarComprovanteIngresso(Sessao *sessoes, int qtdSessoes, Filme *filmes, int qtdFilmes, Ingresso *ingressos, int qtdIngressos);

#endif
