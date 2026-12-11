#include <stdio.h>
#include <string.h>
#include "usuarios.h"

// Essa função retorna 1 se o nome ja existir no vetor que guarda os usuarios, e 0 caso não encontre o mesmo nome
// ---Validação----
int usuarioJaExiste(Usuario cadastrados[], int totalUsuarios, char nomeParaComparar[]){
for(int i = 0; i < totalUsuarios; i++){
    if(strcmp(cadastrados[i].nome, nomeParaComparar) == 0){
        return 1;
    }
}
return 0;
}

// Função responsavel por receber e salvar os usuarios (nome e senha) 
//--- Cadastro---
void cadastrarUsuario(Usuario cadastrados[], int *totalUsuarios){
    // validação inicial se há espaços para mais usuarios
    if(*totalUsuarios >= MAX_USUARIOS){
        printf("\nErro: Limite maximo de usuarios atingido!\n");
        return;
    }
    // variaveis temporarias para guardar os dados
    char nomeTemp[50];
    char senhaTemp[20];
    int duplicado; // vai receber o valor da função de validação e indicar se se o nome já foi cadastrado ou não

    printf("\n=== CADASTRO DE USUARIO ===\n");
    // pede o nome e repete enquanto houver duplicidade
    do{
        printf("Digite o nome de usuario: ");
        fgets(nomeTemp, sizeof(nomeTemp), stdin);// função da biblioteca string.h, recebe no terminal dados do tipo char 
        nomeTemp[strcspn(nomeTemp, "\n")] = '\0'; // gambiarra pra limpar o buffer porque o fgets tambem lê o \n "invisivel" que existe quando aperta enter no terminal 

        duplicado = usuarioJaExiste(cadastrados, *totalUsuarios, nomeTemp);

        if(duplicado) {
            printf("Erro: Este Usuario ja existe! Tente outro nome");
        }
    }while(duplicado);

    // pede a senha 
    printf("digite a senha: ");
    fgets(senhaTemp, sizeof(senhaTemp), stdin);
    senhaTemp[strcspn(senhaTemp, "\n")] = '\0';

    // trecho responsavél por salvar o usuario e incrementar o ponteir (totalUsuarios), selecionando a proxima posição
    strcpy(cadastrados[*totalUsuarios].nome, nomeTemp);
    strcpy(cadastrados[*totalUsuarios].senha, senhaTemp);
    (*totalUsuarios)++;

    //chamada da função de salvamento -- ln 92:122
    salvarUsuarios(cadastrados, *totalUsuarios);

    printf("Cadastro realizado com sucesso!\n");
}

//Função responsavel pelo login, já com validação integrada
//---Login---
int fazerLogin(Usuario cadastrados[], int totalUsuarios){
    if (totalUsuarios == 0){
        printf("\nNenhum usuario cadastrado ainda.\n");
        return -1;
    }
    char nomeTemp[50];
    char senhaTemp[20];

    printf("\n=== LOGIN ===\n");
    printf("Usuario: ");

    fgets(nomeTemp, sizeof(nomeTemp), stdin);
    nomeTemp[strcspn(nomeTemp, "\n")] = '\0';

    printf("Senha: ");
    fgets(senhaTemp, sizeof(senhaTemp), stdin);
    senhaTemp[strcspn(senhaTemp, "\n")] = '\0';

    for (int i = 0; i < totalUsuarios; i++) {
        if (strcmp(cadastrados[i].nome, nomeTemp) == 0 && strcmp(cadastrados[i].senha, senhaTemp) == 0) {
            printf("\nLogin realizado com sucesso! Bem-vindo(a), %s.\n", cadastrados[i].nome);
            return i; // Retorna a posicao do usuario logado
        }
    }

    printf("\nErro: Usuario ou senha incorretos.\n");
    return -1; // Login falhou
}

// Função que salva e carrega os usuarios salvos no arquivo txt
//---Pseudo DB---
void salvarUsuarios(Usuario cadastrados[], int totalUsuarios) {
    FILE *arquivo = fopen("usuarios.txt", "w"); // "w" vai criar ou sobrescreve o arquivo
    //validação
    if (arquivo == NULL) {
        printf("Erro ao abrir arquivo de usuarios para salvar.\n");
        return;
    }

    for (int i = 0; i < totalUsuarios; i++) {
        fprintf(arquivo, "%s;%s\n", cadastrados[i].nome, cadastrados[i].senha);
    }

    fclose(arquivo);
}

void carregarUsuarios(Usuario cadastrados[], int *totalUsuarios) {
    FILE *arquivo = fopen("usuarios.txt", "r"); // "r" abre apenas para leitura
    if (arquivo == NULL) {
        return; 
    }

    // %49[^;] le ate encontrar o ';', e %19[^\n] le ate a quebra de linha
    while (*totalUsuarios < MAX_USUARIOS &&
           fscanf(arquivo, " %49[^;];%19[^\n]",
                  cadastrados[*totalUsuarios].nome,
                  cadastrados[*totalUsuarios].senha) == 2) {
        (*totalUsuarios)++;
    }

    fclose(arquivo);
}