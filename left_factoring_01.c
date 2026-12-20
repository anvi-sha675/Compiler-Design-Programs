#include <stdio.h>
#include <string.h>

#define MAX 100

void leftFactoring(char production[]) {
    char nonTerminal;
    char first[MAX], second[MAX];
    char common[MAX];
    int i = 0;

    production[strcspn(production, "\n")] = '\0';

    char *arrow = strstr(production, "->");
    if (!arrow) {
        printf("Invalid production format!\n");
        return;
    }

    nonTerminal = production[0];

    char rhs[MAX];
    strcpy(rhs, arrow + 2);

    char *token = strtok(rhs, "|");
    if (!token) {
        printf("Invalid RHS format!\n");
        return;
    }
    strcpy(first, token);

    token = strtok(NULL, "|");
    if (!token) {
        printf("No left factoring required in %s\n", production);
        return;
    }
    strcpy(second, token);

    while (first[i] == second[i] && first[i] != '\0') {
        common[i] = first[i];
        i++;
    }
    common[i] = '\0';

    if (strlen(common) == 0) {
        printf("No left factoring required in %s\n", production);
        return;
    }

    char beta1[MAX], beta2[MAX];

    if (first[i] == '\0')
        strcpy(beta1, "NULL");
    else
        strcpy(beta1, first + i);

    if (second[i] == '\0')
        strcpy(beta2, "NULL");
    else
        strcpy(beta2, second + i);

    printf("\nAfter Left Factoring for %c:\n", nonTerminal);
    printf("%c -> %s%c'\n", nonTerminal, common, nonTerminal);
    printf("%c' -> %s | %s\n", nonTerminal, beta1, beta2);
}

int main() {
    int n;
    char production[MAX];

    printf("Enter number of productions: ");
    scanf("%d", &n);
    getchar();

    for (int i = 0; i < n; i++) {
        printf("\nEnter production %d: ", i + 1);
        fgets(production, sizeof(production), stdin);
        leftFactoring(production);
    }

    return 0;
}
