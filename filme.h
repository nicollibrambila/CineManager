#ifndef FILME_H
#define FILME_H

#define ARQ_FILMES "filmes.txt"

typedef struct{
    char diretor[100];
    char genero[100];
    int duracao;
    int classificacao;
} FichaTecnica;

typedef struct{
    int codigo;
    char titulo[100];
    FichaTecnica ficha;
    int status;
} Filme;

int salvarFilmes(Filme *filmes, int quantidade);

void carregarFilmes(Filme **filmes, int *quantidade);

int cadastrarFilme(Filme **filmes, int *quantidade);

int obterDuracaoFilme(Filme *filmes, int quantidade, int codigoFilme);

void exibirFilme(Filme f);

void listarFilmes (Filme *filmes, int quantidade);

Filme* buscarFilmePorCodigo(Filme *filmes, int quantidade, int codigo);

void buscarFilmePorTitulo(Filme *filmes, int quantidade);

void editarFilme(Filme *f);

int contarFilmesEmCartaz(Filme *filmes, int quantidade, int indice);

#endif

