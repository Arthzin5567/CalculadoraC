#ifndef EXPRESSAO_H
#define EXPRESSAO_H

typedef struct {
    char posFixa[512];
    char inFixa[512];
    float valor;
} Expressao;

char * getFormaInFixa(char * Str);
float getValorPosFixa(char * StrPosFixa);

#endif