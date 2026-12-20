#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 50

char productions[MAX][MAX];
char items[MAX][MAX][MAX];
int prod_count = 0;
int state_count = 0;

void addDot(char *prod, char *result) {
    result[0] = prod[0];
    result[1] = '-';
    result[2] = '>';
    result[3] = '.';
    strcpy(result + 4, prod + 3);
}

void moveDot(char *item, char *result) {
    strcpy(result, item);
    char *dot = strchr(result, '.');
    char temp = *(dot + 1);
    *(dot) = temp;
    *(dot + 1) = '.';
}

int existsInState(int state, char *item) {
    for (int i = 0; i < MAX; i++) {
        if (strcmp(items[state][i], item) == 0)
            return 1;
    }
    return 0;
}

void closure(int state) {
    int added;
    do {
        added = 0;
        for (int i = 0; i < MAX && strlen(items[state][i]) > 0; i++) {
            char *dot = strchr(items[state][i], '.');

            if (dot && isupper(*(dot + 1))) {
                char nonTerm = *(dot + 1);

                for (int j = 0; j < prod_count; j++) {
                    if (productions[j][0] == nonTerm) {
                        char newItem[MAX];
                        addDot(productions[j], newItem);

                        if (!existsInState(state, newItem)) {
                            for (int k = 0; k < MAX; k++) {
                                if (strlen(items[state][k]) == 0) {
                                    strcpy(items[state][k], newItem);
                                    added = 1;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
    } while (added);
}

int sameState(int s1, int s2) {
    for (int i = 0; i < MAX; i++) {
        if (strcmp(items[s1][i], items[s2][i]) != 0)
            return 0;
    }
    return 1;
}

int GOTO(int state, char symbol) {
    int newState = state_count;

    for (int i = 0; i < MAX && strlen(items[state][i]) > 0; i++) {
        char *dot = strchr(items[state][i], '.');

        if (dot && *(dot + 1) == symbol) {
            char newItem[MAX];
            moveDot(items[state][i], newItem);

            if (!existsInState(newState, newItem)) {
                strcpy(items[newState][i], newItem);
            }
        }
    }

    closure(newState);

    for (int i = 0; i < state_count; i++) {
        if (sameState(i, newState)) {
            return i;
        }
    }

    state_count++;
    return newState;
}

void getSymbols(int state, char *symbols) {
    int idx = 0;

    for (int i = 0; i < MAX && strlen(items[state][i]) > 0; i++) {
        char *dot = strchr(items[state][i], '.');

        if (dot && *(dot + 1) != '\0') {
            char sym = *(dot + 1);
            int found = 0;

            for (int j = 0; j < idx; j++)
                if (symbols[j] == sym)
                    found = 1;

            if (!found)
                symbols[idx++] = sym;
        }
    }
    symbols[idx] = '\0';
}

int hasConflict(int state) {
    int reduce = 0, shift = 0;

    for (int i = 0; i < MAX && strlen(items[state][i]) > 0; i++) {
        char *dot = strchr(items[state][i], '.');

        if (*(dot + 1) == '\0')
            reduce++;
        else
            shift++;
    }

    if (reduce > 1) return 1;
    if (reduce >= 1 && shift >= 1) return 1;

    return 0;
}

int main() {
    scanf("%d", &prod_count);

    for (int i = 0; i < prod_count; i++) {
        scanf("%s", productions[i]);
    }

    // Augment grammar
    char augmented[MAX] = "Z->";
    strncat(augmented, productions[0], 1);
    strcpy(productions[prod_count++], augmented);

    // Initial state
    addDot(productions[prod_count - 1], items[0][0]);
    closure(0);

    state_count = 1;

    // Build DFA
    for (int i = 0; i < state_count; i++) {
        char symbols[MAX];
        getSymbols(i, symbols);

        for (int j = 0; j < strlen(symbols); j++) {
            GOTO(i, symbols[j]);
        }
    }

    // Check conflicts
    for (int i = 0; i < state_count; i++) {
        if (hasConflict(i)) {
            printf("Grammar is NOT LR(0)\n");
            return 0;
        }
    }

    printf("Grammar is LR(0)\n");
    return 0;
}