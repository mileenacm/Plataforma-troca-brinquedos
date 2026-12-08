// sistema.c - dados globais, funcoes auxiliares, responsaveis e matriz de disponibilidade (F9)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sistema.h"
#include "registro.h"

Pai *pais = NULL;               int qtdPais = 0;
Brinquedo *brinquedos = NULL;   int qtdBrinq = 0;
Proposta *propostas = NULL;     int qtdProp = 0;
Emprestimo *emprestimos = NULL; int qtdEmp = 0;
Historico *historico = NULL;    int qtdHist = 0;

const char *SITUACOES[] = {"Disponivel", "Em negociacao", "Emprestado"};
const char *NOMES_DIAS[] = {"Dom", "Seg", "Ter", "Qua", "Qui", "Sex", "Sab"};
const char *NOMES_TURNOS[] = {"Manha", "Tarde", "Noite"};

// --- FUNCOES AUXILIARES E PONTEIROS ---

void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void lerTexto(const char *msg, char *dest, int tam) {
    printf("%s", msg);
    fgets(dest, tam, stdin);
    dest[strcspn(dest, "\n")] = '\0'; // Remove o ENTER do final
    if (strlen(dest) == 0) strcpy(dest, "Nao informado");
}

int dataParaDias(const char *data) {
    int d, m, a;
    if (sscanf(data, "%d/%d/%d", &d, &m, &a) != 3) return 0;
    return a * 365 + m * 30 + d;
}

// Funcao generica com ponteiro void* para expandir qualquer vetor dinamico
void* expandirVetor(void *vetor, int novaQtd, size_t tamElemento) {
    void *temp = realloc(vetor, novaQtd * tamElemento);
    if (!temp) {
        printf("Erro de memoria!\n");
        exit(1);
    }
    return temp;
}

Pai* buscarPai(int id) {
    for (int i = 0; i < qtdPais; i++)
        if (pais[i].id == id) return &pais[i];
    return NULL;
}

Brinquedo* buscarBrinquedo(int id) {
    for (int i = 0; i < qtdBrinq; i++)
        if (brinquedos[i].id == id) return &brinquedos[i];
    return NULL;
}

// --- RESPONSAVEIS ---

void cadastrarPai(void) {
    Pai p = {0};
    p.id = qtdPais + 1;
    lerTexto("Nome do responsavel: ", p.nome, TAM);

    printf("Informe disponibilidade (1 = Livre, 0 = Ocupado):\n");
    for (int d = 0; d < DIAS; d++) {
        for (int t = 0; t < TURNOS; t++) {
            printf("  %s - %s: ", NOMES_DIAS[d], NOMES_TURNOS[t]);
            scanf("%d", &p.disp[d][t]);
        }
    }
    limparBuffer();

    pais = expandirVetor(pais, qtdPais + 1, sizeof(Pai));
    pais[qtdPais++] = p;

    char log[250];
    sprintf(log, "Responsavel %s (ID %d) cadastrado.", p.nome, p.id);
    registrarLog(log);
    printf("Cadastrado com sucesso! ID: %d\n", p.id);
}

void listarPais(void) {
    for (int i = 0; i < qtdPais; i++)
        printf("ID %d - %s\n", pais[i].id, pais[i].nome);
}

// --- MATRIZ DE DISPONIBILIDADE (F9) ---

void matrizDisponibilidade(void) {
    int id1, id2;
    listarPais();
    printf("ID do primeiro responsavel: "); scanf("%d", &id1);
    printf("ID do segundo responsavel: ");  scanf("%d", &id2);
    limparBuffer();

    Pai *p1 = buscarPai(id1), *p2 = buscarPai(id2);
    if (!p1 || !p2) { printf("Responsaveis invalidos.\n"); return; }

    printf("\nHorarios em comum (%s e %s):\n", p1->nome, p2->nome);
    for (int d = 0; d < DIAS; d++) {
        printf("%s: ", NOMES_DIAS[d]);
        for (int t = 0; t < TURNOS; t++) {
            if (p1->disp[d][t] == 1 && p2->disp[d][t] == 1)
                printf("[%s] ", NOMES_TURNOS[t]);
        }
        printf("\n");
    }
}

// --- MEMORIA ---

void liberarMemoria(void) {
    free(pais);
    free(brinquedos);
    free(propostas);
    free(emprestimos);
    free(historico);
}
    free(pais);        pais = NULL;        qtdPais = 0;
    free(brinquedos);  brinquedos = NULL;  qtdBrinquedos = 0;
    free(propostas);   propostas = NULL;   qtdPropostas = 0;
    free(emprestimos); emprestimos = NULL; qtdEmprestimos = 0;
    free(historico);   historico = NULL;   qtdHistorico = 0;
}