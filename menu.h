#ifndef MENU_H
#define MENU_H

#include "filme.h"
#include "sala.h"
#include "sessao.h"
#include "ingresso.h"
#include "vendaIngresso.h"
#include "relatorio.h"

void menuFilmes(Filme **filmes, int *qtdFilmes);

void menuSalas(Sala **salas, int *qtdSalas, Sessao *sessoes, int qtdSessoes);

void menuSessoes(Sessao **sessoes, int *qtdSessoes, Filme *filmes, int qtdFilmes, Sala *salas, int qtdSalas, Ingresso *ingressos, int qtdIngressos);

void menuVendaIngressos(Sessao *sessoes, int qtdSessoes, Filme *filmes, int qtdFilmes, Ingresso **ingressos, int *qtdIngressos);

void menuRelatorios(Filme *filmes, int qtdFilmes, Sessao *sessoes, int qtdSessoes, Ingresso *ingressos, int qtdIngressos);

#endif
