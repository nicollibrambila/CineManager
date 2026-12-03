#include "tempo.h"

int validarData(Data d) {
    if (d.ano < 2026 || d.mes < 1 || d.mes > 12 || d.dia < 1) {
        return 0;
    }

    int maxDias = 31;

    if (d.mes == 4 || d.mes == 6 || d.mes == 9 || d.mes == 11) {
        maxDias = 30;
    } else if (d.mes == 2) {
        int bissexto = (d.ano % 4 == 0 && d.ano % 100 != 0) || (d.ano % 400 == 0);
        if (bissexto) {
            maxDias = 29;
        } else {
            maxDias = 28;
        }
    }

    if (d.dia > maxDias) {
        return 0;
    }

    return 1;
}

int validarHorario(Horario h) {
    if (h.hora < 0 || h.hora > 23 || h.minuto < 0 || h.minuto > 59) {
        return 0;
    }

    return 1;
}
