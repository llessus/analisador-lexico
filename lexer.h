#ifndef LEXER_H
#define LEXER_H

#include <stdio.h>

typedef enum {
    TOKEN_PROGRAM, TOKEN_VAR, TOKEN_INTEGER, TOKEN_REAL, TOKEN_BEGIN, TOKEN_END,
    TOKEN_IF, TOKEN_THEN, TOKEN_ELSE, TOKEN_WHILE, TOKEN_DO, TOKEN_OP_EQ, TOKEN_OP_GE,
    TOKEN_OP_MUL, TOKEN_OP_NE, TOKEN_OP_LE, TOKEN_OP_DIV, TOKEN_OP_GT, TOKEN_OP_AD,
    TOKEN_OP_ASS, TOKEN_OP_LT, TOKEN_OP_MIN, TOKEN_SMB_OBC, TOKEN_SMB_COM, TOKEN_SMB_CBC,
    TOKEN_SMB_SEM, TOKEN_SMB_OPA, TOKEN_SMB_CPA, TOKEN_SMB_DOT, TOKEN_SMB_COL, TOKEN_ID,
    TOKEN_NUMBER, TOKEN_EOF, TOKEN_ERROR
} TokenType;

typedef struct {
    TokenType type;
    char* lexema;
    int linha;
    int coluna;
} Token;


typedef struct {
    const char* codigoFonte;
    int posicaoAtual;
    int linha;
    int coluna;
} Analisador;

extern const char* nomesDosTokens[];

void prepararAnalisador(Analisador* an, const char* codigoFonte);
Token pegarProximoToken(Analisador* an);
void escreverTokenNoArquivo(Token token, FILE* arquivoDeSaida);
void mostrarTabelaDeSimbolos();
void limparTabela();

#endif // LEXER_H