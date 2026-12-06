#include <stdio.h>
#include <string.h>
#include "brinquedo.h"


void cadastro_pais(int *id_pai_responsavel, int *id_pai_interessado){

    int resposta;
    
    printf("Seja Bem-Vind(a/o/e) ao nosso sistema!\n");
    printf("Você deseja cadastrar um brinquedo ou pedir emprestado?"); 
    printf("\n");
    printf("[1] - Digite 1 para cadastro\n");
    printf("[2] - Digite 2 para ver catálogo\n");
    scanf("%d", &resposta);

    switch(resposta){
        case 1:
            printf("Por favor, insira seu ID:\n");
            scanf("%d", &*id_pai_responsavel);
            break;

        case 2:
            printf("Primeiro, insira seu ID:\n");
            scanf("%d", &*id_pai_interessado);
            break;

        default:
            printf("Opção inválida!");

    }

   
}


int main(){

    int id_pai_responsavel;
    int id_pai_interessado;
    int resposta;

    int cadastro = cadastro_pais();


}




