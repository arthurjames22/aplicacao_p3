#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "consultas.h"

// Listas predefinidas (cada especialidade ja vinculada a um hospital)
const char *ESPECIALIDADES[QTD_ESPECIALIDADES] = {"Cardiologia", "Ortopedia", "Dermatologia"};
const char *HOSPITAIS[QTD_ESPECIALIDADES]      = {"Hospital Central", "Clinica Vida", "Hospital Sao Lucas"};
const char *DIAS[QTD_DIAS]                     = {"Segunda-feira", "Terca-feira", "Quinta-feira", "Sexta-feira"};
const char *PERIODOS[QTD_PERIODOS] = {"Manha", "Tarde"};

void gerarDisponibilidade(int disp[QTD_ESPECIALIDADES][QTD_DIAS][QTD_PERIODOS]) {
    for (int i = 0; i < QTD_ESPECIALIDADES; i++) {
        for (int j = 0; j < QTD_DIAS; j++) {
            for (int k = 0; k < QTD_PERIODOS; k++) {
                disp[i][j][k] = rand() % 2; // 0 = indisponivel, 1 = disponivel
            }
        }
    }
}

void atualizarDisponibilidade(
    Consulta lista[], 
    int totalConsultas,
    int disp[QTD_ESPECIALIDADES][QTD_DIAS][QTD_PERIODOS]) {

    for (int i = 0; i < totalConsultas; i++) {
        for (int j = 0; j < QTD_ESPECIALIDADES; j++) {
            for (int k = 0; k < QTD_DIAS; k++) {
                for (int p = 0; p < QTD_PERIODOS; p++) {

                if (strcmp(lista[i].status, "Agendada") == 0 &&
                    (strcmp(lista[i].especialidade, ESPECIALIDADES[j]) == 0 &&
                    strcmp(lista[i].dia, DIAS[k]) == 0 &&
                    strcmp(lista[i].periodo, PERIODOS[p]) == 0)) {

                    disp[j][k][p] = 0;

                        
                        }
                }
            }
        }
    }
}


void marcarConsulta(Consulta lista[], int *totalConsultas,
                    char usuarioLogado[],
                    int disp[QTD_ESPECIALIDADES][QTD_DIAS][QTD_PERIODOS]) {

    if (*totalConsultas >= MAX_CONSULTAS) {
        printf("\nLimite maximo de consultas atingido!\n");
        return;
    }

    int esp, dia, periodo;
    int temVaga = 0;
    int caractere;

    // Escolha da especialidade
    printf("\n=== ESCOLHA A ESPECIALIDADE ===\n");

    for (int i = 0; i < QTD_ESPECIALIDADES; i++) {
        printf("%d - %s\n", i + 1, ESPECIALIDADES[i]);
    }

    printf("Opcao: ");

    if (scanf("%d", &esp) != 1) {
        while ((caractere = getchar()) != '\n' && caractere != EOF);
        printf("\nEntrada invalida!\n");
        return;
    }

    while ((caractere = getchar()) != '\n' && caractere != EOF);

    esp--;

    if (esp < 0 || esp >= QTD_ESPECIALIDADES) {
        printf("\nEspecialidade invalida!\n");
        return;
    }

    // Escolha do dia
    printf("\n=== DIAS DISPONIVEIS PARA %s ===\n", ESPECIALIDADES[esp]);

    for (int j = 0; j < QTD_DIAS; j++) {

        temVaga = 0;

        for (int p = 0; p < QTD_PERIODOS; p++) {
            if (disp[esp][j][p] == 1) {
                temVaga = 1;
            }
        }

        if (temVaga) {
            printf("%d - %s\n", j + 1, DIAS[j]);
        }
    }

    printf("Escolha o numero do dia: ");

    if (scanf("%d", &dia) != 1) {
        while ((caractere = getchar()) != '\n' && caractere != EOF);
        printf("\nEntrada invalida!\n");
        return;
    }

    while ((caractere = getchar()) != '\n' && caractere != EOF);

    dia--;

    if (dia < 0 || dia >= QTD_DIAS) {
        printf("\nDia invalido!\n");
        return;
    }

    // Verifica se existe algum periodo disponivel
    temVaga = 0;

    for (int p = 0; p < QTD_PERIODOS; p++) {
        if (disp[esp][dia][p] == 1) {
            temVaga = 1;
        }
    }

    if (!temVaga) {
        printf("\nNao ha vagas nesse dia!\n");
        return;
    }

    // Escolha do periodo
    printf("\n=== PERIODOS DISPONIVEIS ===\n");

    for (int p = 0; p < QTD_PERIODOS; p++) {
        if (disp[esp][dia][p] == 1) {
            printf("%d - %s\n", p + 1, PERIODOS[p]);
        }
    }

    printf("Escolha o periodo: ");

    if (scanf("%d", &periodo) != 1) {
        while ((caractere = getchar()) != '\n' && caractere != EOF);
        printf("\nEntrada invalida!\n");
        return;
    }

    while ((caractere = getchar()) != '\n' && caractere != EOF);

    periodo--;

    if (periodo < 0 || periodo >= QTD_PERIODOS ||
        disp[esp][dia][periodo] == 0) {

        printf("\nPeriodo invalido ou indisponivel!\n");
        return;
    }

    // Confirma os dados antes de salvar
    printf("\n=== CONFIRMACAO DA CONSULTA ===\n");
    printf("Especialidade: %s\n", ESPECIALIDADES[esp]);
    printf("Hospital: %s\n", HOSPITAIS[esp]);
    printf("Dia: %s\n", DIAS[dia]);
    printf("Periodo: %s\n", PERIODOS[periodo]);

    printf("\nDeseja confirmar? (1 - Sim / 0 - Nao): ");

    int confirmar;

    if (scanf("%d", &confirmar) != 1) {
        while ((caractere = getchar()) != '\n' && caractere != EOF);
        printf("\nEntrada invalida!\n");
        return;
    }

    while ((caractere = getchar()) != '\n' && caractere != EOF);

    if (confirmar != 1) {
        printf("\nAgendamento cancelado.\n");
        return;
    }

    // Salva os dados no vetor
    strcpy(lista[*totalConsultas].usuarioDono, usuarioLogado);
    strcpy(lista[*totalConsultas].especialidade, ESPECIALIDADES[esp]);
    strcpy(lista[*totalConsultas].hospital, HOSPITAIS[esp]);
    strcpy(lista[*totalConsultas].dia, DIAS[dia]);
    strcpy(lista[*totalConsultas].periodo, PERIODOS[periodo]);
    strcpy(lista[*totalConsultas].status, "Agendada");

    (*totalConsultas)++;

    // Atualiza a disponibilidade
    disp[esp][dia][periodo] = 0;

    salvarConsultas(lista, *totalConsultas);

    printf("\nConsulta marcada com sucesso!\n");
}


void listarConsultas(Consulta lista[], int totalConsultas, char usuarioLogado[]) {
    int encontrou = 0;

    printf("\n=== SUAS CONSULTAS MARCADAS ===\n");
    for (int i = 0; i < totalConsultas; i++) {
       if (strcmp(lista[i].usuarioDono, usuarioLogado) == 0 &&
            strcmp(lista[i].status, "Agendada") == 0) {
            printf("- %s | %s | %s | %s\n",
            lista[i].especialidade,
            lista[i].hospital,
            lista[i].dia,
            lista[i].periodo);
            encontrou = 1;
        }
    }

    if (!encontrou) {
        printf("Voce ainda nao possui consultas marcadas.\n");
    }
}

void cancelarConsulta(
    Consulta lista[],
    int *totalConsultas,
    char usuarioLogado[],
    int disp[QTD_ESPECIALIDADES][QTD_DIAS][QTD_PERIODOS]) {

    int indices[MAX_CONSULTAS];
    int quantidade = 0;
    int opcao, confirmar;
    int caractere;

    printf("\n=== CANCELAR CONSULTA ===\n");

    for (int i = 0; i < *totalConsultas; i++) {

        if (strcmp(lista[i].usuarioDono, usuarioLogado) == 0 &&
            strcmp(lista[i].status, "Agendada") == 0) {

            indices[quantidade] = i;

            printf("\n%d - %s | %s | %s | %s\n",
                   quantidade + 1,
                   lista[i].especialidade,
                   lista[i].hospital,
                   lista[i].dia,
                   lista[i].periodo);

            quantidade++;
        }
    }

    if (quantidade == 0) {
        printf("\nVoce nao possui consultas para cancelar.\n");
        return;
    }

    printf("\nEscolha a consulta que deseja cancelar: ");

    if (scanf("%d", &opcao) != 1) {
        while ((caractere = getchar()) != '\n' && caractere != EOF);
        printf("\nEntrada invalida!\n");
        return;
    }

    while ((caractere = getchar()) != '\n' && caractere != EOF);

    if (opcao < 1 || opcao > quantidade) {
        printf("\nOpcao invalida!\n");
        return;
    }

    int indice = indices[opcao - 1];

    printf("\n=== CONFIRMACAO DO CANCELAMENTO ===\n");
    printf("Especialidade: %s\n", lista[indice].especialidade);
    printf("Hospital: %s\n", lista[indice].hospital);
    printf("Dia: %s\n", lista[indice].dia);
    printf("Periodo: %s\n", lista[indice].periodo);

    printf("\nDeseja realmente cancelar? (1 - Sim / 0 - Nao): ");

    if (scanf("%d", &confirmar) != 1) {
        while ((caractere = getchar()) != '\n' && caractere != EOF);
        printf("\nEntrada invalida!\n");
        return;
    }

    while ((caractere = getchar()) != '\n' && caractere != EOF);

    if (confirmar != 1) {
        printf("\nCancelamento interrompido.\n");
        return;
    }

    int esp = -1, dia = -1, periodo = -1;

    for (int i = 0; i < QTD_ESPECIALIDADES; i++) {
        if (strcmp(lista[indice].especialidade, ESPECIALIDADES[i]) == 0) {
            esp = i;
        }
    }

    for (int i = 0; i < QTD_DIAS; i++) {
        if (strcmp(lista[indice].dia, DIAS[i]) == 0) {
            dia = i;
        }
    }

    for (int i = 0; i < QTD_PERIODOS; i++) {
        if (strcmp(lista[indice].periodo, PERIODOS[i]) == 0) {
            periodo = i;
        }
    }

    strcpy(lista[indice].status, "Cancelada");

    if (esp != -1 && dia != -1 && periodo != -1) {
        disp[esp][dia][periodo] = 1;
    }

    atualizarDisponibilidade(lista, *totalConsultas, disp);

    salvarConsultas(lista, *totalConsultas);

    printf("\nConsulta cancelada com sucesso!\n");
}

void menuUsuario(Consulta lista[], int *totalConsultas, char usuarioLogado[]) {
    int disp[QTD_ESPECIALIDADES][QTD_DIAS][QTD_PERIODOS];
    int opcao;

    gerarDisponibilidade(disp);

    atualizarDisponibilidade(lista, *totalConsultas, disp);

    do {
        printf("\n==== MENU DO USUARIO (%s) ====\n", usuarioLogado);
        printf("0 - Voltar (Logout)\n");
        printf("1 - Marcar consulta\n");
        printf("2 - Verificar consultas marcadas\n");
        printf("3 - Cancelar consulta\n");
        printf("Escolha: ");

        if (scanf("%d", &opcao) != 1) {

        int caractere;

        while ((caractere = getchar()) != '\n' && caractere != EOF) {
    }

        printf("\nEntrada invalida! Digite um numero.\n");

        opcao = -1;

        continue;
}

getchar();
        
        

        switch (opcao) {
            case 0:
                printf("Voltando ao menu inicial...\n");
                break;
            case 1:
                marcarConsulta(lista, totalConsultas, usuarioLogado, disp);
                break;
            case 2:
                listarConsultas(lista, *totalConsultas, usuarioLogado);
                break;
            case 3:
                cancelarConsulta(lista, totalConsultas, usuarioLogado, disp);
                break;
            default:
                printf("Opcao invalida!\n");
        }
    } while (opcao != 0);
}

void salvarConsultas(Consulta lista[], int totalConsultas) {
    FILE *arquivo = fopen("consultas.txt", "w");
    if (arquivo == NULL) {
        printf("Erro ao abrir arquivo de consultas para salvar.\n");
        return;
    }

    for (int i = 0; i < totalConsultas; i++) {
        fprintf(arquivo, "%s;%s;%s;%s;%s;%s\n",
                lista[i].usuarioDono,
                lista[i].especialidade,
                lista[i].hospital,
                lista[i].dia,
                lista[i].periodo,
                lista[i].status);
    }

    fclose(arquivo);
}


void carregarConsultas(Consulta lista[], int *totalConsultas) {

    FILE *arquivo = fopen("consultas.txt", "r");

    if (arquivo == NULL) {
        return;
    }

    while (*totalConsultas < MAX_CONSULTAS &&
          fscanf(arquivo, " %49[^;];%29[^;];%29[^;];%19[^;];%9[^;];%14[^\n]",
            lista[*totalConsultas].usuarioDono,
            lista[*totalConsultas].especialidade,
            lista[*totalConsultas].hospital,
            lista[*totalConsultas].dia,
            lista[*totalConsultas].periodo,
            lista[*totalConsultas].status) == 6) {
        (*totalConsultas)++;
    }

    fclose(arquivo);
}
