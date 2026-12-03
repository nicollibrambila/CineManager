#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sala.h"

void inicializarMapaSala(Sala *s){
    if (s == NULL){
        return;
    }

    for (int i = 0; i < s->fileiras; i++){
        for (int j = 0; j < s->colunas; j++){
            s->mapa[i][j] = 'L';
        }
    }
    s->capacidade = s->fileiras * s->colunas;
}

void atualizarCapacidadeSala(Sala *s){
    if (s == NULL){
        return;
    }

    int livre = 0;
    for (int i = 0; i < s->fileiras; i++){
        for (int j = 0; j < s->colunas; j++){
            if (s->mapa[i][j] == 'L'){
                livre++;
            }
        }
    }
    s->capacidade = livre;
}

int converterFileiraParaIndice(char letra, int totalFileiras){
    if (letra >= 'a' && letra <= 'z'){
        letra = letra - ('a' - 'A');
    }

    int indice = letra - 'A';

    if (indice < 0 || indice >= totalFileiras){
        return -1;
    }

    return indice;
}

void exibirMapaSala(Sala s){
    char ultimaFileira = 'A' + s.fileiras - 1;

    printf("\n=== Mapa da sala %d (Fileiras A-%c | Colunas 1-%d | Capacidade: %d) ===\n\n", s.numeroSala, ultimaFileira, s.colunas, s.capacidade);

    printf("    ");
    for (int j = 0; j < s.colunas; j++){
        if (j+1 < 10){
            printf(" %d  ", j + 1);
        } else {
            printf("%d  ", j + 1);
        }
    }
    printf("\n");

    for (int i = 0; i < s.fileiras; i++){
        printf(" %c  ", 'A' + i);
        for (int j = 0; j < s.colunas; j++){
            printf("[%c] ", s.mapa[i][j]);
        }
        printf("\n");
    }
    printf("\n    ");
    for (int j = 0; j < s.colunas; j++) {
        printf("====");
    }
    printf("\n    [ TELA DO CINEMA ]\n");
    printf("    Legenda: [L] Livre | [X] Ocupado | [M] Manutencao\n");
}

void gerenciarAssentosManutencao(Sala *s){
    if (s == NULL){
        return;
    }

    char fileira;
    int coluna, lin;

    do {
        exibirMapaSala(*s);

        do {
            printf("\nDigite a letra da fileira (A-%c) ou 0 para voltar: ", 'A' + s->fileiras - 1);
            scanf(" %c", &fileira);

            if (fileira == '0') {
                lin = 0;
            } else {
                lin = converterFileiraParaIndice(fileira, s->fileiras);
                if (lin == -1) {
                    printf("Fileira invalida! Escolha entre A e %c.\n", 'A' + s->fileiras - 1);
                }
            }
        } while (lin == -1);

        if (fileira != '0') {
            do {
                printf("Digite o numero da coluna (1-%d): ", s->colunas);
                scanf("%d", &coluna);

                if (coluna < 1 || coluna > s->colunas) {
                    printf("Coluna invalida! Escolha entre 1 e %d.\n", s->colunas);
                }
            } while (coluna < 1 || coluna > s->colunas);

            int col = coluna - 1;

            if (s->mapa[lin][col] == 'L') {
                s->mapa[lin][col] = 'M';
                printf("Assento %c%d marcado como EM MANUTENCAO [M].\n", 'A' + lin, coluna);
            } else if (s->mapa[lin][col] == 'M') {
                s->mapa[lin][col] = 'L';
                printf("Assento %c%d liberado para uso [L].\n", 'A' + lin, coluna);
            }
            atualizarCapacidadeSala(s);
        }
    } while (fileira != '0');
}

int salvarSalas(Sala *salas, int quantidade){
    FILE *arqSalas = fopen(ARQ_SALAS, "w");

    if (arqSalas == NULL){
        printf("Erro na abertura do arquivo. Fim do programa!\n");
        return 0;
    }

    fprintf(arqSalas, "Lista de salas\n");

    for (int i = 0; i < quantidade; i++){
        fprintf(arqSalas, "%d Sala:\n", i + 1);
        fprintf(arqSalas, "Numero: %d\n", salas[i].numeroSala);
        fprintf(arqSalas, "Fileiras: %d\n", salas[i].fileiras);
        fprintf(arqSalas, "Colunas: %d\n", salas[i].colunas);
        fprintf(arqSalas, "Capacidade: %d\n", salas[i].capacidade);

        if (salas[i].tipo == 1) {
            fprintf(arqSalas, "Tipo: 2D\n");
        } else if (salas[i].tipo == 2) {
            fprintf(arqSalas, "Tipo: 3D\n");
        } else {
            fprintf(arqSalas, "Tipo: IMAX\n");
        }

        if (salas[i].status == 1) {
            fprintf(arqSalas, "Status: Disponivel\n");
        } else if (salas[i].status == 2){
            fprintf(arqSalas, "Status: Ocupada\n");
        } else {
            fprintf(arqSalas, "Status: Em manutencao\n");
        }

        fprintf(arqSalas, "Mapa:\n");
        fprintf(arqSalas, "    ");
        for (int j = 0; j < salas[i].colunas; j++) {
            if (j + 1 < 10) {
                fprintf(arqSalas, " %d  ", j + 1);
            } else {
                fprintf(arqSalas, "%d  ", j + 1);
            }
        }
        fprintf(arqSalas, "\n");

        for (int r = 0; r < salas[i].fileiras; r++) {
            fprintf(arqSalas, " %c  ", 'A' + r);
            for (int c = 0; c < salas[i].colunas; c++) {
                fprintf(arqSalas, "[%c] ", salas[i].mapa[r][c]);
            }
            fprintf(arqSalas, "\n");
        }

        fprintf(arqSalas, "\n    ");
        for (int j = 0; j < salas[i].colunas; j++) {
            fprintf(arqSalas, "====");
        }
        fprintf(arqSalas, "\n    [ TELA DO CINEMA ]\n");
        fprintf(arqSalas, "    Legenda: [L] Livre | [X] Ocupado | [M] Manutencao\n\n");
    }
    fclose(arqSalas);
    return 1;
}

void carregarSalas(Sala **salas, int *quantidade){
    FILE *arqSalas = fopen(ARQ_SALAS, "r");
    *salas = NULL;
    *quantidade = 0;

    if (arqSalas == NULL){
        return;
    }

    char cabecalho[100];
    if (fgets(cabecalho, sizeof(cabecalho), arqSalas) == NULL){
        fclose(arqSalas);
        return;
    }

    int numBloco;
    char tipoTexto[20];
    char statusTexto[30];
    char linhaMapa[MAX_COLUNAS * 5 + 36];
    Sala temp;

    while (fscanf(arqSalas, "%d Sala:\n", &numBloco) == 1) {
        fscanf(arqSalas, "Numero: %d\n", &temp.numeroSala);
        fscanf(arqSalas, "Fileiras: %d\n", &temp.fileiras);
        fscanf(arqSalas, "Colunas: %d\n", &temp.colunas);
        fscanf(arqSalas, "Capacidade: %d\n", &temp.capacidade);

        fscanf(arqSalas, "Tipo:");
        fgetc(arqSalas);
        fgets(tipoTexto, sizeof(tipoTexto), arqSalas);
        tipoTexto[strcspn(tipoTexto, "\r\n")] = '\0';

        if (strcmp(tipoTexto, "2D") == 0) {
            temp.tipo = 1;
        } else if (strcmp(tipoTexto, "3D") == 0) {
            temp.tipo = 2;
        } else {
            temp.tipo = 3;
        }

        fscanf(arqSalas, "Status:");
        fgetc(arqSalas);
        fgets(statusTexto, sizeof(statusTexto), arqSalas);
        statusTexto[strcspn(statusTexto, "\r\n")] = '\0';

        if (strcmp(statusTexto, "Disponivel") == 0) {
            temp.status = 1;
        } else if (strcmp(statusTexto, "Ocupada") == 0) {
            temp.status = 2;
        } else {
            temp.status = 0;
        }

        inicializarMapaSala(&temp);

        if (fgets(linhaMapa, sizeof(linhaMapa), arqSalas) != NULL && fgets(linhaMapa, sizeof(linhaMapa), arqSalas) != NULL) {

            for (int r = 0; r < temp.fileiras; r++) {
                if (fgets(linhaMapa, sizeof(linhaMapa), arqSalas) != NULL) {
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
                fgets(linhaMapa, sizeof(linhaMapa), arqSalas);
            }
        }

        atualizarCapacidadeSala(&temp);

        Sala *novoVetor = (Sala *) realloc(*salas, (*quantidade + 1) * sizeof(Sala));
        if (novoVetor == NULL) {
            printf("Erro de alocacao de memoria ao carregar salas!\n");
            break;
        }

        *salas = novoVetor;
        (*salas)[*quantidade] = temp;
        (*quantidade)++;
    }

    fclose(arqSalas);
}

int cadastrarSala(Sala **salas, int *quantidade){
    Sala nova;

    if (*quantidade == 0){
        nova.numeroSala = 1;
    } else {
        nova.numeroSala = (*salas)[*quantidade - 1].numeroSala + 1;
    }

    printf("\n=== Ficha de cadastro de sala ===\n");
    printf("Numero da sala: %d\n", nova.numeroSala);

    do{
        printf("Quantidade de fileiras (1 a %d - letra A ate J):", MAX_FILEIRAS);
        scanf("%d", &nova.fileiras);
        if(nova.fileiras <= 0 || nova.fileiras > MAX_FILEIRAS){
            printf("Quantidade invalida! Digite um valor entre 1 e %d\n", MAX_FILEIRAS);
        }
    } while (nova.fileiras <= 0 || nova.fileiras > MAX_FILEIRAS);

    do {
        printf("Quantidade de assentos por fileira (1 a %d): ", MAX_COLUNAS);
        scanf("%d", &nova.colunas);
        if (nova.colunas <= 0 || nova.colunas > MAX_COLUNAS) {
            printf("Quantidade invalida! Digite um valor entre 1 e %d.\n", MAX_COLUNAS);
        }
    } while (nova.colunas <= 0 || nova.colunas > MAX_COLUNAS);

    inicializarMapaSala(&nova);
    printf("Configuracao: Fileiras A-%c | Colunas 1-%d | Capacidade total: %d lugares\n", 'A' + nova.fileiras - 1, nova.colunas, nova.capacidade);

    do {
        printf("\nTipo da sala:\n");
        printf("1 - 2D\n");
        printf("2 - 3D\n");
        printf("3 - IMAX\n");
        printf("Tipo: ");
        scanf("%d", &nova.tipo);

        if (nova.tipo < 1 || nova.tipo > 3) {
            printf("Tipo invalido! Escolha 1, 2 ou 3.\n");
        }
    } while (nova.tipo < 1 || nova.tipo > 3);

    do {
        printf("\nStatus da sala:\n");
        printf("1 - Disponivel\n");
        printf("2 - Ocupada\n");
        printf("0 - Em manutencao\n");
        printf("Status: ");
        scanf("%d", &nova.status);

        if (nova.status < 0 || nova.status > 2) {
            printf("Status invalido! Digite 1, 2 ou 0.\n");
        }
    } while (nova.status < 0 || nova.status > 2);

    Sala *temp = (Sala *) realloc(*salas, (*quantidade + 1) * sizeof(Sala));
    if (temp == NULL) {
        printf("Erro de alocacao! Nao foi possivel cadastrar essa sala.\n");
        return 0;
    }

    *salas = temp;
    (*salas)[*quantidade] = nova;
    (*quantidade)++;

    printf("\nSala cadastrada com sucesso! Numero: %d\n", nova.numeroSala);
    return 1;
}

void exibirSala(Sala s){
    char ultimaFileira = 'A' + s.fileiras - 1;

    printf("Sala %d | Fileiras: A-%c | Colunas: 1-%d (%d lugares disponiveis) | Tipo: ", s.numeroSala, ultimaFileira, s.colunas, s.capacidade);

    if (s.tipo == 1) {
        printf("2D");
    } else if (s.tipo == 2) {
        printf("3D");
    } else {
        printf("IMAX");
    }

    printf(" | Status: ");
    if (s.status == 1) {
        printf("Disponivel\n");
    } else if (s.status == 2) {
        printf("Ocupada\n");
    } else {
        printf("Em manutencao\n");
    }
}

void listarSalas(Sala *salas, int quantidade){
    if (quantidade == 0) {
        printf("\nNenhuma sala cadastrada no momento!\n");
        return;
    }

    printf("\n=== Lista de salas (%d) ===\n", quantidade);
    for (int i = 0; i < quantidade; i++) {
        exibirSala(salas[i]);
    }
}

Sala* buscarSalaPorNumero(Sala *salas, int quantidade, int numero){
    Sala *ptr = salas;
    for (int i = 0; i < quantidade; i++) {
        if ((ptr + i)->numeroSala == numero) {
            return (ptr + i);
        }
    }

    printf("\nSala numero %d nao encontrada!\n", numero);
    return NULL;
}

void editarSala(Sala *s){
    if (s == NULL) {
        return;
    }

    int opcao;

    do {
        printf("\n=== Editando sala %d ===\n", s->numeroSala);
        exibirSala(*s);
        printf("\nO que deseja alterar?\n");
        printf("1 - Dimensoes (fileiras A-J e colunas 1-15)\n");
        printf("2 - Tipo da sala\n");
        printf("3 - Status geral da sala\n");
        printf("4 - Visualizar mapa de assentos\n");
        printf("5 - Gerenciar assentos em manutencao\n");
        printf("0 - Concluir edicao\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                do {
                    printf("Nova quantidade de fileiras (1 a %d - letras A ate J): ", MAX_FILEIRAS);
                    scanf("%d", &s->fileiras);
                    if (s->fileiras <= 0 || s->fileiras > MAX_FILEIRAS) {
                        printf("Quantidade invalida! Digite um valor entre 1 e %d.\n", MAX_FILEIRAS);
                    }
                } while (s->fileiras <= 0 || s->fileiras > MAX_FILEIRAS);

                do {
                    printf("Nova quantidade de colunas (1 a %d): ", MAX_COLUNAS);
                    scanf("%d", &s->colunas);
                    if (s->colunas <= 0 || s->colunas > MAX_COLUNAS) {
                        printf("Quantidade invalida! Digite um valor entre 1 e %d.\n", MAX_COLUNAS);
                    }
                } while (s->colunas <= 0 || s->colunas > MAX_COLUNAS);

                inicializarMapaSala(s);
                printf("Dimensoes atualizadas! Fileiras A-%c | Colunas 1-%d (%d lugares).\n", 'A' + s->fileiras - 1, s->colunas, s->capacidade);
                break;

            case 2:
                do {
                    printf("\nTipo da sala:\n");
                    printf("1 - 2D\n");
                    printf("2 - 3D\n");
                    printf("3 - IMAX\n");
                    printf("Novo Tipo: ");
                    scanf("%d", &s->tipo);

                    if (s->tipo < 1 || s->tipo > 3) {
                        printf("Tipo invalido! Escolha 1, 2 ou 3.\n");
                    }
                } while (s->tipo < 1 || s->tipo > 3);
                printf("Tipo atualizado!\n");
                break;

            case 3:
                do {
                    printf("\nStatus da sala:\n");
                    printf("1 - Disponivel\n");
                    printf("2 - Ocupada\n");
                    printf("0 - Em manutencao\n");
                    printf("Novo Status: ");
                    scanf("%d", &s->status);

                    if (s->status < 0 || s->status > 2) {
                        printf("Status invalido! Digite 1, 2 ou 0.\n");
                    }
                } while (s->status < 0 || s->status > 2);
                printf("Status atualizado!\n");
                break;

            case 4:
                exibirMapaSala(*s);
                break;

            case 5:
                gerenciarAssentosManutencao(s);
                break;

            case 0:
                printf("Edicao concluida!\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }
    } while (opcao != 0);
}
