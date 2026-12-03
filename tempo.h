#ifndef TEMPO_H
#define TEMPO_H

typedef struct {
    int dia;
    int mes;
    int ano;
} Data;

typedef struct {
    int hora;
    int minuto;
} Horario;

int validarData(Data d);

int validarHorario(Horario h);

#endif
