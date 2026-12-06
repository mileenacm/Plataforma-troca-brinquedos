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

  Os dados ficam na pasta "dados" (ela precisa existir ao lado do programa).
  Datas no formato AAAAMMDD (ex.: 20261220).
*/
#include <stdio.h>
#include "sistema.h"
#include "brinquedos.h"
#include "negociacao.h"
#include "registro.h"

int main(void) {
    int opcao;

    if (!carregarDados()) {
        /* se nao carregou tudo, nao salva para nao apagar os arquivos antigos */
        printf("Nao foi possivel carregar os dados. Encerrando sem salvar.\n");
        liberarMemoria();
        return 1;
    }

    do {
        printf("\n============================================\n");
        printf(" SISTEMA DE TROCAS E EMPRESTIMOS DE BRINQUEDOS\n");
        printf("============================================\n");
        printf("1  - Cadastrar responsavel\n");
        printf("2  - Cadastrar brinquedo\n");
        printf("3  - Listar brinquedos\n");
        printf("4  - Demonstrar interesse / criar proposta\n");
        printf("5  - Negociar propostas (responsavel ofertante)\n");
        printf("6  - Registrar devolucao e calcular atraso\n");
        printf("7  - Consultar brinquedos (por nome ou situacao)\n");
        printf("8  - Ver matriz de disponibilidade em comum\n");
        printf("9  - Consultar historico publico\n");
        printf("10 - Listar emprestimos\n");
        printf("0  - Salvar e sair\n");

        opcao = lerInteiro("Escolha: ");
        switch (opcao) {
            case 1: cadastrarPai(); break;
            case 2: cadastrarBrinquedo(); break;
            case 3: listarBrinquedos(); break;
            case 4: demonstrarInteresse(); break;
            case 5: negociarPropostas(); break;
            case 6: devolverBrinquedo(); break;
            case 7: consultarBrinquedos(); break;
            case 8: exibirMatrizDisponibilidade(); break;
            case 9: exibirHistorico(); break;
            case 10: listarEmprestimos(); break;
            case 0:
                if (salvarDados()) printf("Dados salvos. Encerrando...\n");
                else printf("Encerrando, mas houve erro ao salvar.\n");
                break;
            default: printf("Opcao invalida.\n");
        }
    } while (opcao != 0);

    liberarMemoria();
    return 0;
}
