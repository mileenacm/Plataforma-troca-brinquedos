/* registro.c - historico publico e arquivos (pasta dados/) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "registrar_historico.h"
#include "sistema.h"

/* a pasta "dados" precisa existir ao lado do programa */
#define ARQ_PAIS "dados/pais.txt"
#define ARQ_BRINQUEDOS "dados/brinquedos.txt"
#define ARQ_PROPOSTAS "dados/propostas.txt"
#define ARQ_EMPRESTIMOS "dados/emprestimos.txt"
#define ARQ_HISTORICO "dados/historico.txt"

void registrarHistorico(const char *mensagem) {
    Registro *novo = realloc(historico, (qtdHistorico + 1) * sizeof(Registro));
    if (!novo) {
        printf("Erro: memoria insuficiente para registrar historico.\n");
        return;
    }
    historico = novo;
    historico[qtdHistorico].id = proxRegistro++;
    snprintf(historico[qtdHistorico].mensagem, sizeof(historico[qtdHistorico].mensagem),
             "%s", mensagem);
    qtdHistorico++;
}

void exibirHistorico(void) {
    if (!qtdHistorico) { printf("Historico vazio.\n"); return; }
    printf("\n===== HISTORICO PUBLICO =====\n");
    Registro *r = historico; /* percorre com ponteiro */
    for (int i = 0; i < qtdHistorico; i++, r++)
        printf("%d - %s\n", r->id, r->mensagem);
}

int salvarDados(void) {
    FILE *f;
    int ok = 1;

    f = fopen(ARQ_PAIS, "w");
    if (f) {
        for (int i = 0; i < qtdPais; i++) {
            fprintf(f, "%d|%s", pais[i].id, pais[i].nome);
            for (int d = 0; d < 7; d++)
                for (int t = 0; t < TURNOS; t++)
                    fprintf(f, "|%d", pais[i].disponibilidade[d][t]);
            fprintf(f, "\n");
        }
        fclose(f);
    } else { printf("Aviso: nao foi possivel salvar pais (a pasta dados existe?).\n"); ok = 0; }

    f = fopen(ARQ_BRINQUEDOS, "w");
    if (f) {
        for (int i = 0; i < qtdBrinquedos; i++)
            fprintf(f, "%d|%d|%s|%s|%s|%s|%d\n", brinquedos[i].id,
                    brinquedos[i].idPai, brinquedos[i].nome, brinquedos[i].descricao,
                    brinquedos[i].linkFoto, brinquedos[i].condicao, brinquedos[i].situacao);
        fclose(f);
    } else { printf("Aviso: nao foi possivel salvar brinquedos.\n"); ok = 0; }

    f = fopen(ARQ_PROPOSTAS, "w");
    if (f) {
        for (int i = 0; i < qtdPropostas; i++)
            fprintf(f, "%d|%d|%d|%d|%d|%s|%d\n", propostas[i].id,
                    propostas[i].idBrinquedo, propostas[i].idInteressado,
                    propostas[i].dataRetirada, propostas[i].dataDevolucao,
                    propostas[i].local, propostas[i].status);
        fclose(f);
    } else { printf("Aviso: nao foi possivel salvar propostas.\n"); ok = 0; }

    f = fopen(ARQ_EMPRESTIMOS, "w");
    if (f) {
        for (int i = 0; i < qtdEmprestimos; i++)
            fprintf(f, "%d|%d|%d|%d|%d|%d|%d|%.2f\n", emprestimos[i].id,
                    emprestimos[i].idBrinquedo, emprestimos[i].idDono,
                    emprestimos[i].idInteressado, emprestimos[i].inicio,
                    emprestimos[i].devolucaoPrevista, emprestimos[i].devolucaoReal,
                    emprestimos[i].cobranca);
        fclose(f);
    } else { printf("Aviso: nao foi possivel salvar emprestimos.\n"); ok = 0; }

    f = fopen(ARQ_HISTORICO, "w");
    if (f) {
        for (int i = 0; i < qtdHistorico; i++)
            fprintf(f, "%d|%s\n", historico[i].id, historico[i].mensagem);
        fclose(f);
    } else { printf("Aviso: nao foi possivel salvar historico.\n"); ok = 0; }

    return ok;
}

int carregarDados(void) {
    FILE *f;
    char linha[1000];

    /* responsaveis */
    f = fopen(ARQ_PAIS, "r");
    if (f) {
        while (fgets(linha, sizeof(linha), f)) {
            Pai p = {0};
            char *tok = strtok(linha, "|\n");
            if (!tok) continue;
            p.id = atoi(tok);
            tok = strtok(NULL, "|\n");
            if (!tok) continue;
            snprintf(p.nome, sizeof(p.nome), "%s", tok);
            int ok = 1;
            for (int d = 0; d < 7; d++)
                for (int t = 0; t < TURNOS; t++) {
                    tok = strtok(NULL, "|\n");
                    if (!tok) { ok = 0; break; }
                    p.disponibilidade[d][t] = atoi(tok);
                }
            if (ok) {
                Pai *novo = realloc(pais, (qtdPais + 1) * sizeof(Pai));
                if (!novo) { printf("Erro de memoria.\n"); fclose(f); return 0; }
                pais = novo;
                pais[qtdPais++] = p;
                if (p.id >= proxPai) proxPai = p.id + 1;
            }
        }
        fclose(f);
    }

    /* brinquedos */
    f = fopen(ARQ_BRINQUEDOS, "r");
    if (f) {
        while (fgets(linha, sizeof(linha), f)) {
            Brinquedo b = {0};
            if (sscanf(linha, "%d|%d|%159[^|]|%159[^|]|%159[^|]|%159[^|]|%d",
                &b.id, &b.idPai, b.nome, b.descricao, b.linkFoto, b.condicao, &b.situacao) == 7
                && b.situacao >= DISPONIVEL && b.situacao <= EMPRESTADO) {
                Brinquedo *novo = realloc(brinquedos, (qtdBrinquedos + 1) * sizeof(Brinquedo));
                if (!novo) { printf("Erro de memoria.\n"); fclose(f); return 0; }
                brinquedos = novo;
                brinquedos[qtdBrinquedos++] = b;
                if (b.id >= proxBrinquedo) proxBrinquedo = b.id + 1;
            }
        }
        fclose(f);
    }

    /* propostas */
    f = fopen(ARQ_PROPOSTAS, "r");
    if (f) {
        while (fgets(linha, sizeof(linha), f)) {
            Proposta p = {0};
            if (sscanf(linha, "%d|%d|%d|%d|%d|%159[^|]|%d",
                &p.id, &p.idBrinquedo, &p.idInteressado, &p.dataRetirada,
                &p.dataDevolucao, p.local, &p.status) == 7
                && p.status >= PENDENTE && p.status <= RECUSADA) {
                Proposta *novo = realloc(propostas, (qtdPropostas + 1) * sizeof(Proposta));
                if (!novo) { printf("Erro de memoria.\n"); fclose(f); return 0; }
                propostas = novo;
                propostas[qtdPropostas++] = p;
                if (p.id >= proxProposta) proxProposta = p.id + 1;
            }
        }
        fclose(f);
    }

    /* emprestimos */
    f = fopen(ARQ_EMPRESTIMOS, "r");
    if (f) {
        while (fgets(linha, sizeof(linha), f)) {
            Emprestimo e = {0};
            if (sscanf(linha, "%d|%d|%d|%d|%d|%d|%d|%f",
                &e.id, &e.idBrinquedo, &e.idDono, &e.idInteressado,
                &e.inicio, &e.devolucaoPrevista, &e.devolucaoReal, &e.cobranca) == 8) {
                Emprestimo *novo = realloc(emprestimos, (qtdEmprestimos + 1) * sizeof(Emprestimo));
                if (!novo) { printf("Erro de memoria.\n"); fclose(f); return 0; }
                emprestimos = novo;
                emprestimos[qtdEmprestimos++] = e;
                if (e.id >= proxEmprestimo) proxEmprestimo = e.id + 1;
            }
        }
        fclose(f);
    }

    /* historico */
    f = fopen(ARQ_HISTORICO, "r");
    if (f) {
        while (fgets(linha, sizeof(linha), f)) {
            Registro r = {0};
            if (sscanf(linha, "%d|%399[^\n]", &r.id, r.mensagem) == 2) {
                Registro *novo = realloc(historico, (qtdHistorico + 1) * sizeof(Registro));
                if (!novo) { printf("Erro de memoria.\n"); fclose(f); return 0; }
                historico = novo;
                historico[qtdHistorico++] = r;
                if (r.id >= proxRegistro) proxRegistro = r.id + 1;
            }
        }
        fclose(f);
    }

    return 1;
}