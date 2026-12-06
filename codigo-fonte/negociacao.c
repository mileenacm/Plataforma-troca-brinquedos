/* negociacao.c - propostas, emprestimos e devolucoes */
#include <stdio.h>
#include <stdlib.h>
#include "negociação.h"
#include "brinquedos.h"
#include "sistema.h"
#include "registro.h"

void demonstrarInteresse(void) {
    if (!qtdBrinquedos) { printf("Nenhum brinquedo cadastrado.\n"); return; }
    listarBrinquedos();
    int id = lerInteiro("\nID do brinquedo desejado: ");
    Brinquedo *b = buscarBrinquedo(id);
    if (!b || b->situacao != DISPONIVEL) {
        printf("Brinquedo inexistente ou indisponivel.\n");
        return;
    }

    listarPais();
    int interessado = lerInteiro("Seu ID de responsavel: ");
    if (!buscarPai(interessado)) {
        printf("Responsavel nao encontrado.\n");
        return;
    }
    if (interessado == b->idPai) {
        printf("Nao e permitido demonstrar interesse no proprio brinquedo.\n");
        return;
    }

    Proposta p = {0};
    p.idBrinquedo = id;
    p.idInteressado = interessado;
    p.status = PENDENTE;
    p.dataRetirada = lerData("Data proposta para retirada (AAAAMMDD): ");
    if (p.dataRetirada == 0) return;
    p.dataDevolucao = lerData("Data proposta para devolucao (AAAAMMDD): ");
    if (p.dataDevolucao == 0) return;
    if (diferencaDias(p.dataRetirada, p.dataDevolucao) < 1) {
        printf("A devolucao deve ser posterior a retirada.\n");
        return;
    }
    if (!lerTextoObrigatorio("Local proposto para retirada/devolucao: ", p.local, TAM)) return;

    Proposta *novo = realloc(propostas, (qtdPropostas + 1) * sizeof(Proposta));
    if (!novo) { printf("Falha de memoria.\n"); return; }

    p.id = proxProposta++;
    propostas = novo;
    propostas[qtdPropostas++] = p;
    b->situacao = EM_NEGOCIACAO;

    char log[400];
    snprintf(log, sizeof(log),
             "Responsavel ID %d demonstrou interesse no brinquedo '%s'. Proposta ID %d.",
             interessado, b->nome, p.id);
    registrarHistorico(log);
    salvarDados();
    printf("Interesse registrado. Numero da proposta: %d.\n", p.id);
}

void negociarPropostas(void) {
    int idDono = lerInteiro("ID do responsavel ofertante: ");
    if (!buscarPai(idDono)) { printf("Responsavel nao encontrado.\n"); return; }

    int encontrou = 0;
    for (int i = 0; i < qtdPropostas; i++) {
        Proposta *p = &propostas[i];
        Brinquedo *b = buscarBrinquedo(p->idBrinquedo);
        if (b && b->idPai == idDono && p->status == PENDENTE) {
            encontrou = 1;
            printf("\nProposta %d | Brinquedo: %s | Interessado ID: %d\n",
                   p->id, b->nome, p->idInteressado);
            printf("Retirada: %d | Devolucao: %d | Local: %s\n",
                   p->dataRetirada, p->dataDevolucao, p->local);
            int opcao = lerInteiro("1-Aceitar  2-Recusar  3-Manter pendente: ");

            if (opcao == 1) {
                Emprestimo e = {0};
                e.idBrinquedo = b->id;
                e.idDono = idDono;
                e.idInteressado = p->idInteressado;
                e.inicio = p->dataRetirada;
                e.devolucaoPrevista = p->dataDevolucao;

                Emprestimo *novo = realloc(emprestimos, (qtdEmprestimos + 1) * sizeof(Emprestimo));
                if (!novo) { printf("Falha de memoria; proposta nao concluida.\n"); return; }

                e.id = proxEmprestimo++;
                emprestimos = novo;
                emprestimos[qtdEmprestimos++] = e;
                p->status = ACEITA;
                b->situacao = EMPRESTADO;

                char log[400];
                snprintf(log, sizeof(log), "Proposta %d aceita. Emprestimo %d iniciado para o brinquedo '%s'.",
                         p->id, e.id, b->nome);
                registrarHistorico(log);
                printf("Proposta aceita e emprestimo registrado.\n");
                salvarDados();
            } else if (opcao == 2) {
                p->status = RECUSADA;
                b->situacao = DISPONIVEL;
                char log[400];
                snprintf(log, sizeof(log), "Proposta %d recusada pelo responsavel ID %d.", p->id, idDono);
                registrarHistorico(log);
                printf("Proposta recusada.\n");
                salvarDados();
            } else if (opcao == 3) {
                printf("Proposta mantida pendente.\n");
            } else {
                printf("Opcao invalida. Proposta mantida pendente.\n");
            }
        }
    }
    if (!encontrou) printf("Nao ha propostas pendentes para esse responsavel.\n");
}

void devolverBrinquedo(void) {
    if (!qtdEmprestimos) { printf("Nenhum emprestimo registrado.\n"); return; }
    listarEmprestimos();
    int id = lerInteiro("ID do emprestimo: ");
    Emprestimo *e = buscarEmprestimo(id);
    if (!e || e->devolucaoReal != 0) {
        printf("Emprestimo inexistente ou ja finalizado.\n");
        return;
    }

    int data = lerData("Data real da devolucao (AAAAMMDD): ");
    if (data == 0) return;
    if (diferencaDias(e->inicio, data) < 0) {
        printf("Data anterior ao inicio do emprestimo.\n");
        return;
    }

    int atraso = diferencaDias(e->devolucaoPrevista, data);
    float cobranca = 0;
    if (atraso > 0) {
        float valorDia;
        do {
            valorDia = lerFloat("Valor simulado por dia de atraso (R$): ");
            if (valorDia < 0) printf("O valor nao pode ser negativo.\n");
        } while (valorDia < 0);
        cobranca = atraso * valorDia;
    } else {
        atraso = 0;
    }

    e->devolucaoReal = data;
    e->cobranca = cobranca;
    Brinquedo *b = buscarBrinquedo(e->idBrinquedo);
    if (b) b->situacao = DISPONIVEL;

    char log[400];
    snprintf(log, sizeof(log),
             "Devolucao do emprestimo %d. Atraso: %d dia(s). Cobranca simulada: R$ %.2f.",
             e->id, atraso, e->cobranca);
    registrarHistorico(log);
    salvarDados();
    printf("Devolucao registrada. Dias de atraso: %d. Pendencia simulada: R$ %.2f\n",
           atraso, e->cobranca);
}

void listarEmprestimos(void) {
    if (!qtdEmprestimos) { printf("Nenhum emprestimo registrado.\n"); return; }
    for (int i = 0; i < qtdEmprestimos; i++) {
        Emprestimo *e = &emprestimos[i];
        Brinquedo *b = buscarBrinquedo(e->idBrinquedo);
        printf("ID %d | %s | Inicio %d | Prevista %d | ",
               e->id, b ? b->nome : "brinquedo removido", e->inicio, e->devolucaoPrevista);
        if (e->devolucaoReal) printf("Devolvido em %d | Pendencia R$ %.2f\n", e->devolucaoReal, e->cobranca);
        else printf("Em andamento\n");
    }
}
