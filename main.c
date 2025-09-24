#include <stdio.h>
#include <stdlib.h>
#include "lexer.h"

void executarTeste(const char* codigoFonte, const char* nomeDoTeste, FILE* arquivoDeSaida) {
    printf("\n--- Executando Teste: %s ---\n", nomeDoTeste);
    fprintf(arquivoDeSaida, "--- Teste: %s ---\n", nomeDoTeste);
    fprintf(arquivoDeSaida, "Código Fonte:\n%s\n\n", codigoFonte);
    fprintf(arquivoDeSaida, "Tokens Reconhecidos:\n");

    Analisador analisador;
    prepararAnalisador(&analisador, codigoFonte);

    Token token;
    do {
        token = pegarProximoToken(&analisador);
        escreverTokenNoArquivo(token, arquivoDeSaida);
        
        if (token.lexema != NULL) {
            free(token.lexema);
        }
        
        if (token.type == TOKEN_ERROR) {
            printf(">>> Erro léxico encontrado no teste '%s'\n", nomeDoTeste);
            break;
        }
    } while (token.type != TOKEN_EOF);
    
    mostrarTabelaDeSimbolos();
    limparTabela();
    fprintf(arquivoDeSaida, "\n\n");
}

int main() {
    FILE* arquivoDeSaida = fopen("saida.lex", "w");
    if (arquivoDeSaida == NULL) {
        printf("ERRO FATAL: Não foi possível criar o arquivo de saída 'saida.lex'.\n");
        return 1;
    }

    const char* testeValido1 = 
        "program Soma;\n"
        "var a, b : integer;\n"
        "begin\n"
        "  a := 10;\n"
        "end.";
    executarTeste(testeValido1, "Válido 1 - Programa Simples", arquivoDeSaida);

    const char* testeValido2 =
        "if x <> y then\n"
        "  maior := x\n"
        "else\n"
        "  maior := y;";
    executarTeste(testeValido2, "Válido 2 - Expressão Condicional", arquivoDeSaida);

    const char* testeValido3 =
        "while contador <= 100 do\n"
        "  soma := soma + 1;";
    executarTeste(testeValido3, "Válido 3 - Laço de Repetição", arquivoDeSaida);

    const char* testeInvalido1 = "var # invalido : integer;";
    executarTeste(testeInvalido1, "Inválido 1 - Caractere Desconhecido (#)", arquivoDeSaida);

    const char* testeInvalido2 = "resultado : 50.5;";
    executarTeste(testeInvalido2, "Inválido 2 - Operador de atribuição incompleto (:)", arquivoDeSaida);
    
    const char* testeInvalido3 = "valor := 123.;";
    executarTeste(testeInvalido3, "Inválido 3 - Número mal formado (ponto sem dígito)", arquivoDeSaida);


    fclose(arquivoDeSaida);
    printf("\nAnálise concluída com sucesso. Resultados salvos em 'saida.lex'.\n");
    return 0;
}