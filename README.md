# Plataforma-troca-brinquedos

Consiste em um sistema que realiza o empréstimo de brinquedos. Esse sistema foi desenvolvido para a disciplina de Linguagem de Programação - I e põe em prática conceitos essenciais de manipulação de dados e controle de memória, através de ponteiros, vetores, matrizes, alocação dinâmica, struct e arquivs. 

# Como funciona a plataforma

Funcionaidades:

F1 - Os pais podem cadastrar o brinquedo, descrevendo suas características, adicionando imagens e registrando a situação do empréstimo;

F2 - Os pais manifestam interesse pelo brinquedo e entram na fila de propostas;

F3 - O ofertante escolhe com quem negociar e aceitar;

F4 - O interessado propõe ou contrapõe período e local de retirada;

F5 - O histórico de empréstimo, devolução, proposta, aceite, devolução e cobrança fica registrado em um arquivo público ou log consultável a todos os pais;

F6 - O sistema registra início e devolução prevista e calcula os dias de atraso;

F7 - Cobrança por atraso: gera uma pendência simulada, com valor proporcional aos dias de atraso, registrada no histórico;

F8 - O sistema permite a busca de brinquedos por nome ou situação, sempre com a listagem atualizada;

F9 - O sistema mostra uma tabela de dias da semana por turnos mostra quando cada pai pode retirar ou devolver, e sugere
horários em comum;

# Como o código está organizado
 
 O projeto foi modularizado em arquivoc .c e .h(header).

  Modulos:
    main.c      - menu principal
    sistema     - tipos, leitura de dados, datas, buscas e responsaveis
    brinquedos  - cadastro, listagem e consulta de brinquedos
    negociacao  - propostas, emprestimos e devolucoes
    registro    - historico publico e arquivos

  Compilacao:
    gcc *.c -o sistema
  
    
  Executável:
    ./sistema

