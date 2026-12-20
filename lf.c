#include <stdio.h>
#include <string.h>

int main() {
    char nonTerminal;
    char first[50], second[50];
    char common[50], beta1[50], beta2[50];
    int i = 0, j = 0;

    printf("Enter non-terminal: ");
    scanf(" %c", &nonTerminal);

    printf("Enter first production: ");
    scanf("%s", first);

    printf("Enter second production: ");
    scanf("%s", second);

    while(first[i] == second[i] && first[i] != '\0') {
        common[i] = first[i];
        i++;
    }
    common[i] = '\0';

    j = 0;
    while(first[i] != '\0') {
        beta1[j++] = first[i++];
    }
    beta1[j] = '\0';

    i = strlen(common);
    j = 0;
    while(second[i] != '\0') {
        beta2[j++] = second[i++];
    }
    beta2[j] = '\0';

    if(strlen(common) == 0) {
        printf("No left factoring needed\n");
    } 
    else {
        printf("\nAfter Left Factoring:\n");
        printf("%c -> %s%c'\n", nonTerminal, common, nonTerminal);
        printf("%c' -> %s | %s\n", nonTerminal, beta1, beta2);
    }

    return 0;
}