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
   