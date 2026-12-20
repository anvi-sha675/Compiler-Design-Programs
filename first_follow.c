#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 20
char productions[MAX][MAX];
char first[26][MAX];
char follow[26][MAX];
int n;

void addToSet(char set[], char c) {
    for (int i = 0; set[i]; i++)
        if (set[i] == c)
            return;
    int len = strlen(set);
    set[len] = c;
    set[len + 1] = '\0';
}

void findFirst(char c);

void firstOfString(char *str, char *result) {
    if (!str[0]) return;
    if (!isupper(str[0])) {
        addToSet(result, str[0]);
        return;
    }
    int index = str[0] - 'A';
    for (int i = 0; first[index][i]; i++) {
        if (first[index][i] != '#')
            addToSet(result, first[index][i]);
    }
    int hasEpsilon = 0;
    for (int i = 0; first[index][i]; i++) {
        if (first[index][i] == '#') {
            hasEpsilon = 1;
            break;
        }
    }
    if (hasEpsilon)
        firstOfString(str + 1, result);
}

void findFirst(char c) {
    int index = c - 'A';
    for (int i = 0; i < n; i++) {
        if (productions[i][0] == c) {
            char rhs[MAX];
            strcpy(rhs, productions[i] + 3);
            char *token = strtok(rhs, "|");
            while (token) {
                if (!isupper(token[0])) {
                    addToSet(first[index], token[0]);
                } else {
                    findFirst(token[0]);
                    int idx = token[0] - 'A';
                    for (int j = 0; first[idx][j]; j++)
                        addToSet(first[index], first[idx][j]);
                }
                token = strtok(NULL, "|");
            }
        }
    }
}

void findFollow(char c) {
    int index = c - 'A';
    if (productions[0][0] == c)
        addToSet(follow[index], '$');
    for (int i = 0; i < n; i++) {
        char lhs = productions[i][0];
        char rhs[MAX];
        strcpy(rhs, productions[i] + 3);
        for (int j = 0; rhs[j]; j++) {
            if (rhs[j] == c) {
                if (rhs[j + 1]) {
                    if (!isupper(rhs[j + 1])) {
                        addToSet(follow[index], rhs[j + 1]);
                    } else {
                        int idx = rhs[j + 1] - 'A';
                        for (int k = 0; first[idx][k]; k++) {
                            if (first[idx][k] != '#')
                                addToSet(follow[index], first[idx][k]);
                        }
                    }
                } else if (lhs != c) {
                    int idx = lhs - 'A';
                    for (int k = 0; follow[idx][k]; k++)
                        addToSet(follow[index], follow[idx][k]);
                }
            }
        }
    }
}

int main() {
    printf("Enter number of productions: ");
    scanf("%d", &n);
    printf("Enter productions (format: S->AB or A->a|#):\n");
    for (int i = 0; i < n; i++) {
        scanf("%s", productions[i]);
    }
    for (int i = 0; i < 26; i++) {
        first[i][0] = '\0';
        follow[i][0] = '\0';
    }
    for (int i = 0; i < n; i++) {
        findFirst(productions[i][0]);
    }
    for (int i = 0; i < n; i++) {
        findFollow(productions[i][0]);
    }
    printf("\nFIRST sets:\n");
    for (int i = 0; i < n; i++) {
        int idx = productions[i][0] - 'A';
        printf("FIRST(%c) = { %s }\n", productions[i][0], first[idx]);
    }
    printf("\nFOLLOW sets:\n");
    for (int i = 0; i < n; i++) {
        int idx = productions[i][0] - 'A';
        printf("FOLLOW(%c) = { %s }\n", productions[i][0], follow[idx]);
    }
    return 0;
}
