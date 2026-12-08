// negociacao.c - propostas, emprestimos, devolucao e multa por atraso (F2 a F4, F6 e F7)
#include <stdio.h>
#include <string.h>
#include "sistema.h"
#include "registro.h"
#include "brinquedos.h"
#include "negociacao.h"

void criarProposta(void) {
    listarBrinquedos();
    int idB, idInt;
    printf("ID do brinquedo desejado: ");
    scanf("%d", &idB);
    Brinquedo *b = buscarBrinquedo(idB);
    if (!b || b->situacao != 0) { printf("Brinquedo indisponivel.\n"); limparBuffer(); return; }

    listarPais();
    printf("Seu ID de responsavel: ");
    scanf("%d", &idInt);
    limparBuffer();

    if (!buscarPai(idInt) || idInt == b->idPai) { printf("Responsavel invalido.\n"); return; }

    Proposta p = {0};
    p.id = qtdProp + 1;
    p.idBrinquedo = idB;
    p.idInteressado = idInt;
    p.status = 0; // Pendente
    lerTexto("Data retirada (DD/MM/AAAA): ", p.dataRetirada, 15);
    lerTexto("Data devolucao (DD/MM/AAAA): ", p.dataDevolucao, 15);
    lerTexto("Local de encontro: ", p.local, TAM);

    propostas = expandirVetor(propostas, qtdProp + 1, sizeof(Proposta));
    propostas[qtdProp++] = p;
    b->situacao = 1; // Em negociacao

    char log[250];
    sprintf(log, "Proposta %d criada para o brinquedo '%s' (Interessado ID %d).", p.id, b->nome, idInt);
    registrarLog(log);
    printf("Proposta %d criada com sucesso!\n", p.id);
}

void negociarPropostas(void) {
    int idDono, acao;
    printf("Seu ID de responsavel ofertante: ");
    scanf("%d", &idDono);
    limparBuffer();

    for (int i = 0; i < qtdProp; i++) {
        Proposta *p = &propostas[i];
        Brinquedo *b = buscarBrinquedo(p->idBrinquedo);

        if (b && b->idPai == idDono && p->status == 0) {
            printf("\nProposta %d | Brinquedo: %s | Local: %s | Retirada: %s | Devolucao: %s\n",
                   p->id, b->nome, p->local, p->dataRetirada, p->dataDevolucao);
            printf("1 - Aceitar | 2 - Recusar | 3 - Contrapropor data/local: ");
            scanf("%d", &acao);
            limparBuffer();

            if (acao == 1) {
                p->status = 1;
                b->situacao = 2; // Emprestado

                Emprestimo e = {0};
                e.id = qtdEmp + 1;
                e.idBrinquedo = b->id;
                e.idDono = idDono;
                e.idInteressado = p->idInteressado;
                strcpy(e.inicio, p->dataRetirada);
                strcpy(e.prevista, p->dataDevolucao);

                emprestimos = expandirVetor(emprestimos, qtdEmp + 1, sizeof(Emprestimo));
                emprestimos[qtdEmp++] = e;

                char log[250];
                sprintf(log, "Proposta %d aceita. Emprestimo %d iniciado ('%s').", p->id, e.id, b->nome);
                registrarLog(log);
                printf("Emprestimo %d gerado!\n", e.id);
            } else if (acao == 2) {
                p->status = 2;
                b->situacao = 0; // Volta a ficar disponivel
                char log[250];
                sprintf(log, "Proposta %d recusada.", p->id);
                registrarLog(log);
            } else if (acao == 3) {
                lerTexto("Nova data de retirada (DD/MM/AAAA): ", p->dataRetirada, 15);
                lerTexto("Nova data de devolucao (DD/MM/AAAA): ", p->dataDevolucao, 15);
                lerTexto("Novo local de encontro: ", p->local, TAM);
                char log[250];
                sprintf(log, "Contraproposta registrada na proposta %d.", p->id);
                registrarLog(log);
                printf("Contraproposta registrada!\n");
            }
        }
    }
}

void devolverBrinquedo(void) {
    listarEmprestimos();
    int idEmp;
    float valorDia;
    printf("ID do emprestimo para devolucao: ");
    scanf("%d", &idEmp);
    limparBuffer();

    for (int i = 0; i < qtdEmp; i++) {
        if (emprestimos[i].id == idEmp && !emprestimos[i].finalizado) {
            lerTexto("Data real da devolucao (DD/MM/AAAA): ", emprestimos[i].real, 15);

            int diasAtraso = dataParaDias(emprestimos[i].real) - dataParaDias(emprestimos[i].prevista);
            if (diasAtraso > 0) {
                printf("Atraso de %d dia(s). Valor da multa por dia (R$): ", diasAtraso);
                scanf("%f", &valorDia);
                limparBuffer();
                emprestimos[i].multa = diasAtraso * valorDia;
            } else {
                diasAtraso = 0;
                emprestimos[i].multa = 0;
            }

            emprestimos[i].finalizado = 1;
            Brinquedo *b = buscarBrinquedo(emprestimos[i].idBrinquedo);
            if (b) b->situacao = 0;

            char log[250];
            sprintf(log, "Devolucao emp. %d | Atraso: %d dia(s) | Cobranca: R$ %.2f",
                    emprestimos[i].id, diasAtraso, emprestimos[i].multa);
            registrarLog(log);
            printf("Devolucao concluida! Atraso: %d dia(s). Multa: R$ %.2f\n",
                   diasAtraso, emprestimos[i].multa);
            return;
        }
    }
    printf("Emprestimo nao encontrado ou ja finalizado.\n");
}

void listarEmprestimos(void) {
    for (int i = 0; i < qtdEmp; i++) {
        Brinquedo *b = buscarBrinquedo(emprestimos[i].idBrinquedo);
        printf("ID %d | %s | Prev: %s | Status: %s | Multa: R$ %.2f\n",
               emprestimos[i].id, b ? b->nome : "?", emprestimos[i].prevista,
               emprestimos[i].finalizado ? "Devolvido" : "Ativo", emprestimos[i].multa);
    }
}