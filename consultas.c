#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "consultas.h"

// Listas predefinidas (cada especialidade ja vinculada a um hospital)
const char *ESPECIALIDADES[QTD_ESPECIALIDADES] = {"Cardiologia", "Ortopedia", "Dermatologia"};
const char *HOSPITAIS[QTD_ESPECIALIDADES]      = {"Hospital Central", "Clinica Vida", "Hospital Sao Lucas"};
const char *DIAS[QTD_DIAS]                     = {"Segunda-feira", "Terca-feira", "Quinta-feira", "Sexta-feira"};

void gerarDisponibilidade(int disp[QTD_ESPECIALIDADES][QTD_DIAS]) {
    for (int i = 0; i < QTD_ESPECIALIDADES; i++) {
        for (int j = 0; j < QTD_DIAS; j++) {
            disp[i][j] = rand() % 2; // 0 = indisponivel, 1 = disponivel
        }
    }
}

void marcarConsulta(Consulta lista[], int *totalConsultas, char usuarioLogado[], int disp[QTD_ESPECIALIDADES][QTD_DIAS]) {
    if (*totalConsultas >= MAX_CONSULTAS) {
        printf("\nLimite maximo de consultas atingido!\n");
        return;
    }

    int esp, dia;

    printf("\n=== ESCOLHA A ESPECIALIDADE ===\n");
    for (int i = 0; i < QTD_ESPECIALIDADES; i++) {
        printf("%d - %s (%s)\n", i + 1, ESPECIALIDADES[i], HOSPITAIS[i]);
    }
    printf("Opcao: ");
    scanf("%d", &esp);
    getchar();
    esp--; // Ajusta para o indice do vetor (0 a 2)

    if (esp < 0 || esp >= QTD_ESPECIALIDADES) {
        printf("Especialidade invalida!\n");
        return;
    }

    printf("\n=== DIAS DISPONIVEIS PARA %s ===\n", ESPECIALIDADES[esp]);
    int temVaga = 0;
    for (int j = 0; j < QTD_DIAS; j++) {
        if (disp[esp][j] == 1) {
            printf("%d - %s [DISPONIVEL]\n", j + 1, DIAS[j]);
            temVaga = 1;
        } else {
            printf("%d - %s [INDISPONIVEL]\n", j + 1, DIAS[j]);
        }
    }

    if (!temVaga) {
        printf("\nNao ha vagas disponiveis para esta especialidade neste acesso.\n");
        return;
    }

    printf("Escolha o numero do dia: ");
    scanf("%d", &dia);
    getchar();
    dia--;

    if (dia < 0 || dia >= QTD_DIAS || disp[esp][dia] == 0) {
        printf("Dia invalido ou indisponivel!\n");
        return;
    }

    // Salva a consulta no vetor e atualiza o contador via ponteiro
    strcpy(lista[*totalConsultas].usuarioDono, usuarioLogado);
    strcpy(lista[*totalConsultas].especialidade, ESPECIALIDADES[esp]);
    strcpy(lista[*totalConsultas].hospital, HOSPITAIS[esp]);
    strcpy(lista[*totalConsultas].dia, DIAS[dia]);
    (*totalConsultas)++;

    // salva as consultas
    salvarConsultas(lista, *totalConsultas);

    // Marca o dia como ocupado neste login
    disp[esp][dia] = 0;

    printf("\nConsulta marcada com sucesso!\n");
}

void listarConsultas(Consulta lista[], int totalConsultas, char usuarioLogado[]) {
    int encontrou = 0;

    printf("\n=== SUAS CONSULTAS MARCADAS ===\n");
    for (int i = 0; i < totalConsultas; i++) {
        if (strcmp(lista[i].usuarioDono, usuarioLogado) == 0) {
            printf("- %s | %s | %s\n",
                   lista[i].especialidade,
                   lista[i].hospital,
                   lista[i].dia);
            encontrou = 1;
        }
    }

    if (!encontrou) {
        printf("Voce ainda nao possui consultas marcadas.\n");
    }
}

void menuUsuario(Consulta lista[], int *totalConsultas, char usuarioLogado[]) {
    int disp[QTD_ESPECIALIDADES][QTD_DIAS];
    int opcao;

    // Gera nova disponibilidade aleatoria a cada login
    gerarDisponibilidade(disp);

    do {
        printf("\n==== MENU DO USUARIO (%s) ====\n", usuarioLogado);
        printf("0 - Voltar (Logout)\n");
        printf("1 - Marcar consulta\n");
        printf("2 - Verificar consultas marcadas\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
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
        fprintf(arquivo, "%s;%s;%s;%s\n",
                lista[i].usuarioDono,
                lista[i].especialidade,
                lista[i].hospital,
                lista[i].dia);
    }

    fclose(arquivo);
}

void carregarConsultas(Consulta lista[], int *totalConsultas) {
    FILE *arquivo = fopen("consultas.txt", "r");
    if (arquivo == NULL) {
        return;
    }

    while (*totalConsultas < MAX_CONSULTAS &&
           fscanf(arquivo, " %49[^;];%29[^;];%29[^;];%19[^\n]",
                  lista[*totalConsultas].usuarioDono,
                  lista[*totalConsultas].especialidade,
                  lista[*totalConsultas].hospital,
                  lista[*totalConsultas].dia) == 4) {
        (*totalConsultas)++;
    }

    fclose(arquivo);
}