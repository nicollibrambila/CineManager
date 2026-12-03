#ifndef SALA_H
#define SALA_H

#define ARQ_SALAS "salas.txt"
#define MAX_FILEIRAS 10
#define MAX_COLUNAS 15

typedef struct {
    int numeroSala;
    int fileiras;
    int colunas;
    int capacidade;
    int tipo;
    int status;
    char mapa[MAX_FILEIRAS][MAX_COLUNAS];
} Sala;

void inicializarMapaSala(Sala *s);

void atualizarCapacidadeSala(Sala *s);

void exibirMapaSala(Sala s);

int converterFileiraParaIndice(char letra, int totalFileiras);

void gerenciarAssentosManutencao(Sala *s);

int salvarSalas(Sala *salas, int quantidade);

void carregarSalas(Sala **salas, int *quantidade);

int cadastrarSala(Sala **salas, int *quantidade);

void exibirSala(Sala s);

void listarSalas(Sala *salas, int quantidade);

Sala* buscarSalaPorNumero(Sala *salas, int quantidade, int numero);

void editarSala(Sala *s);

#endif
