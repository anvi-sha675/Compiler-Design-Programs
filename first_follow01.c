#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX 10

char productions[MAX][MAX];
char first[MAX][MAX];
char follow[MAX][MAX];
int count;

void findFirst(char, int, int);
void findFollow(char c);

int main() {
    int i, j;
    char c;

    printf("Enter number of productions: ");
    scanf("%d", &count);

    printf("Enter productions (Example: A=abc):\n");
    for (i = 0; i < count; i++) {
        scanf("%s", productions[i]);
    }
    printf("\nFIRST sets:\n");
    for (i = 0; i < count; i++) {
        c = productions[i][0];
        printf("FIRST(%c) = { ", c);
        findFirst(c, i, 2);
        printf("}\n");
    }
    printf("\nFOLLOW sets:\n");
    for (i = 0; i < count; i++) {
        c = productions[i][0];
        printf("FOLLOW(%c) = { ", c);
        findFollow(c);
        printf("}\n");
    }

    return 0;
}

void findFirst(char c, int q1, int q2) {
    int j;
    if (!isupper(c)) {
        printf("%c ", c);
        return;
    }
    for (j = 0; j < count; j++) {
        if (productions[j][0] == c) {
            if (productions[j][2] == '#') {
                if (productions[q1][q2] == '\0')
                    printf("# ");
                else
                    findFirst(productions[q1][q2], q1, q2 + 1);
            } else if (!isupper(productions[j][2])) {
                printf("%c ", productions[j][2]);
            } else {
                findFirst(productions[j][2], j, 3);
            }
        }
    }
}

void findFollow(char c) {
    int i, j;
    if (productions[0][0] == c)
        printf("$ ");
    for (i = 0; i < count; i++) {
        for (j = 2; j < strlen(productions[i]); j++) {
            if (productions[i][j] == c) {
                if (productions[i][j + 1] != '\0') {
                    findFirst(productions[i][j + 1], i, j + 2);
                }

                if (productions[i][j + 1] == '\0' && c != productions[i][0]) {
                    findFollow(productions[i][0]);
                }
            }
        }
    }
}
