/* sistema.c - dados em memoria, leitura de entrada, datas, buscas e responsaveis */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include "sistema.h"
#include "registro.h"

/* ---------- dados em memoria ---------- */
Pai        *pais        = NULL; int qtdPais        = 0; int proxPai        = 1;
Brinquedo  *brinquedos  = NULL; int qtdBrinquedos  = 0; int proxBrinquedo  = 1;
Proposta   *propostas   = NULL; int qtdPropostas   = 0; int proxProposta   = 1;
Emprestimo *emprestimos = NULL; int qtdEmprestimos = 0; int proxEmprestimo = 1;
Registro   *historico   = NULL; int qtdHistorico   = 0; int proxRegistro   = 1;

/* ---------- leitura de dados ---------- */

/* Le uma linha inteira. Devolve 0 se a entrada acabou (EOF). */
static int lerLinha(const char *msg, char *buf, int tam) {
    printf("%s", msg);
    fflush(stdout);
    if (!fgets(buf, tam, stdin)) { buf[0] = '\0'; return 0; }

    size_t n = strlen(buf);
    if (n > 0 && buf[n - 1] == '\n') {
        buf[--n] = '\0';
    } else {
        /* linha maior que o buffer: descarta o resto para nao atrapalhar a proxima leitura */
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
    }
    if (n > 0 && buf[n - 1] == '\r') buf[n - 1] = '\0';
    return 1;
}

/* Tira espacos das pontas e troca '|' por '/', porque '|' separa os campos nos arquivos. */
static void normalizarCampo(char *s) {
    for (char *p = s; *p; p++) if (*p == '|') *p = '/';

    char *ini = s;
    while (*ini && isspace((unsigned char)*ini)) ini++;
    size_t n = strlen(ini);
    while (n > 0 && isspace((unsigned char)ini[n - 1])) n--;
    memmove(s, ini, n);
    s[n] = '\0';
}

int lerInteiro(const char *msg) {
    char buf[64], *fim;
    for (;;) {
        if (!lerLinha(msg, buf, sizeof(buf))) return 0;   /* fim da entrada */
        errno = 0;
        long v = strtol(buf, &fim, 10);
        while (*fim && isspace((unsigned char)*fim)) fim++;
        if (fim != buf && *fim == '\0' && errno == 0 && v >= INT_MIN && v <= INT_MAX)
            return (int)v;
        printf("Valor invalido. Digite um numero inteiro.\n");
    }
}

float lerFloat(const char *msg) {
    char buf[64], *fim;
    for (;;) {
        if (!lerLinha(msg, buf, sizeof(buf))) return 0;
        for (char *p = buf; *p; p++) if (*p == ',') *p = '.';   /* aceita 2,50 */
        errno = 0;
        float v = strtof(buf, &fim);
        while (*fim && isspace((unsigned char)*fim)) fim++;
        if (fim != buf && *fim == '\0' && errno == 0) return v;
        printf("Valor invalido. Digite um numero (ex.: 2.50).\n");
    }
}

void lerTexto(const char *msg, char *dest, int tam) {
    if (!lerLinha(msg, dest, tam)) return;
    normalizarCampo(dest);
}

int lerTextoObrigatorio(const char *msg, char *dest, int tam) {
    for (;;) {
        if (!lerLinha(msg, dest, tam)) return 0;
        normalizarCampo(dest);
        if (dest[0] != '\0') return 1;
        printf("Este campo e obrigatorio.\n");
    }
}

int lerData(const char *msg) {
    for (;;) {
        int d = lerInteiro(msg);
        if (d == 0) { printf("Operacao cancelada.\n"); return 0; }
        if (dataValida(d)) return d;
        printf("Data invalida. Use AAAAMMDD (ex.: 20261220) ou 0 para cancelar.\n");
    }
}

/* ---------- datas ---------- */

int dataValida(int data) {
    int ano = data / 10000, mes = (data / 100) % 100, dia = data % 100;
    static const int diasNoMes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (ano < 1900 || ano > 2200 || mes < 1 || mes > 12 || dia < 1) return 0;
    int limite = diasNoMes[mes - 1];
    if (mes == 2 && ((ano % 4 == 0 && ano % 100 != 0) || ano % 400 == 0)) limite = 29;
    return dia <= limite;
}

/* dias contados a partir de 01/01/1970 (trata ano bissexto) */
static long diasDesdeEpoca(int data) {
    int y = data / 10000, m = (data / 100) % 100, d = data % 100;
    if (m <= 2) y--;
    long era = (y >= 0 ? y : y - 399) / 400;
    long yoe = y - era * 400;
    long doy = (153L * (m > 2 ? m - 3 : m + 9) + 2) / 5 + d - 1;
    long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

int diferencaDias(int de, int ate) {
    return (int)(diasDesdeEpoca(ate) - diasDesdeEpoca(de));
}

/* ---------- buscas ---------- */

Pai *buscarPai(int id) {
    for (int i = 0; i < qtdPais; i++) if (pais[i].id == id) return &pais[i];
    return NULL;
}

Brinquedo *buscarBrinquedo(int id) {
    for (int i = 0; i < qtdBrinquedos; i++) if (brinquedos[i].id == id) return &brinquedos[i];
    return NULL;
}

Emprestimo *buscarEmprestimo(int id) {
    for (int i = 0; i < qtdEmprestimos; i++) if (emprestimos[i].id == id) return &emprestimos[i];
    return NULL;
}

/* ---------- responsaveis ---------- */

void cadastrarPai(void) {
    Pai p = {0};
    if (!lerTextoObrigatorio("Nome do responsavel: ", p.nome, TAM)) return;

    Pai *novo = realloc(pais, (qtdPais + 1) * sizeof(Pai));
    if (!novo) { printf("Falha de memoria.\n"); return; }

    p.id = proxPai++;
    pais = novo;
    pais[qtdPais++] = p;

    char log[TAM_MSG];
    snprintf(log, sizeof(log), "Responsavel '%s' cadastrado (ID %d).", p.nome, p.id);
    registrarHistorico(log);
    salvarDados();
    printf("Responsavel cadastrado com ID %d.\n", p.id);
}

void listarPais(void) {
    if (!qtdPais) { printf("Nenhum responsavel cadastrado.\n"); return; }
    printf("\nResponsaveis:\n");
    for (int i = 0; i < qtdPais; i++)
        printf("  ID %d | %s\n", pais[i].id, pais[i].nome);
}

/* ---------- F9 ---------- */

/* TODO (F9): ler a disponibilidade de dois responsaveis (pais[i].disponibilidade[dia][turno]),
 * mostrar a tabela de dias x turnos e sugerir os horarios em que AMBOS podem. */
void exibirMatrizDisponibilidade(void) {
    printf("Funcionalidade F9 ainda nao implementada.\n");
}

/* ---------- memoria ---------- */

void liberarMemoria(void) {
    free(pais);        pais = NULL;        qtdPais = 0;
    free(brinquedos);  brinquedos = NULL;  qtdBrinquedos = 0;
    free(propostas);   propostas = NULL;   qtdPropostas = 0;
    free(emprestimos); emprestimos = NULL; qtdEmprestimos = 0;
    free(historico);   historico = NULL;   qtdHistorico = 0;
}