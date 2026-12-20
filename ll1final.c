#include <stdio.h>
#include <string.h>

#define MAX 20

char productions[MAX][MAX];
int n;

int checkLL1() {
    for (int i = 0; i < n; i++) {

        // RHS part after ->
        char rhs[MAX];
        strcpy(rhs, productions[i] + 3);

        char firstSymbols[MAX];
        int k = 0;

        // Split alternatives using /
        char *token = strtok(rhs, "/");

        while (token != NULL) {

            char first = token[0];

            // Check duplicate FIRST symbols
            for (int j = 0; j < k; j++) {
                if (firstSymbols[j] == first) {
                    return 0;   // Not LL(1)
                }
            }

            firstSymbols[k++] = first;

            token = strtok(NULL, "/");
        }
    }

    return 1;   // LL(1)
}

int main() {

    printf("Enter number of productions: ");
    scanf("%d", &n);

    printf("Enter productions (Example: A->aA/b):\n");

    for (int i = 0; i < n; i++) {
        scanf("%s", productions[i]);
    }

    if (checkLL1())
        printf("\nGrammar ACCEPTS LL(1)\n");
    else
        printf("\nGrammar DOES NOT ACCEPT LL(1)\n");

    return 0;
}