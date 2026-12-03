#ifndef SESSAO_H
#define SESSAO_H

#include "tempo.h"
#include "filme.h"
#include "sala.h"
#include "ingresso.h"

#define ARQ_SESSOES "sessoes.txt"

typedef struct {
    int codigo;
    int codigoFilme;
    int numeroSala;
    Data data;
    Horario horario;
    float valorIngresso;
    int fileiras;
    int colunas;
    int assentosDisponiveis;
    int status;
    char mapa[MAX_FILEIRAS][MAX_COLUNAS];
} Sessao;

void copiarMapaParaSessao(Sessao *ses, Sala s);

void atualizarAssentosSessao(Sessao *ses);

void sincronizarMapaSessaoComIngressos(Sessao *ses, Ingresso *ingressos, int qtdIngressos);

void sincronizarManutencaoSalaNasSessoes(Sala sala, Sessao *sessoes, int qtdSessoes);

int assentoDisponivelNaSessao(Sessao ses, char letraFileira, int coluna);

void exibirMapaSessao(Sessao ses);

int salvarSessoes(Sessao *sessoes, int quantidade);

void carregarSessoes(Sessao **sessoes, int *quantidade);

int verificarConflitoHorarioSala(Sessao *sessoes, int qtdSessoes, Filme *filmes, int qtdFilmes, int numeroSala, Data data, Horario horarioInicio, int duracaoNovoFilme, int codigoSessaoIgnorar);

int cadastrarSessao(Sessao **sessoes, int *quantidade, Filme *filmes, int qtdFilmes, Sala *salas, int qtdSalas);

void exibirSessao(Sessao ses, Filme *filmes, int qtdFilmes);

void listarSessoes(Sessao *sessoes, int quantidade, Filme *filmes, int qtdFilmes);

Sessao* buscarSessaoPorCodigo(Sessao *sessoes, int quantidade, int codigo);

void editarSessao(Sessao *ses, Sessao *sessoes, int qtdSessoes, Filme *filmes, int qtdFilmes);

#endif
