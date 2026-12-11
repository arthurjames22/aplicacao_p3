#ifndef USUARIOS_H
#define USUARIOS_H

#define MAX_USUARIOS 50
typedef struct {
    char nome[50];
    char senha[50];
} Usuario;
// prototipos referentes ao processo de cadastro.
int usuarioJaExiste(Usuario cadastrados[], int totalUsuarios, char nomeParaComparar[]);
void cadastrarUsuario(Usuario cadastrados[], int *totalUsuarios);

//prototipo referente ao processo de login.
int fazerLogin(Usuario cadastrados[], int totalUsuarios);

//Mecanismo de salvamento via arquivo txt. (pseudo BD)
void salvarUsuarios(Usuario lista[], int totalUsuarios);
void carregarUsuarios(Usuario lista[], int *totalUsuarios);

#endif 