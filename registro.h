/* registro.h - historico publico e arquivos da pasta dados/ */
#ifndef REGISTRO_H
#define REGISTRO_H

void registrarHistorico(const char *mensagem);
void exibirHistorico(void);
int  salvarDados(void);     /* 1 = tudo salvo, 0 = algum arquivo falhou */
int  carregarDados(void);   /* 1 = ok (arquivos ausentes contam como ok), 0 = falta de memoria */

#endif