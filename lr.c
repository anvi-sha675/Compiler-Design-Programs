#include <stdio.h>
#include <string.h>

int main() {
    char production[100];
    char nonTerminal;
    char alpha[10][50];
    char beta[10][50];
    int alphaCount = 0, betaCount = 0;

    printf("Enter the production rule: ");
    scanf("%s", production);
    nonTerminal = production[0];
    int i = 3;
    char temp[50];
    int k = 0;

    while(1){
        if (production[i] == '|' || production[i] == '\0') {
            temp[k] = '\0';
            if (temp[0] == nonTerminal) {
                strcpy(alpha[alphaCount], temp + 1);
                alphaCount++;
            } else {
                strcpy(beta[betaCount], temp);
                betaCount++;
            }
            k = 0;
            if (production[i] == '\0')
                break;
        } else {
            temp[k++] = production[i];
        }
        i++;
    }
    if (alphaCount == 0) {
        printf("\nNo left recursion found in the given production Rule.\n");
        return 0;
    }
    printf("\nGiven Production:\n");
    printf("%s\n", production);
    printf("\nProduction after removing left recursion:\n");
    printf("%c -> ", nonTerminal);
    for (i = 0; i < betaCount; i++) {
        printf("%s%c'", beta[i], nonTerminal);
        if (i != betaCount - 1)
            printf("|");
    }
    printf("\n%c' -> ", nonTerminal);
    for (i = 0; i < alphaCount; i++) {
        printf("%s%c'", alpha[i], nonTerminal);
        if (i != alphaCount - 1)
            printf("|");
    }
    printf("| NULL\n");
    return 0;
}
