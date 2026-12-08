#ifndef SISTEMA_H
#define SISTEMA_H

#include <stddef.h>   // size_t

#define TAM 100
#define DIAS 7
#define TURNOS 3 // 0: Manha, 1: Tarde, 2: Noite

// Situacoes do brinquedo (0 = Disponivel, 1 = Em negociacao, 2 = Emprestado)
// Status da proposta (0 = Pendente, 1 = Aceita, 2 = Recusada)

typedef struct {
    int id;
    char nome[TAM];
    int disp[DIAS][TURNOS]; // Matriz de disponibilidade (1 = livre, 0 = ocupado)
} Pai;

typedef struct {
    int id, idPai, situacao;
    char nome[TAM], descricao[TAM], linkFoto[TAM], condicao[TAM];
} Brinquedo;

typedef struct {
    int id, idBrinquedo, idInteressado, status;
    char dataRetirada[15], dataDevolucao[15], local[TAM];
} Proposta;

typedef struct {
    int id, idBrinquedo, idDono, idInteressado, finalizado;
    char inicio[15], prevista[15], real[15];
    float multa;
} Emprestimo;

typedef struct {
    int id;
    char texto[250];
} Historico;

// Ponteiros globais (vetores dinamicos)
extern Pai *pais;               extern int qtdPais;
extern Brinquedo *brinquedos;   extern int qtdBrinq;
extern Proposta *propostas;     extern int qtdProp;
extern Emprestimo *emprestimos; extern int qtdEmp;
extern Historico *historico;    extern int qtdHist;

// Textos usados nas telas
extern const char *SITUACOES[];
extern const char *NOMES_DIAS[];
extern const char *NOMES_TURNOS[];

// Funcoes auxiliares
void limparBuffer(void);
void lerTexto(const char *msg, char *dest, int tam);
int dataParaDias(const char *data);
void* expandirVetor(void *vetor, int novaQtd, size_t tamElemento);
Pai* buscarPai(int id);
Brinquedo* buscarBrinquedo(int id);

// Responsaveis e matriz de disponibilidade (F9)
void cadastrarPai(void);
void listarPais(void);
void matrizDisponibilidade(void);

// Memoria
void liberarMemoria(void);

#endif