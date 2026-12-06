/* brinquedos.h - cadastro, listagem e consulta de brinquedos */
#ifndef BRINQUEDOS_H
#define BRINQUEDOS_H

extern const char *nomesSituacao[];   /* "Disponivel", "Em negociacao", "Emprestado" */

void cadastrarBrinquedo(void);
void listarBrinquedos(void);
void consultarBrinquedos(void);       /* busca por nome ou situacao */

#endif
