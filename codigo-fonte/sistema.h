/* sistema.h - tipos, variaveis globais, leitura de dados, datas, buscas e responsaveis */
#ifndef SISTEMA_H
#define SISTEMA_H

#define TAM         160   /* tamanho dos campos de texto (o carregamento usa %159[^|]) */
#define TAM_MSG     400   /* tamanho de uma mensagem do historico (carregamento usa %399) */
#define DIAS_SEMANA 7
#define TURNOS      3     /* manha, tarde, noite */

/* Guardados em campos int (situacao e status) para poder usar %d nos arquivos */
enum { DISPONIVEL = 0, EM_NEGOCIACAO = 1, EMPRESTADO = 2 };   /* Brinquedo.situacao */
enum { PENDENTE = 0, ACEITA = 1, RECUSADA = 2 };              /* Proposta.status    */

typedef struct {
    int id;
    char nome[TAM];
    int disponibilidade[DIAS_SEMANA][TURNOS];   /* 1 = pode retirar/devolver */
} Pai;

typedef struct {
    int id;
    int idPai;               /* dono do brinquedo */
    int situacao;
    char nome[TAM];
    char descricao[TAM];
    char linkFoto[TAM];
    char condicao[TAM];
} Brinquedo;

typedef struct {
    int id;
    int idBrinquedo;
    int idInteressado;
    int dataRetirada;        /* AAAAMMDD */
    int dataDevolucao;       /* AAAAMMDD */
    char local[TAM];
    int status;
} Proposta;

typedef struct {
    int id;
    int idBrinquedo;
    int idDono;
    int idInteressado;
    int inicio;              /* AAAAMMDD */
    int devolucaoPrevista;   /* AAAAMMDD */
    int devolucaoReal;       /* AAAAMMDD, 0 = ainda nao devolvido */
    float cobranca;
} Emprestimo;

typedef struct {
    int id;
    char mensagem[TAM_MSG];
} Registro;

/* ---------- dados em memoria (vetores dinamicos) ---------- */
extern Pai        *pais;        extern int qtdPais,        proxPai;
extern Brinquedo  *brinquedos;  extern int qtdBrinquedos,  proxBrinquedo;
extern Proposta   *propostas;   extern int qtdPropostas,   proxProposta;
extern Emprestimo *emprestimos; extern int qtdEmprestimos, proxEmprestimo;
extern Registro   *historico;   extern int qtdHistorico,   proxRegistro;

/* ---------- leitura de dados ---------- */
int   lerInteiro(const char *msg);                               /* fim da entrada devolve 0 */
float lerFloat(const char *msg);                                 /* aceita 2.5 ou 2,5        */
void  lerTexto(const char *msg, char *dest, int tam);            /* troca '|' por '/'        */
int   lerTextoObrigatorio(const char *msg, char *dest, int tam); /* 0 se a entrada acabou    */
int   lerData(const char *msg);                                  /* AAAAMMDD valida; 0 = cancelou */

/* ---------- datas ---------- */
int dataValida(int data);
int diferencaDias(int de, int ate);   /* ate - de, em dias (negativo se ate < de) */

/* ---------- buscas ---------- */
Pai        *buscarPai(int id);
Brinquedo  *buscarBrinquedo(int id);
Emprestimo *buscarEmprestimo(int id);

/* ---------- responsaveis ---------- */
void cadastrarPai(void);
void listarPais(void);

/* ---------- F9 (a implementar) ---------- */
void exibirMatrizDisponibilidade(void);

/* ---------- memoria ---------- */
void liberarMemoria(void);

#endif
