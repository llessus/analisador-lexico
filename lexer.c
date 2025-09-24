#include "lexer.h"
#include <stdio.h>
#include <stdlib.h>

int pegarTamanhoString(const char* str) {
    int tamanho = 0;
    while (str[tamanho] != '\0') tamanho++;
    return tamanho;
}
void copiarString(char* destino, const char* origem) {
    int i = 0;
    while (origem[i] != '\0') {
        destino[i] = origem[i];
        i++;
    }
    destino[i] = '\0';
}
int comparaStrings(const char* str1, const char* str2) {
    int i = 0;
    while (str1[i] == str2[i]) {
        if (str1[i] == '\0') return 1;
        i++;
    }
    return 0;
}
int ehDigito(char c) { return c >= '0' && c <= '9'; }
int ehLetra(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }
int ehLetraOuDigito(char c) { return ehLetra(c) || ehDigito(c); }
char converterParaMinusculo(char c) {
    if (c >= 'A' && c <= 'Z') return c + ('a' - 'A');
    return c;
}

//LÓGICA DA TABELA DE SÍMBOLOS 

#define TAMANHO_MAX_TABELA 100
typedef struct { char* lexema; TokenType type; } Simbolo;
static Simbolo tabelaDeSimbolos[TAMANHO_MAX_TABELA];
static int totalSimbolos = 0;

static int procurarSimbolo(const char* lexema) {
    for (int i = 0; i < totalSimbolos; i++) if (comparaStrings(tabelaDeSimbolos[i].lexema, lexema)) return i;
    return -1;
}
static int inserirSimbolo(const char* lexema, TokenType type) {
    if (totalSimbolos >= TAMANHO_MAX_TABELA) return -1;
    int indiceExistente = procurarSimbolo(lexema);
    if (indiceExistente != -1) return indiceExistente;
    tabelaDeSimbolos[totalSimbolos].lexema = malloc(pegarTamanhoString(lexema) + 1);
    if (tabelaDeSimbolos[totalSimbolos].lexema == NULL) exit(1);
    copiarString(tabelaDeSimbolos[totalSimbolos].lexema, lexema);
    tabelaDeSimbolos[totalSimbolos].type = type;
    return totalSimbolos++;
}
void mostrarTabelaDeSimbolos() {
    printf("\n--- Tabela de Símbolos Final ---\n");
    for (int i = 0; i < totalSimbolos; i++) printf("  Índice %02d: Lexema = %-15s | Tipo = %s\n", i, tabelaDeSimbolos[i].lexema, nomesDosTokens[tabelaDeSimbolos[i].type]);
    printf("--------------------------------\n");
}
void limparTabela() {
    for (int i = 0; i < totalSimbolos; i++) {
        free(tabelaDeSimbolos[i].lexema);
        tabelaDeSimbolos[i].lexema = NULL;
    }
    totalSimbolos = 0;
}

// LÓGICA DO ANALISADOR LÉXICO

void prepararAnalisador(Analisador* an, const char* codigoFonte) {
    an->codigoFonte = codigoFonte;
    an->posicaoAtual = 0;
    an->linha = 1;
    an->coluna = 1;
    limparTabela();
    inserirSimbolo("program", TOKEN_PROGRAM); inserirSimbolo("var", TOKEN_VAR);
    inserirSimbolo("integer", TOKEN_INTEGER); inserirSimbolo("real", TOKEN_REAL);
    inserirSimbolo("begin", TOKEN_BEGIN); inserirSimbolo("end", TOKEN_END);
    inserirSimbolo("if", TOKEN_IF); inserirSimbolo("then", TOKEN_THEN);
    inserirSimbolo("else", TOKEN_ELSE); inserirSimbolo("while", TOKEN_WHILE);
    inserirSimbolo("do", TOKEN_DO);
}
static char olharProximo(Analisador* an) { return an->codigoFonte[an->posicaoAtual]; }
static char consumirCaractere(Analisador* an) {
    char c = an->codigoFonte[an->posicaoAtual];
    if (c != '\0'){
        if (c == '\n') {
            an->linha++; an->coluna = 1;
        } else {
            an->coluna++;
        }
        an->posicaoAtual++;
    }
    return c;
}
static Token montarToken(TokenType type, const char* lexema, int linha, int coluna) {
    Token token;
    token.type = type;
    token.linha = linha;
    token.coluna = coluna;
    token.lexema = malloc(pegarTamanhoString(lexema) + 1);
    if (token.lexema == NULL) exit(1);
    copiarString(token.lexema, lexema);
    return token;
}
static void ignorarEspacos(Analisador* an) {
    while (1) {
        char c = olharProximo(an);
        if (c == ' ' || c == '\r' || c == '\t' || c == '\n') consumirCaractere(an);
        else break;
    }
}
Token pegarProximoToken(Analisador* an) {
    ignorarEspacos(an);
    int linhaInicial = an->linha;
    int colunaInicial = an->coluna;
    int posicaoInicial = an->posicaoAtual;
    char caractereAtual = consumirCaractere(an);
    if (caractereAtual == '\0') return montarToken(TOKEN_EOF, "EOF", linhaInicial, colunaInicial);
    if (ehLetra(caractereAtual)) {
        while (ehLetraOuDigito(olharProximo(an))) consumirCaractere(an);
        int tamanhoDoLexema = an->posicaoAtual - posicaoInicial;
        char lexemaAtual[tamanhoDoLexema + 1];
        for(int i = 0; i < tamanhoDoLexema; i++) lexemaAtual[i] = an->codigoFonte[posicaoInicial + i];
        lexemaAtual[tamanhoDoLexema] = '\0';
        char lexemaMinusculo[tamanhoDoLexema + 1];
        for (int i = 0; i < tamanhoDoLexema; i++) lexemaMinusculo[i] = converterParaMinusculo(lexemaAtual[i]);
        lexemaMinusculo[tamanhoDoLexema] = '\0';
        int indiceNaTabela = procurarSimbolo(lexemaMinusculo);
        if (indiceNaTabela != -1 && tabelaDeSimbolos[indiceNaTabela].type != TOKEN_ID) {
            return montarToken(tabelaDeSimbolos[indiceNaTabela].type, tabelaDeSimbolos[indiceNaTabela].lexema, linhaInicial, colunaInicial);
        } else {
            if (procurarSimbolo(lexemaAtual) == -1) inserirSimbolo(lexemaAtual, TOKEN_ID);
            return montarToken(TOKEN_ID, lexemaAtual, linhaInicial, colunaInicial);
        }
    }
    if (ehDigito(caractereAtual)) {
        while (ehDigito(olharProximo(an))) consumirCaractere(an);
        if (olharProximo(an) == '.' && ehDigito(an->codigoFonte[an->posicaoAtual + 1])) {
            consumirCaractere(an);
            while (ehDigito(olharProximo(an))) consumirCaractere(an);
        }
        int tamanhoDoLexema = an->posicaoAtual - posicaoInicial;
        char lexemaAtual[tamanhoDoLexema + 1];
        for(int i = 0; i < tamanhoDoLexema; i++) lexemaAtual[i] = an->codigoFonte[posicaoInicial + i];
        lexemaAtual[tamanhoDoLexema] = '\0';
        return montarToken(TOKEN_NUMBER, lexemaAtual, linhaInicial, colunaInicial);
    }
    if (caractereAtual == '+') return montarToken(TOKEN_OP_AD, "+", linhaInicial, colunaInicial);
    else if (caractereAtual == '-') return montarToken(TOKEN_OP_MIN, "-", linhaInicial, colunaInicial);
    else if (caractereAtual == '*') return montarToken(TOKEN_OP_MUL, "*", linhaInicial, colunaInicial);
    else if (caractereAtual == '/') return montarToken(TOKEN_OP_DIV, "/", linhaInicial, colunaInicial);
    else if (caractereAtual == '(') return montarToken(TOKEN_SMB_OPA, "(", linhaInicial, colunaInicial);
    else if (caractereAtual == ')') return montarToken(TOKEN_SMB_CPA, ")", linhaInicial, colunaInicial);
    else if (caractereAtual == ',') return montarToken(TOKEN_SMB_COM, ",", linhaInicial, colunaInicial);
    else if (caractereAtual == ';') return montarToken(TOKEN_SMB_SEM, ";", linhaInicial, colunaInicial);
    else if (caractereAtual == '.') return montarToken(TOKEN_SMB_DOT, ".", linhaInicial, colunaInicial);
    else if (caractereAtual == '=') return montarToken(TOKEN_OP_EQ, "=", linhaInicial, colunaInicial);
    else if (caractereAtual == ':') {
        if (olharProximo(an) == '=') { consumirCaractere(an); return montarToken(TOKEN_OP_ASS, ":=", linhaInicial, colunaInicial); }
        else { return montarToken(TOKEN_SMB_COL, ":", linhaInicial, colunaInicial); }
    } else if (caractereAtual == '<') {
        if (olharProximo(an) == '=') { consumirCaractere(an); return montarToken(TOKEN_OP_LE, "<=", linhaInicial, colunaInicial); }
        else if (olharProximo(an) == '>') { consumirCaractere(an); return montarToken(TOKEN_OP_NE, "<>", linhaInicial, colunaInicial); }
        else { return montarToken(TOKEN_OP_LT, "<", linhaInicial, colunaInicial); }
    } else if (caractereAtual == '>') {
        if (olharProximo(an) == '=') { consumirCaractere(an); return montarToken(TOKEN_OP_GE, ">=", linhaInicial, colunaInicial); }
        else { return montarToken(TOKEN_OP_GT, ">", linhaInicial, colunaInicial); }
    }
    char textoDoErro[2] = {caractereAtual, '\0'};
    return montarToken(TOKEN_ERROR, textoDoErro, linhaInicial, colunaInicial);
}
const char* nomesDosTokens[] = {
    "PROGRAM", "VAR", "INTEGER", "REAL", "BEGIN", "END", "IF", "THEN", "ELSE", "WHILE", "DO", 
    "OP_EQ", "OP_GE", "OP_MUL", "OP_NE", "OP_LE", "OP_DIV", "OP_GT", "OP_AD", "OP_ASS", "OP_LT", 
    "OP_MIN", "SMB_OBC", "SMB_COM", "SMB_CBC", "SMB_SEM", "SMB_OPA", "SMB_CPA", "SMB_DOT", 
    "SMB_COL", "ID", "NUMBER", "EOF", "ERROR"
};
void escreverTokenNoArquivo(Token token, FILE* arquivoDeSaida) {
    if (arquivoDeSaida) {
        fprintf(arquivoDeSaida, "<%s, \"%s\"> (Linha: %d, Coluna: %d)\n",
               nomesDosTokens[token.type], token.lexema, token.linha, token.coluna);
    }
}