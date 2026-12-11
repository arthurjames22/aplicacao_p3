#ifndef CONSULTAS_H
#define CONSULTAS_H

#define MAX_CONSULTAS 100
#define QTD_ESPECIALIDADES 3
#define QTD_DIAS 4

typedef struct {
    char usuarioDono[50];
    char especialidade[30];
    char hospital[30];
    char dia[20];
} Consulta;


void gerarDisponibilidade(int disp[QTD_ESPECIALIDADES][QTD_DIAS]);
void marcarConsulta(Consulta lista[], int *totalConsultas, char usuarioLogado[], int disp[QTD_ESPECIALIDADES][QTD_DIAS]);
void listarConsultas(Consulta lista[], int totalConsultas, char usuarioLogado[]);
void menuUsuario(Consulta lista[], int *totalConsultas, char usuarioLogado[]);

//salvamento e carregamneto das consultas linkadas aos usuarios 
void salvarConsultas(Consulta lista[], int totalConsultas);
void carregarConsultas(Consulta lista[], int *totalConsultas);

#endif