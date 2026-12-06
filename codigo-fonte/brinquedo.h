//declarando as estruturas principais,
// a de emprestimo e a de dados dos brinquedos

//emprestimo
typedef struct{
    int situacao;

    //Emprestimo.emprestimoAtual.situacao = 1; --> disponivel
    // = 2 --> emprestado
    // = 3 --> em negociacao

    int id_pai_interessado;
    int id_pai_responsavel;

    char data_emprestimo[11];
    char data_devolucao[11];
    
} Emprestimo;


//implementar o cadastro dos brinquedos
// ou seja, seus dados
typedef struct {

    int id_brinquedo;
    char nome[100];
    char descricao[200];
    char categoria[50];
    char link_imagem[100];
    char condicao_do_brinquedo[100];
    Emprestimo emprestimoAtual;

} dados_brinquedo;







