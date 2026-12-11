#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "usuarios.h"
#include "consultas.h"


int main (){
    //Responsavel por gerar a demanda artificial de disponibilidade de dias

    srand(time(NULL));
    Usuario usuarios[MAX_USUARIOS];
    int totalUsuarios = 0;
    Consulta consultas[MAX_CONSULTAS];
    int totalConsultas = 0;
    //Carregam a lista de usuaris salvos no arquivo txt criado.
    carregarUsuarios(usuarios, &totalUsuarios);
    carregarConsultas(consultas, &totalConsultas);
    int opcao;
    do {
    printf("====MENU====\n");
    printf("0 - Sair\n"); 
    printf("1 - Cadastrar\n");
    printf("2 - Login\n");
    
    scanf("%d", &opcao);
    getchar();
    switch (opcao)
    {
    case 0:
        printf("===Progama Encerrado===");
        break;
    case 1:
        cadastrarUsuario(usuarios, &totalUsuarios);
        break;
    case 2:{
    int indiceLogado = fazerLogin(usuarios, totalUsuarios);
    if (indiceLogado != -1) {
    menuUsuario(consultas, &totalConsultas, usuarios[indiceLogado].nome);
        }
        break;
        }
    default:
        printf("Opção inválida!\n");
        break;
    }
 }while(opcao != 0);
    
    return 0;
}

