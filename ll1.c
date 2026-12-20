#include <stdio.h>
#include <string.h>

#define MAX 20

char productions[MAX][MAX];
int n;

// Get first symbol of a production alternative
char getFirst(char *prod) {
    return prod[0];
}

// Check LL(1)
int checkLL1() {
    for (int i = 0; i < n; i++) {
        char lhs = productions[i][0];

        // Extract RHS (after ->)
        char rhs[MAX];
        strcpy(rhs, productions[i] + 3);

        // Split by '/'
        char *alt1 = strtok(rhs, "/");

        while (alt1 != NULL) {
            char first1 = getFirst(alt1);

            char *alt2 = strtok(NULL, "/");
            char *temp = alt2;

            while (temp != NULL) {
                char first2 = getFirst(temp);

                if (first1 == first2) {
                    return 0; // conflict
                }

                temp = strtok(NULL, "/");
            }

            alt1 = alt2;
        }
    }
    return 1;
}

int main() {
    printf("Enter number of productions: ");
    scanf("%d", &n);

    printf("Enter productions (like A->aA/b):\n");
    for (int i = 0; i < n; i++) {
        scanf("%s", productions[i]);
    }

    if (checkLL1())
        printf("\nGrammar ACCEPTS LL(1)\n");
    else
        printf("\nGrammar DOES NOT ACCEPT LL(1)\n");

    return 0;
}