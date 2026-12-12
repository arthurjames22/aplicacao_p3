#ifndef CONSULTAS_H
#define CONSULTAS_H

#define MAX_CONSULTAS 100
#define QTD_ESPECIALIDADES 3
#define QTD_DIAS 4
#define QTD_PERIODOS 2

typedef struct {
    char usuarioDono[50];
    char especialidade[30];
    char hospital[30];
    char dia[20];
    char periodo[10];
    char status[15];
} Consulta;


void gerarDisponibilidade(int disp[QTD_ESPECIALIDADES][QTD_DIAS][QTD_PERIODOS]);
void atualizarDisponibilidade(
    Consulta lista[], 
    int totalConsultas,
    int disp[QTD_ESPECIALIDADES][QTD_DIAS][QTD_PERIODOS]
);
void marcarConsulta(
    Consulta lista[], 
    int *totalConsultas, 
    char usuarioLogado[], 
    int disp[QTD_ESPECIALIDADES][QTD_DIAS][QTD_PERIODOS]
);
void cancelarConsulta(
    Consulta lista[],
    int *totalConsultas,
    char usuarioLogado[],
    int disp[QTD_ESPECIALIDADES][QTD_DIAS][QTD_PERIODOS]
);
void listarConsultas(
    Consulta lista[], 
    int totalConsultas, 
    char usuarioLogado[]
);
void menuUsuario(
    Consulta lista[], 
    int *totalConsultas, 
    char usuarioLogado[]
);

//salvamento e carregamneto das consultas linkadas aos usuarios 
void salvarConsultas(Consulta lista[], int totalConsultas);
void carregarConsultas(Consulta lista[], int *totalConsultas);

#endif