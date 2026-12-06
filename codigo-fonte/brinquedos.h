/* brinquedos.h - MÓDULO 2 (Incrementos 1 e 2): pais, brinquedos, CRUD (F1, F7) e matriz de disponibilidade (F8).
 * Só lógica: nada de printf/scanf aqui. 
#ifndef BRINQUEDOS_H
#define BRINQUEDOS_H

#include "sistema.h"

#define DIAS_SEMANA 7                 /* linhas da matriz de disponibilidade 
#define TURNOS      3                 /* colunas: manhã, tarde, noite 
#define FILTRO_QUALQUER (-1)

typedef enum { DISPONIVEL = 0, EM_NEGOCIACAO = 1, EMPRESTADO = 2 } Situacao;

/* IMPORTANTE: em todas as structs o primeiro campo é um int (id). 
typedef struct { int id; char nome[TAM_NOME]; } Pai;

typedef struct {
    int id;
    int idDono;
    Situacao situacao;
    char nome[TAM_NOME];
    char descricao[TAM_TEXTO];
    char linkFotos[TAM_TEXTO];
    char condicoes[TAM_TEXTO];
} Brinquedo;

/* Matriz dinâmica DIAS_SEMANA x TURNOS: 1 = pode retirar/devolver naquele horário. 
typedef struct {
    int idPai;
    int **matriz;
} Disponibilidade;

/* ---------- pais ---------- 
Resultado   pai_cadastrar(Sistema *s, const char *nome, int *idNovo);
const char *nome_do_pai(const Sistema *s, int idPai);

/* ---------- F1 e F7: brinquedos ---------- 
Resultado brinquedo_cadastrar(Sistema *s, int idDono, const char *nome, const char *descricao,
                              const char *linkFotos, const char *condicoes, int *idNovo);
Resultado brinquedo_remover(Sistema *s, int idDono, int idBrinquedo);
int  brinquedo_combina(const Brinquedo *b, const char *busca, int situacao);   /* filtro da consulta 
const char *texto_situacao(Situacao s);

/* ---------- F8: matriz de disponibilidade ---------- 
extern const char *NOMES_DIAS[DIAS_SEMANA];
extern const char *NOMES_TURNOS[TURNOS];

int  **matriz_criar(int linhas, int colunas);     /* calloc; NULL se faltar memória 
void   matriz_liberar(int **m, int linhas);       /* free de cada linha e do vetor de linhas 
Disponibilidade *disp_obter_ou_criar(Sistema *s, int idPai);
Resultado disp_atualizar(Sistema *s, int idPai, int valores[DIAS_SEMANA][TURNOS]);

/* PROCESSAMENTO: preenche 'comum' (já alocada) com 1 onde AMBOS podem.
 * Retorna quantos horários em comum existem, ou -1 se algum dos dois não informou nada. 
int disp_calcular_comuns(const Sistema *s, int idA, int idB, int **comum);

#endif 
*/

/* brinquedos.h - cadastro, listagem e consulta de brinquedos */
#ifndef BRINQUEDOS_H
#define BRINQUEDOS_H

extern const char *nomesSituacao[];   /* "Disponivel", "Em negociacao", "Emprestado" */

void cadastrarBrinquedo(void);
void listarBrinquedos(void);
void consultarBrinquedos(void);       /* busca por nome ou situacao */

#endif
