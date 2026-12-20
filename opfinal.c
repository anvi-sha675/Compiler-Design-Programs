#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 20

char prod[MAX][50];

int isNonTerminal(char c) {
    return isupper(c);
}

int checkOPG(int n) {

    for(int i = 0; i < n; i++) {

        char rhs[50];
        strcpy(rhs, strchr(prod[i], '>') + 1);

        int len = strlen(rhs);

        // Check epsilon production
        if(strcmp(rhs, "e") == 0 || strcmp(rhs, "#") == 0)
            return 0;

        // Check adjacent non-terminals
        for(int j = 0; j < len - 1; j++) {

            if(isNonTerminal(rhs[j]) &&
               isNonTerminal(rhs[j + 1])) {

                return 0;
            }
        }
    }

    return 1;
}

int main() {

    int n;

    printf("Enter number of productions: ");
    scanf("%d", &n);

    printf("Enter productions:\n");

    for(int i = 0; i < n; i++) {
        scanf("%s", prod[i]);
    }

    if(checkOPG(n))
        printf("\nGrammar is Operator Precedence Grammar\n");
    else
        printf("\nGrammar is NOT Operator Precedence Grammar\n");

    return 0;
}