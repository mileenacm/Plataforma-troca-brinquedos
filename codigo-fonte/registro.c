// registro.c - historico publico (F5) e gravacao/leitura dos arquivos
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "sistema.h"
#include "registro.h"

void registrarLog(const char *msg) {
    historico = expandirVetor(historico, qtdHist + 1, sizeof(Historico));
    historico[qtdHist].id = qtdHist + 1;
    strcpy(historico[qtdHist].texto, msg);
    qtdHist++;

    // Salva tambem em arquivo texto publico legivel (F5)
    FILE *f = fopen("historico.txt", "a");
    if (f) {
        fprintf(f, "%d - %s\n", qtdHist, msg);
        fclose(f);
    }
}

void exibirHistorico(void) {
    if (qtdHist == 0) { printf("Historico vazio.\n"); return; }
    Historico *ptr = historico; // Uso explicito de aritmetica de ponteiros
    for (int i = 0; i < qtdHist; i++, ptr++)
        printf("%d - %s\n", ptr->id, ptr->texto);
}

void salvarDados(void) {
    FILE *f = fopen("banco_dados.bin", "wb");
    if (!f) { printf("Erro ao salvar arquivo.\n"); return; }

    fwrite(&qtdPais, sizeof(int), 1, f);
    fwrite(pais, sizeof(Pai), qtdPais, f);

    fwrite(&qtdBrinq, sizeof(int), 1, f);
    fwrite(brinquedos, sizeof(Brinquedo), qtdBrinq, f);

    fwrite(&qtdProp, sizeof(int), 1, f);
    fwrite(propostas, sizeof(Proposta), qtdProp, f);

    fwrite(&qtdEmp, sizeof(int), 1, f);
    fwrite(emprestimos, sizeof(Emprestimo), qtdEmp, f);

    fwrite(&qtdHist, sizeof(int), 1, f);
    fwrite(historico, sizeof(Historico), qtdHist, f);

    fclose(f);
}

void carregarDados(void) {
    FILE *f = fopen("banco_dados.bin", "rb");
    if (!f) return; // Primeira execucao: arquivo ainda nao existe

    fread(&qtdPais, sizeof(int), 1, f);
    if (qtdPais > 0) {
        pais = expandirVetor(NULL, qtdPais, sizeof(Pai));
        fread(pais, sizeof(Pai), qtdPais, f);
    }

    fread(&qtdBrinq, sizeof(int), 1, f);
    if (qtdBrinq > 0) {
        brinquedos = expandirVetor(NULL, qtdBrinq, sizeof(Brinquedo));
        fread(brinquedos, sizeof(Brinquedo), qtdBrinq, f);
    }

    fread(&qtdProp, sizeof(int), 1, f);
    if (qtdProp > 0) {
        propostas = expandirVetor(NULL, qtdProp, sizeof(Proposta));
        fread(propostas, sizeof(Proposta), qtdProp, f);
    }

    fread(&qtdEmp, sizeof(int), 1, f);
    if (qtdEmp > 0) {
        emprestimos = expandirVetor(NULL, qtdEmp, sizeof(Emprestimo));
        fread(emprestimos, sizeof(Emprestimo), qtdEmp, f);
    }

    fread(&qtdHist, sizeof(int), 1, f);
    if (qtdHist > 0) {
        historico = expandirVetor(NULL, qtdHist, sizeof(Historico));
        fread(historico, sizeof(Historico), qtdHist, f);
    }

    fclose(f);
}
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
    if(f){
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