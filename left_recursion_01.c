#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PROD 100
#define MAX_PARTS 20
#define MAX_LEN 50

void removeLeftRecursion(char production[]) {
    char nonTerminal;
    char alpha[MAX_PARTS][MAX_LEN];
    char beta[MAX_PARTS][MAX_LEN];
    int alphaCount = 0, betaCount = 0;

    production[strcspn(production, "\n")] = '\0';

    char *arrow = strstr(production, "->");
    if (!arrow) {
        printf("Invalid production format.\n");
        return;
    }

    nonTerminal = production[0];
    char *rhs = arrow + 2;
    char temp[MAX_LEN];
    int k = 0;

    for (int i = 0;; i++) {
        if (rhs[i] == '|' || rhs[i] == '\0') {
            temp[k] = '\0';
            if (temp[0] == nonTerminal)
                strcpy(alpha[alphaCount++], temp + 1);
            else
                strcpy(beta[betaCount++], temp);

            k = 0;
            if (rhs[i] == '\0')
                break;
        } 
        else if (!isspace(rhs[i])) {
            temp[k++] = rhs[i];
        }
    }

    if (alphaCount == 0) {
        printf("\nNo left recursion in %s\n", production);
        return;
    }
    printf("\nAfter removing left recursion for %c:\n", nonTerminal);
    printf("%c -> ", nonTerminal);
    for (int i = 0; i < betaCount; i++) {
        printf("%s%c'", beta[i], nonTerminal);
        if (i != betaCount - 1)
            printf(" | ");
    }

    printf("\n%c' -> ", nonTerminal);
    for (int i = 0; i < alphaCount; i++) {
        printf("%s%c'", alpha[i], nonTerminal);
        if (i != alphaCount - 1)
            printf(" | ");
    }
    printf(" | NULL\n");
}

int main() {
    int n;
    char production[MAX_PROD];

    printf("Enter number of production rules: ");
    scanf("%d", &n);
    getchar();

    for (int i = 0; i < n; i++) {
        printf("\nEnter production %d: ", i + 1);
        fgets(production, sizeof(production), stdin);
        removeLeftRecursion(production);
    }
    return 0;
}
