#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 20

typedef struct {
    char result[16], op1[16], op[4], op2[16];
    int is_copy, active;
} TAC;

/* Parse a line into TAC structure */
void parse(char *line, TAC *t) {
    t->active = 1;
    t->is_copy = 0;

    memset(t->result, 0, sizeof(t->result));
    memset(t->op1, 0, sizeof(t->op1));
    memset(t->op, 0, sizeof(t->op));
    memset(t->op2, 0, sizeof(t->op2));

    char *eq = strchr(line, '=');
    if (!eq) return;

    int llen = eq - line;
    strncpy(t->result, line, llen);
    t->result[llen] = '\0';

    // trim spaces
    while(strlen(t->result) > 0 && t->result[strlen(t->result)-1] == ' ')
        t->result[strlen(t->result)-1] = '\0';

    char rhs[64];
    strcpy(rhs, eq + 1);

    char *p = rhs;
    while(*p == ' ') p++;

    char *ops = NULL;
    char opc = 0;

    for (char *c = p; *c; c++) {
        if (*c=='+' || *c=='-' || *c=='*' || *c=='/') {
            if (c == p) continue;
            ops = c;
            opc = *c;
            break;
        }
    }

    if (ops) {
        int l = ops - p;
        strncpy(t->op1, p, l);
        t->op1[l] = '\0';

        while(strlen(t->op1) > 0 && t->op1[strlen(t->op1)-1] == ' ')
            t->op1[strlen(t->op1)-1] = '\0';

        t->op[0] = opc;
        t->op[1] = '\0';

        char *r = ops + 1;
        while(*r == ' ') r++;

        strncpy(t->op2, r, 15);
        t->op2[15] = '\0';

        while(strlen(t->op2) > 0 &&
             (t->op2[strlen(t->op2)-1] == ' ' || t->op2[strlen(t->op2)-1] == '\n'))
            t->op2[strlen(t->op2)-1] = '\0';

        t->is_copy = 0;
    } else {
        strncpy(t->op1, p, 15);
        t->op1[15] = '\0';

        while(strlen(t->op1) > 0 &&
             (t->op1[strlen(t->op1)-1] == ' ' || t->op1[strlen(t->op1)-1] == '\n'))
            t->op1[strlen(t->op1)-1] = '\0';

        t->is_copy = 1;
    }
}

/* Check if variable is used later */
int isUsedLater(TAC *c, int n, char *var, int index) {
    for (int i = index + 1; i < n; i++) {
        if (!c[i].active) continue;

        if (strcmp(c[i].op1, var) == 0)
            return 1;

        if (!c[i].is_copy && strcmp(c[i].op2, var) == 0)
            return 1;
    }
    return 0;
}

/* Optimization function */
void optimize(TAC *c, int n) {

    // STEP 1: Copy Propagation (safe)
    for (int i = 0; i < n; i++) {
        if (!c[i].active || !c[i].is_copy) continue;

        for (int j = i - 1; j >= 0; j--) {
            if (!c[j].active) continue;

            if (strcmp(c[j].result, c[i].op1) == 0 && !c[j].is_copy) {

                strcpy(c[i].op1, c[j].op1);
                strcpy(c[i].op,  c[j].op);
                strcpy(c[i].op2, c[j].op2);

                c[i].is_copy = 0;
                break;
            }
        }
    }

    // STEP 2: Dead Code Elimination
    for (int i = 0; i < n; i++) {
        if (!c[i].active) continue;

        if (c[i].result[0] == 't') {
            if (!isUsedLater(c, n, c[i].result, i)) {
                c[i].active = 0;
            }
        }
    }
}

int main() {
    TAC code[MAX];
    int n = 0;
    char line[64];

    printf("ip:\n");

    while (fgets(line, sizeof(line), stdin)) {
        line[strcspn(line, "\n")] = 0;

        if (strlen(line) == 0) break;

        parse(line, &code[n++]);
    }

    optimize(code, n);

    printf("op:\n");

    for (int i = 0; i < n; i++) {
        if (!code[i].active) continue;

        if (code[i].is_copy)
            printf("%s=%s\n", code[i].result, code[i].op1);
        else
            printf("%s=%s%s%s\n", code[i].result,
                                  code[i].op1,
                                  code[i].op,
                                  code[i].op2);
    }

    return 0;
}