/*
  SISTEMA DE TROCAS E EMPRESTIMOS DE BRINQUEDOS
  Tema 1 - Trabalho Final de Linguagem de Programacao em C

  Modulos:
    main.c      - menu principal
    sistema     - tipos, leitura de dados, datas, buscas e responsaveis
    brinquedos  - cadastro, listagem e consulta de brinquedos
    negociacao  - propostas, emprestimos e devolucoes
    registro    - historico publico e arquivos

  Compilacao:
    gcc main.c sistema.c brinquedos.c negociacao.c registro.c -o sistema_brinquedos -std=c11
*/
#include <stdio.h>
#include "sistema.h"
#include "brinquedos.h"
#include "negociacao.h"
#include "registro.h"

int main(void) {
    int op;
    carregarDados();

    do {
        printf("\n=== TROCA DE BRINQUEDOS ===\n");
        printf("1. Cadastrar responsavel\n");
        printf("2. Cadastrar brinquedo\n");
        printf("3. Listar brinquedos\n");
        printf("4. Consultar brinquedos\n");
        printf("5. Criar proposta\n");
        printf("6. Negociar propostas\n");
        printf("7. Devolver brinquedo\n");
        printf("8. Listar emprestimos\n");
        printf("9. Matriz de disponibilidade\n");
        printf("10. Historico publico\n");
        printf("0. Salvar e sair\nEscolha: ");
        scanf("%d", &op);
        limparBuffer();

        switch (op) {
            case 1: cadastrarPai(); break;
            case 2: cadastrarBrinquedo(); break;
            case 3: listarBrinquedos(); break;
            case 4: consultarBrinquedos(); break;
            case 5: criarProposta(); break;
            case 6: negociarPropostas(); break;
            case 7: devolverBrinquedo(); break;
            case 8: listarEmprestimos(); break;
            case 9: matrizDisponibilidade(); break;
            case 10: exibirHistorico(); break;
            case 0: salvarDados(); printf("Dados salvos!\n"); break;
            default: printf("Opcao invalida!\n");
        }
    } while (op != 0);

    liberarMemoria();
    return 0;
}