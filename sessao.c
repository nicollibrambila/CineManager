#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sessao.h"

void copiarMapaParaSessao(Sessao *ses, Sala s) {
    if (ses == NULL) {
        return;
    }

    ses->fileiras = s.fileiras;
    ses->colunas = s.colunas;

    int livres = 0;
    for (int i = 0; i < s.fileiras; i++) {
        for (int j = 0; j < s.colunas; j++) {
            ses->mapa[i][j] = s.mapa[i][j];
            if (ses->mapa[i][j] == 'L') {
                livres++;
            }
        }
    }
    ses->assentosDisponiveis = livres;
}

void atualizarAssentosSessao(Sessao *ses) {
    if (ses == NULL) {
        return;
    }

    int livres = 0;
    for (int i = 0; i < ses->fileiras; i++) {
        for (int j = 0; j < ses->colunas; j++) {
            if (ses->mapa[i][j] == 'L') {
                livres++;
            }
        }
    }
    ses->assentosDisponiveis = livres;

    if (ses->status != 0) {
        if (ses->assentosDisponiveis == 0) {
            ses->status = 2;
        } else {
            ses->status = 1;
        }
    }
}

void sincronizarMapaSessaoComIngressos(Sessao *ses, Ingresso *ingressos, int qtdIngressos) {
    if (ses == NULL) {
        return;
    }

    for (int r = 0; r < ses->fileiras; r++) {
        for (int c = 0; c < ses->colunas; c++) {
            if (ses->mapa[r][c] == 'X') {
                ses->mapa[r][c] = 'L';
            }
        }
    }

    if (ingressos != NULL) {
        for (int i = 0; i < qtdIngressos; i++) {
            if (ingressos[i].status == STATUS_ATIVO && ingressos[i].idSessao == ses->codigo) {
                int lin = ingressos[i].assento.fileira;
                int col = ingressos[i].assento.coluna - 1;

                if (lin >= 0 && lin < ses->fileiras && col >= 0 && col < ses->colunas) {
                    if (ses->mapa[lin][col] != 'M') {
                        ses->mapa[lin][col] = 'X';
                    }
                }
            }
        }
    }

    atualizarAssentosSessao(ses);
}

int assentoDisponivelNaSessao(Sessao ses, char letraFileira, int coluna) {
    if (ses.status != 1) {
        return 0;
    }

    int lin = converterFileiraParaIndice(letraFileira, ses.fileiras);
    if (lin == -1 || coluna < 1 || coluna > ses.colunas) {
        return 0;
    }

    if (ses.mapa[lin][coluna - 1] == 'L') {
        return 1;
    }

    return 0;
}

void sincronizarManutencaoSalaNasSessoes(Sala sala, Sessao *sessoes, int qtdSessoes) {
    if (sessoes == NULL) {
        return;
    }

    int houveAlteracao = 0;

    for (int s = 0; s < qtdSessoes; s++) {
        if (sessoes[s].numeroSala == sala.numeroSala) {
            for (int r = 0; r < sessoes[s].fileiras && r < sala.fileiras; r++) {
                for (int c = 0; c < sessoes[s].colunas && c < sala.colunas; c++) {
                    if (sala.mapa[r][c] == 'M') {
                        if (sessoes[s].mapa[r][c] == 'L') {
                            sessoes[s].mapa[r][c] = 'M';
                            houveAlteracao = 1;
                        } else if (sessoes[s].mapa[r][c] == 'X') {
                            printf("[Aviso] Sessao %d ja possui ingresso vendido no assento %c%d! Cancele o ingresso antes de bloquea-lo nessa sessao.\n",
                                   sessoes[s].codigo, 'A' + r, c + 1);
                        }
                    } else if (sala.mapa[r][c] == 'L' && sessoes[s].mapa[r][c] == 'M') {
                        sessoes[s].mapa[r][c] = 'L';
                        houveAlteracao = 1;
                    }
                }
            }
            atualizarAssentosSessao(&sessoes[s]);
        }
    }

    if (houveAlteracao) {
        salvarSessoes(sessoes, qtdSessoes);
    }
}

void exibirMapaSessao(Sessao ses) {
    char ultimaFileira = 'A' + ses.fileiras - 1;

    printf("\n=== Mapa da Sessao %d | Sala %d (Fileiras A-%c | Colunas 1-%d | %d livres) ===\n\n", ses.codigo, ses.numeroSala, ultimaFileira, ses.colunas, ses.assentosDisponiveis);

    printf("    ");
    for (int j = 0; j < ses.colunas; j++) {
        if (j + 1 < 10) {
            printf(" %d  ", j + 1);
        } else {
            printf("%d  ", j + 1);
        }
    }
    printf("\n");

    for (int i = 0; i < ses.fileiras; i++) {
        printf(" %c  ", 'A' + i);
        for (int j = 0; j < ses.colunas; j++) {
            printf("[%c] ", ses.mapa[i][j]);
        }
        printf("\n");
    }

    printf("\n    ");
    for (int j = 0; j < ses.colunas; j++) {
        printf("====");
    }
    printf("\n    [ TELA DO CINEMA ]\n");
    printf("    Legenda: [L] Livre | [X] Ocupado | [M] Manutencao\n");
}

int salvarSessoes(Sessao *sessoes, int quantidade) {
    FILE *arqSessoes = fopen(ARQ_SESSOES, "w");

    if (arqSessoes == NULL) {
        printf("Erro na abertura do arquivo de sessoes!\n");
        return 0;
    }

    fprintf(arqSessoes, "Lista de sessoes\n");

    for (int i = 0; i < quantidade; i++) {
        fprintf(arqSessoes, "%d Sessao:\n", i + 1);
        fprintf(arqSessoes, "Codigo: %d\n", sessoes[i].codigo);
        fprintf(arqSessoes, "Codigo filme: %d\n", sessoes[i].codigoFilme);
        fprintf(arqSessoes, "Numero sala: %d\n", sessoes[i].numeroSala);
        fprintf(arqSessoes, "Data: %02d/%02d/%04d\n", sessoes[i].data.dia, sessoes[i].data.mes, sessoes[i].data.ano);
        fprintf(arqSessoes, "Horario: %02d:%02d\n", sessoes[i].horario.hora, sessoes[i].horario.minuto);
        fprintf(arqSessoes, "Valor ingresso: %.2f\n", sessoes[i].valorIngresso);
        fprintf(arqSessoes, "Fileiras: %d\n", sessoes[i].fileiras);
        fprintf(arqSessoes, "Colunas: %d\n", sessoes[i].colunas);
        fprintf(arqSessoes, "Assentos disponiveis: %d\n", sessoes[i].assentosDisponiveis);

        if (sessoes[i].status == 1) {
            fprintf(arqSessoes, "Status: Aberta\n");
        } else if (sessoes[i].status == 2) {
            fprintf(arqSessoes, "Status: Esgotada\n");
        } else {
            fprintf(arqSessoes, "Status: Cancelada\n");
        }

        fprintf(arqSessoes, "Mapa:\n");
        fprintf(arqSessoes, "    ");
        for (int j = 0; j < sessoes[i].colunas; j++) {
            if (j + 1 < 10) {
                fprintf(arqSessoes, " %d  ", j + 1);
            } else {
                fprintf(arqSessoes, "%d  ", j + 1);
            }
        }
        fprintf(arqSessoes, "\n");

        for (int r = 0; r < sessoes[i].fileiras; r++) {
            fprintf(arqSessoes, " %c  ", 'A' + r);
            for (int c = 0; c < sessoes[i].colunas; c++) {
                fprintf(arqSessoes, "[%c] ", sessoes[i].mapa[r][c]);
            }
            fprintf(arqSessoes, "\n");
        }

        fprintf(arqSessoes, "\n    ");
        for (int j = 0; j < sessoes[i].colunas; j++) {
            fprintf(arqSessoes, "====");
        }
        fprintf(arqSessoes, "\n    [ TELA DO CINEMA ]\n");
        fprintf(arqSessoes, "    Legenda: [L] Livre | [X] Ocupado | [M] Manutencao\n\n");
    }

    fclose(arqSessoes);
    return 1;
}

void carregarSessoes(Sessao **sessoes, int *quantidade) {
    FILE *arqSessoes = fopen(ARQ_SESSOES, "r");
    *sessoes = NULL;
    *quantidade = 0;

    if (arqSessoes == NULL) {
        return;
    }

    char cabecalho[100];
    if (fgets(cabecalho, sizeof(cabecalho), arqSessoes) == NULL) {
        fclose(arqSessoes);
        return;
    }

    int numBloco;
    char statusTexto[30];
    char linhaMapa[MAX_COLUNAS * 5 + 30];
    Sessao temp;

    while (fscanf(arqSessoes, "%d Sessao:\n", &numBloco) == 1) {
        fscanf(arqSessoes, "Codigo: %d\n", &temp.codigo);
        fscanf(arqSessoes, "Codigo filme: %d\n", &temp.codigoFilme);
        fscanf(arqSessoes, "Numero sala: %d\n", &temp.numeroSala);
        fscanf(arqSessoes, "Data: %d/%d/%d\n", &temp.data.dia, &temp.data.mes, &temp.data.ano);
        fscanf(arqSessoes, "Horario: %d:%d\n", &temp.horario.hora, &temp.horario.minuto);
        fscanf(arqSessoes, "Valor ingresso: %f\n", &temp.valorIngresso);
        fscanf(arqSessoes, "Fileiras: %d\n", &temp.fileiras);
        fscanf(arqSessoes, "Colunas: %d\n", &temp.colunas);
        fscanf(arqSessoes, "Assentos disponiveis: %d\n", &temp.assentosDisponiveis);

        fscanf(arqSessoes, "Status:");
        fgetc(arqSessoes);
        fgets(statusTexto, sizeof(statusTexto), arqSessoes);
        statusTexto[strcspn(statusTexto, "\r\n")] = '\0';

        if (strcmp(statusTexto, "Aberta") == 0) {
            temp.status = 1;
        } else if (strcmp(statusTexto, "Esgotada") == 0) {
            temp.status = 2;
        } else {
            temp.status = 0;
        }

        for (int r = 0; r < temp.fileiras; r++) {
            for (int c = 0; c < temp.colunas; c++) {
                temp.mapa[r][c] = 'L';
            }
        }

      if (fgets(linhaMapa, sizeof(linhaMapa), arqSessoes) != NULL &&
            fgets(linhaMapa, sizeof(linhaMapa), arqSessoes) != NULL) {

            for (int r = 0; r < temp.fileiras; r++) {
                if (fgets(linhaMapa, sizeof(linhaMapa), arqSessoes) != NULL) {
                    int tamLinha = (int) strlen(linhaMapa);
                    for (int c = 0; c < temp.colunas; c++) {
                        int pos = 5 + c * 4;
                        if (pos < tamLinha && (linhaMapa[pos] == 'L' || linhaMapa[pos] == 'M' || linhaMapa[pos] == 'X')) {
                            temp.mapa[r][c] = linhaMapa[pos];
                        }
                    }
                }
            }

            for (int k = 0; k < 4; k++) {
                fgets(linhaMapa, sizeof(linhaMapa), arqSessoes);
            }
        }

        atualizarAssentosSessao(&temp);

        Sessao *novoVetor = (Sessao *) realloc(*sessoes, (*quantidade + 1) * sizeof(Sessao));
        if (novoVetor == NULL) {
            printf("Erro de alocacao de memoria ao carregar sessoes!\n");
            break;
        }

        *sessoes = novoVetor;
        (*sessoes)[*quantidade] = temp;
        (*quantidade)++;
    }

    fclose(arqSessoes);
}

int verificarConflitoHorarioSala(Sessao *sessoes, int qtdSessoes, Filme *filmes, int qtdFilmes, int numeroSala, Data data, Horario horarioInicio, int duracaoNovoFilme, int codigoSessaoIgnorar) {
    if (sessoes == NULL || qtdSessoes == 0) {
        return 0;
    }

    int inicioNovo = horarioInicio.hora * 60 + horarioInicio.minuto;
    int fimNovo = inicioNovo + duracaoNovoFilme;

    for (int i = 0; i < qtdSessoes; i++) {
        if (sessoes[i].codigo == codigoSessaoIgnorar || sessoes[i].status == 0) {
            continue;
        }

        if (sessoes[i].numeroSala == numeroSala && sessoes[i].data.dia == data.dia && sessoes[i].data.mes == data.mes && sessoes[i].data.ano == data.ano) {

            int duracaoExistente = obterDuracaoFilme(filmes, qtdFilmes, sessoes[i].codigoFilme);
            int inicioExistente = sessoes[i].horario.hora * 60 + sessoes[i].horario.minuto;
            int fimExistente = inicioExistente + duracaoExistente;

            if (inicioNovo < fimExistente && fimNovo > inicioExistente) {
                printf("Conflito de horario! A sala %d ja tem a sessao %d agendada das %02d:%02d as %02d:%02d nesta data.\n", numeroSala, sessoes[i].codigo, sessoes[i].horario.hora, sessoes[i].horario.minuto, (fimExistente / 60) % 24, fimExistente % 60);
                return 1;
            }
        }
    }

    return 0;
}

int cadastrarSessao(Sessao **sessoes, int *quantidade, Filme *filmes, int qtdFilmes, Sala *salas, int qtdSalas) {
    if (qtdFilmes == 0 || qtdSalas == 0) {
        printf("\nE necessario ter pelo menos um filme e uma sala cadastrados para criar uma sessao!\n");
        return 0;
    }

    Sessao nova;
    Filme *filmeEscolhido = NULL;
    Sala *salaEscolhida = NULL;

    if (*quantidade == 0) {
        nova.codigo = 1;
    } else {
        nova.codigo = (*sessoes)[*quantidade - 1].codigo + 1;
    }

    printf("\n=== Ficha de cadastro de sessao ===\n");
    printf("Codigo da sessao: %d\n", nova.codigo);

    listarFilmes(filmes, qtdFilmes);
    do {
        printf("\nDigite o codigo do filme: ");
        scanf("%d", &nova.codigoFilme);
        filmeEscolhido = buscarFilmePorCodigo(filmes, qtdFilmes, nova.codigoFilme);

        if (filmeEscolhido != NULL && filmeEscolhido->status != 1) {
            printf("Este filme esta fora de cartaz! Escolha um filme em cartaz.\n");
            filmeEscolhido = NULL;
        }
    } while (filmeEscolhido == NULL);

    listarSalas(salas, qtdSalas);
    do {
        printf("\nDigite o numero da sala: ");
        scanf("%d", &nova.numeroSala);
        salaEscolhida = buscarSalaPorNumero(salas, qtdSalas, nova.numeroSala);

        if (salaEscolhida != NULL && salaEscolhida->status != 1) {
            printf("Esta sala nao esta disponivel no momento! Escolha uma sala disponivel.\n");
            salaEscolhida = NULL;
        }
    } while (salaEscolhida == NULL);

    int lidos;
    int conflito;
  do {
        do {
            printf("Data da sessao (DD/MM/AAAA): ");
            lidos = scanf("%d/%d/%d", &nova.data.dia, &nova.data.mes, &nova.data.ano);
            if (lidos != 3) {
                while (getchar() != '\n');
                nova.data.dia = 0;
            }

            if (!validarData(nova.data)) {
                printf("Data invalida! Verifique dia, mes e ano >= 2026 (formato DD/MM/AAAA).\n");
            }
        } while (!validarData(nova.data));

        do {
            printf("Horario da sessao (HH:MM): ");
            lidos = scanf("%d:%d", &nova.horario.hora, &nova.horario.minuto);
            if (lidos != 2) {
                while (getchar() != '\n');
                nova.horario.hora = -1;
            }

            if (!validarHorario(nova.horario)) {
                printf("Horario invalido! Digite hora entre 00-23 e minuto entre 00-59.\n");
            }
        } while (!validarHorario(nova.horario));

        conflito = verificarConflitoHorarioSala(*sessoes, *quantidade, filmes, qtdFilmes, nova.numeroSala, nova.data, nova.horario, filmeEscolhido->ficha.duracao, -1);
    } while (conflito);

    do {
        printf("Valor do ingresso inteiro (R$): ");
        scanf("%f", &nova.valorIngresso);
        if (nova.valorIngresso <= 0) {
            printf("Valor invalido! Digite um preco maior que zero.\n");
        }
    } while (nova.valorIngresso <= 0);

    copiarMapaParaSessao(&nova, *salaEscolhida);
    if (nova.assentosDisponiveis > 0) {
        nova.status = 1;
    } else {
        nova.status = 2;
    }

    Sessao *temp = (Sessao *) realloc(*sessoes, (*quantidade + 1) * sizeof(Sessao));
    if (temp == NULL) {
        printf("Erro de alocacao! Nao foi possivel cadastrar essa sessao.\n");
        return 0;
    }

    *sessoes = temp;
    (*sessoes)[*quantidade] = nova;
    (*quantidade)++;

    printf("\nSessao cadastrada com sucesso! Codigo: %d | Assentos livres: %d\n",
           nova.codigo, nova.assentosDisponiveis);
    return 1;
}

void exibirSessao(Sessao ses, Filme *filmes, int qtdFilmes) {
    char tituloFilme[100] = "Filme nao encontrado";

    for (int i = 0; i < qtdFilmes; i++) {
        if (filmes[i].codigo == ses.codigoFilme) {
            strcpy(tituloFilme, filmes[i].titulo);
            break;
        }
    }

    printf("Sessao %d | Filme: %s (Cod %d) | Sala %d | %02d/%02d/%04d as %02d:%02d | R$ %.2f | Livres: %d | Status: ", ses.codigo, tituloFilme, ses.codigoFilme, ses.numeroSala, ses.data.dia, ses.data.mes, ses.data.ano, ses.horario.hora, ses.horario.minuto, ses.valorIngresso, ses.assentosDisponiveis);

    if (ses.status == 1) {
        printf("Aberta\n");
    } else if (ses.status == 2) {
        printf("Esgotada\n");
    } else {
        printf("Cancelada\n");
    }
}

void listarSessoes(Sessao *sessoes, int quantidade, Filme *filmes, int qtdFilmes) {
    if (quantidade == 0) {
        printf("\nNenhuma sessao cadastrada no momento!\n");
        return;
    }

    printf("\n=== Lista de sessoes (%d) ===\n", quantidade);
    for (int i = 0; i < quantidade; i++) {
        exibirSessao(sessoes[i], filmes, qtdFilmes);
    }
}

Sessao* buscarSessaoPorCodigo(Sessao *sessoes, int quantidade, int codigo) {
    Sessao *ptr = sessoes;
    for (int i = 0; i < quantidade; i++) {
        if ((ptr + i)->codigo == codigo) {
            return (ptr + i);
        }
    }

    printf("\nSessao com o codigo %d nao encontrada!\n", codigo);
    return NULL;
}

void editarSessao(Sessao *ses, Sessao *sessoes, int qtdSessoes, Filme *filmes, int qtdFilmes) {
    if (ses == NULL) {
        return;
    }

    int opcao, lidos;
    int duracao = obterDuracaoFilme(filmes, qtdFilmes, ses->codigoFilme);

    do {
        printf("\n=== Editando sessao %d ===\n", ses->codigo);
        exibirSessao(*ses, filmes, qtdFilmes);
        printf("\nO que deseja alterar?\n");
        printf("1 - Data\n");
        printf("2 - Horario\n");
        printf("3 - Valor do ingresso\n");
        printf("4 - Status da sessao\n");
        printf("5 - Visualizar mapa de assentos\n");
        printf("0 - Concluir edicao\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: {
                Data novaData;
                do {
                    printf("Nova Data (DD/MM/AAAA): ");
                    lidos = scanf("%d/%d/%d", &novaData.dia, &novaData.mes, &novaData.ano);
                    if (lidos != 3) {
                        while (getchar() != '\n');
                        novaData.dia = 0;
                    }

                    if (!validarData(novaData)) {
                        printf("Data invalida! Verifique dia, mes e ano >= 2026 (formato DD/MM/AAAA).\n");
                    }
                } while (!validarData(novaData));

                if (ses->status != 0 && verificarConflitoHorarioSala(sessoes, qtdSessoes, filmes, qtdFilmes, ses->numeroSala, novaData, ses->horario, duracao, ses->codigo)) {
                    printf("Alteracao de data cancelada devido ao conflito de horario.\n");
                } else {
                    ses->data = novaData;
                    printf("Data atualizada!\n");
                }
                break;
            }

            case 2: {
                Horario novoHorario;
                do {
                    printf("Novo Horario (HH:MM): ");
                    lidos = scanf("%d:%d", &novoHorario.hora, &novoHorario.minuto);
                    if (lidos != 2) {
                        while (getchar() != '\n');
                        novoHorario.hora = -1;
                    }

                    if (!validarHorario(novoHorario)) {
                        printf("Horario invalido! Digite hora entre 00-23 e minuto entre 00-59.\n");
                    }
                } while (!validarHorario(novoHorario));

                if (ses->status != 0 && verificarConflitoHorarioSala(sessoes, qtdSessoes, filmes, qtdFilmes, ses->numeroSala, ses->data, novoHorario, duracao, ses->codigo)) {
                    printf("Alteracao de horario cancelada devido ao conflito de horario.\n");
                } else {
                    ses->horario = novoHorario;
                    printf("Horario atualizado!\n");
                }
                break;
            }

            case 3:
                do {
                    printf("Novo Valor do ingresso (R$): ");
                    scanf("%f", &ses->valorIngresso);
                    if (ses->valorIngresso <= 0) {
                        printf("Valor invalido! Digite um preco maior que zero.\n");
                    }
                } while (ses->valorIngresso <= 0);
                printf("Valor atualizado!\n");
                break;

            case 4: {
                int novoStatus;
                do {
                    printf("\nStatus da sessao:\n");
                    printf("1 - Aberta\n");
                    printf("2 - Esgotada\n");
                    printf("0 - Cancelada\n");
                    printf("Novo Status: ");
                    scanf("%d", &novoStatus);

                    if (novoStatus < 0 || novoStatus > 2) {
                        printf("Status invalido! Digite 1, 2 ou 0.\n");
                    }
                } while (novoStatus < 0 || novoStatus > 2);

                if (ses->status == 0 && novoStatus != 0 && verificarConflitoHorarioSala(sessoes, qtdSessoes, filmes, qtdFilmes, ses->numeroSala, ses->data, ses->horario, duracao, ses->codigo)) {
                    printf("Nao e possivel reativar a sessao pois ja existe outra sessao nesse horario.\n");
                } else {
                    ses->status = novoStatus;
                    printf("Status atualizado!\n");
                }
                break;
            }

            case 5:
                exibirMapaSessao(*ses);
                break;

            case 0:
                printf("Edicao concluida!\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }
    } while (opcao != 0);
}
