#include <stdio.h>
#include <string.h>

#define MAX 20

char prod[MAX][20];
int n;

int checkLR0() {

    for(int i = 0; i < n; i++) {

        char lhs1 = prod[i][0];
        char rhs1[20];

        strcpy(rhs1, prod[i] + 3);

        for(int j = i + 1; j < n; j++) {

            char lhs2 = prod[j][0];
            char rhs2[20];

            strcpy(rhs2, prod[j] + 3);

            // Same LHS may create conflict
            if(lhs1 == lhs2) {

                // Left recursion check
                if(rhs1[0] == lhs1 || rhs2[0] == lhs2)
                    return 0;
            }
        }
    }

    return 1;
}

int main() {

    printf("Enter number of productions: ");
    scanf("%d", &n);

    printf("Enter productions:\n");

    for(int i = 0; i < n; i++) {
        scanf("%s", prod[i]);
    }

    if(checkLR0())
        printf("\nGrammar is LR(0)\n");
    else
        printf("\nGrammar is NOT LR(0)\n");

    return 0;
}