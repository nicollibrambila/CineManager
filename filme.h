#ifndef FILME_H
#define FILME_H

typedef struct{
     int codigo;
     char titulo[100];
     char genero[100];
     int duracao;
     int classificacao;
     int status;
} Filme;

int cadastrarFilme (Filme **filmes, int *quantidade);

int listarFilmes (Filme *filmes, int quantidade);

#endif

