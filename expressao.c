#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

#include "expressao.h"

#define PI 3.14159

// Pilha para números (avaliação)
typedef struct {
    float dados[100];
    int topo;
} PilhaNumeros;

// Pilha para strings (conversão)
typedef struct {
    char dados[100][512];
    int topo;
} PilhaStrings;

// Funções para pilha de números
void initNumero(PilhaNumeros *p) { 
    p->topo = -1;
}
void empilhaNumero(PilhaNumeros *p, float valor) { 
    p->dados[++(p->topo)] = valor; 
}
float desempilhaNumero(PilhaNumeros *p) { 
    return p->dados[(p->topo)--]; 
}

// Funções para pilha de strings
void initString(PilhaStrings *p) { p->topo = -1; }
void empilhaString(PilhaStrings *p, char *str) { strcpy(p->dados[++(p->topo)], str); }
char* desempilhaString(PilhaStrings *p) { return p->dados[(p->topo)--]; }

// Verifica se é número
int ehNumero(char *token) {
    return isdigit(token[0]) || (token[0] == '.' && isdigit(token[1]));
}

// Verifica se é operador binário
int ehOperadorBinario(char *token) {
    return strcmp(token, "+") == 0 || strcmp(token, "-") == 0 ||
           strcmp(token, "*") == 0 || strcmp(token, "/") == 0 ||
           strcmp(token, "%") == 0 || strcmp(token, "^") == 0;
}

// Verifica se é função matemática
int ehFuncaoMatematica(char *token) {
    return strcmp(token, "sen") == 0 || strcmp(token, "cos") == 0 ||
           strcmp(token, "tg") == 0 || strcmp(token, "log") == 0 ||
           strcmp(token, "raiz") == 0;
}

// Aplica operador binário
float aplicarOperador(float a, float b, char *operador) {
    if (strcmp(operador, "+") == 0) return a + b;
    if (strcmp(operador, "-") == 0) return a - b;
    if (strcmp(operador, "*") == 0) return a * b;
    if (strcmp(operador, "/") == 0) return a / b;
    if (strcmp(operador, "%") == 0) return (int)a % (int)b;
    if (strcmp(operador, "^") == 0) return pow(a, b);
    return 0;
}

// Aplica função matemática (converte graus para radianos)
float aplicarFuncao(float valor, char *funcao) {
    if (strcmp(funcao, "sen") == 0) return sin(valor * PI / 180.0);
    if (strcmp(funcao, "cos") == 0) return cos(valor * PI / 180.0);
    if (strcmp(funcao, "tg") == 0) return tan(valor * PI / 180.0);
    if (strcmp(funcao, "log") == 0) return log10(valor);
    if (strcmp(funcao, "raiz") == 0) return sqrt(valor);
    return 0;
}

char *getFormaInFixa(char *Str) {
    PilhaStrings pilha;
    initString(&pilha);
    
    // Copiar string para não modificar a original
    char expressao[512];
    strcpy(expressao, Str);
    
    char *token = strtok(expressao, " ");
    
    while (token != NULL) {
        if (ehNumero(token)) {
            // É número - empilha como string
            empilhaString(&pilha, token);
        }
        else if (ehOperadorBinario(token)) {
            // É operador binário - desempilha 2 operandos
            if (pilha.topo < 1) return NULL; // Erro
            char *b = desempilhaString(&pilha);
            char *a = desempilhaString(&pilha);
            
            // Combina os operandos com o operador
            char combinado[512];
            sprintf(combinado, "(%s%s%s)", a, token, b);
            empilhaString(&pilha, combinado);
        }
        else if (ehFuncaoMatematica(token)) {
            // É função - desempilha 1 operando
            if (pilha.topo < 0) return NULL; // Erro
            char *a = desempilhaString(&pilha);
            
            // Combina operando com função
            char combinado[512];
            sprintf(combinado, "%s(%s)", token, a);
            empilhaString(&pilha, combinado);
        }
        
        token = strtok(NULL, " ");
    }
    
    // Deve haver exatamente uma string na pilha
    if (pilha.topo != 0) return NULL;
    
    // Alocar memória para retornar a string
    char *resultado = desempilhaString(&pilha);
    char *retorno = malloc(strlen(resultado) + 1);
    strcpy(retorno, resultado);
    return retorno;
}

float getValorPosFixa(char *StrPosFixa) {
    PilhaNumeros pilha;
    initNumero(&pilha);
    
    // Copiar string para não modificar a original
    char expressao[512];
    strcpy(expressao, StrPosFixa);
    
    char *token = strtok(expressao, " ");
    
    while (token != NULL) {
        if (ehNumero(token)) {
            // É número - converte e empilha
            empilhaNumero(&pilha, atof(token));
        }
        else if (ehOperadorBinario(token)) {
            // É operador binário - desempilha 2 operandos
            if (pilha.topo < 1) return 0; // Erro
            float b = desempilhaNumero(&pilha);
            float a = desempilhaNumero(&pilha);
            float resultado = aplicarOperador(a, b, token);
            empilhaNumero(&pilha, resultado);
        }
        else if (ehFuncaoMatematica(token)) {
            // É função - desempilha 1 operando
            if (pilha.topo < 0) return 0; // Erro
            float a = desempilhaNumero(&pilha);
            float resultado = aplicarFuncao(a, token);
            empilhaNumero(&pilha, resultado);
        }
        
        token = strtok(NULL, " ");
    }
    
    // Resultado final deve ser o único elemento na pilha
    if (pilha.topo != 0) return 0; // Erro
    return desempilhaNumero(&pilha);
}