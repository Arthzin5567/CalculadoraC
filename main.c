#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

#include "expressao.h"

int main() {
    printf("Teste do Avaliador de Expressões\n\n");
    
    // Teste
    char *posFixa = "3 4 + 5 *";
    char *infixa = getFormaInFixa(posFixa);
    float valor = getValorPosFixa(posFixa);
    
    printf("Pós-fixa: %s\n", posFixa);
    printf("Infixa:   %s\n", infixa);
    printf("Valor:    %.2f\n", valor);
    
    if (infixa != NULL) {
        free(infixa);
    }
    
    printf("\n--- Outros testes ---\n");
    
    // Restantes dos testes
    char *testes[][2] = {
        {"7 2 * 4 +", "7*2+4"},
        {"8 5 2 4 + * +", "8+5*(2+4)"},
        {"6 2 / 3 + 4 *", "(6 / 2 + 3) * 4 "},
        {"9 5 2 8 * 4 + * +", "9 + (5 * (4 + 8 * 2))"},
        {"2 3 + log 5 /", "log(2+3)/5"},
        {"10 log 3 ^ 2 +", "(log10)^3 + 2"},
        {"45 60 + 30 cos * ", "(45 + 60) * cos(30)"},
        {"0.5 45 sen 2 ^ +", "sen(45) ^2 + 0,5"},
    };
    
    int numTestes = sizeof(testes) / sizeof(testes[0]);
    
    for (int i = 0; i < numTestes; i++) {
        char *infixa_resultado = getFormaInFixa(testes[i][0]);
        float valor_resultado = getValorPosFixa(testes[i][0]);
        
        printf("\nTeste %d:\n", i + 1);
        printf("Pós-fixa: %s\n", testes[i][0]);
        printf("Infixa:   %s (esperado: %s)\n", infixa_resultado, testes[i][1]);
        printf("Valor:    %.2f\n", valor_resultado);
        
        if (infixa_resultado != NULL) {
            free(infixa_resultado);
        }
    }
    
    return 0;
}
