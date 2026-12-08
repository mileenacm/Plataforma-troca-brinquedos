// brinquedos.c - cadastro, listagem e consulta de brinquedos (F1 e F8)
#include <stdio.h>
#include <string.h>
#include "sistema.h"
#include "registro.h"
#include "brinquedos.h"

void cadastrarBrinquedo(void) {
    if (qtdPais == 0) { printf("Cadastre um responsavel primeiro.\n"); return; }
    listarPais();
    int idPai;
    printf("ID do dono: ");
    scanf("%d", &idPai);
    limparBuffer();

    Pai *dono = buscarPai(idPai);
    if (!dono) { printf("Responsavel nao encontrado.\n"); return; }

    Brinquedo b = {0};
    b.id = qtdBrinq + 1;
    b.idPai = idPai;
    b.situacao = 0; // Disponivel
    lerTexto("Nome do brinquedo: ", b.nome, TAM);
    lerTexto("Descricao: ", b.descricao, TAM);
    lerTexto("Link da foto: ", b.linkFoto, TAM);
    lerTexto("Condicao (Novo/Usado): ", b.condicao, TAM);

    brinquedos = expandirVetor(brinquedos, qtdBrinq + 1, sizeof(Brinquedo));
    brinquedos[qtdBrinq++] = b;

    char log[250];
    sprintf(log, "%s cadastrou '%s' (ID %d).", dono->nome, b.nome, b.id);
    registrarLog(log);
    printf("Brinquedo cadastrado! ID: %d\n", b.id);
}

void listarBrinquedos(void) {
    if (qtdBrinq == 0) { printf("Nenhum brinquedo cadastrado.\n"); return; }
    for (int i = 0; i < qtdBrinq; i++) {
        Pai *p = buscarPai(brinquedos[i].idPai);
        printf("ID %d | %s | Dono: %s | Status: %s | Condicao: %s | Foto: %s\n",
               brinquedos[i].id, brinquedos[i].nome, p ? p->nome : "?",
               SITUACOES[brinquedos[i].situacao], brinquedos[i].condicao,
               brinquedos[i].linkFoto);
    }
}

void consultarBrinquedos(void) {
    int op;
    printf("1 - Por nome | 2 - Por situacao: ");
    scanf("%d", &op);
    limparBuffer();

    if (op == 1) {
        char busca[TAM];
        lerTexto("Digite o nome: ", busca, TAM);
        for (int i = 0; i < qtdBrinq; i++)
            if (strstr(brinquedos[i].nome, busca))
                printf("ID %d | %s (%s)\n", brinquedos[i].id, brinquedos[i].nome, SITUACOES[brinquedos[i].situacao]);
    } else if (op == 2) {
        int sit;
        printf("0-Disponivel, 1-Em negociacao, 2-Emprestado: ");
        scanf("%d", &sit);
        limparBuffer();
        for (int i = 0; i < qtdBrinq; i++)
            if (brinquedos[i].situacao == sit)
                printf("ID %d | %s\n", brinquedos[i].id, brinquedos[i].nome);
    }
}