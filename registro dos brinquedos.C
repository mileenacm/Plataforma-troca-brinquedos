/* brinquedos.c - cadastro, listagem e consulta de brinquedos */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "brinquedos.h"
#include "sistema.h"
#include "registro.h"

const char *nomesSituacao[] = {"Disponivel", "Em negociacao", "Emprestado"};

void cadastrarBrinquedo(void) {
    if (!qtdPais) { printf("Cadastre um responsavel primeiro.\n"); return; }
    listarPais();
    int idPai = lerInteiro("ID do responsavel: ");
    Pai *pai = buscarPai(idPai);
    if (!pai) { printf("Responsavel nao encontrado.\n"); return; }

    Brinquedo b = {0};
    b.idPai = idPai;
    b.situacao = DISPONIVEL;
    if (!lerTextoObrigatorio("Nome do brinquedo: ", b.nome, TAM)) return;
    lerTexto("Descricao: ", b.descricao, TAM);
    lerTexto("Link da foto (opcional): ", b.linkFoto, TAM);
    lerTexto("Condicao do brinquedo: ", b.condicao, TAM);

    /* campo vazio quebraria a leitura do arquivo, entao coloca um texto padrao */
    if (strlen(b.descricao) == 0) strcpy(b.descricao, "sem descricao");
    if (strlen(b.linkFoto) == 0) strcpy(b.linkFoto, "sem foto");
    if (strlen(b.condicao) == 0) strcpy(b.condicao, "nao informada");

    Brinquedo *novo = realloc(brinquedos, (qtdBrinquedos + 1) * sizeof(Brinquedo));
    if (!novo) { printf("Falha de memoria.\n"); return; }

    b.id = proxBrinquedo++;
    brinquedos = novo;
    brinquedos[qtdBrinquedos++] = b;

    char log[400];
    snprintf(log, sizeof(log), "%s cadastrou o brinquedo '%s' (ID %d).",
             pai->nome, b.nome, b.id);
    registrarHistorico(log);
    salvarDados();
    printf("Brinquedo cadastrado com ID %d.\n", b.id);
}

void listarBrinquedos(void) {
    if (!qtdBrinquedos) { printf("Nenhum brinquedo cadastrado.\n"); return; }
    for (int i = 0; i < qtdBrinquedos; i++) {
        Pai *p = buscarPai(brinquedos[i].idPai);
        printf("\nID: %d | %s | Responsavel: %s | Situacao: %s\n",
               brinquedos[i].id, brinquedos[i].nome, p ? p->nome : "desconhecido",
               nomesSituacao[brinquedos[i].situacao]);
        printf("Descricao: %s | Condicao: %s\nFoto: %s\n",
               brinquedos[i].descricao, brinquedos[i].condicao, brinquedos[i].linkFoto);
    }
}

void consultarBrinquedos(void) {
    printf("1 - Buscar por nome\n2 - Buscar por situacao\n");
    int op = lerInteiro("Opcao: ");
    int achou = 0;

    if (op == 1) {
        char termo[TAM];
        lerTexto("Digite parte do nome: ", termo, TAM);
        for (int i = 0; i < qtdBrinquedos; i++) {
            if (strstr(brinquedos[i].nome, termo)) {
                printf("ID %d | %s | Situacao: %s\n", brinquedos[i].id,
                       brinquedos[i].nome, nomesSituacao[brinquedos[i].situacao]);
                achou = 1;
            }
        }
        if (!achou) printf("Nenhum resultado.\n");
    } else if (op == 2) {
        printf("0-Disponivel 1-Em negociacao 2-Emprestado\n");
        int s = lerInteiro("Situacao: ");
        if (s < DISPONIVEL || s > EMPRESTADO) { printf("Situacao invalida.\n"); return; }
        for (int i = 0; i < qtdBrinquedos; i++) {
            if (brinquedos[i].situacao == s) {
                printf("ID %d | %s\n", brinquedos[i].id, brinquedos[i].nome);
                achou = 1;
            }
        }
        if (!achou) printf("Nenhum resultado.\n");
    } else {
        printf("Opcao invalida.\n");
    }
}
