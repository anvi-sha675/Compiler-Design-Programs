#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 20
#define MAXLEN 50

// ---------------- TREE ----------------
typedef struct Node {
    char symbol[20];
    struct Node *child[20];
    int childCount;
} Node;

Node* createNode(char *sym) {
    Node *n = (Node*)malloc(sizeof(Node));
    strcpy(n->symbol, sym);
    n->childCount = 0;
    return n;
}

void addChild(Node *p, Node *c) {
    p->child[p->childCount++] = c;
}

// ---------------- GRAMMAR ----------------
char lhs[MAX][20];
char rhs[MAX][10][MAXLEN];
int altCount[MAX];
int prodCount;

char input[100];
int pos = 0;

// ---------------- UTIL ----------------
int isUpper(char c) {
    return (c >= 'A' && c <= 'Z');
}

// Extract symbol (handles E')
int getSymbol(char *str, int *i, char *out) {
    int k = 0;

    if (isUpper(str[*i])) {
        out[k++] = str[*i];
        (*i)++;

        // handle '
        if (str[*i] == '\'') {
            out[k++] = '\'';
            (*i)++;
        }
    } else {
        out[k++] = str[*i];
        (*i)++;
    }

    out[k] = '\0';
    return 1;
}

// Find production
int findProd(char *symbol) {
    for (int i = 0; i < prodCount; i++) {
        if (strcmp(lhs[i], symbol) == 0)
            return i;
    }
    return -1;
}

// Match terminal
int match(char *sym) {
    int len = strlen(sym);
    if (strncmp(input + pos, sym, len) == 0) {
        pos += len;
        return 1;
    }
    return 0;
}

// ---------------- PARSER ----------------
Node* parse(char *symbol) {
    int index = findProd(symbol);
    if (index == -1) return NULL;

    for (int i = 0; i < altCount[index]; i++) {

        int savePos = pos;
        Node *root = createNode(symbol);
        int success = 1;

        char *prod = rhs[index][i];
        int j = 0;

        while (prod[j] != '\0') {

            char sym[20];

            if (prod[j] == '#') {
                addChild(root, createNode("EPSILON"));
                j++;
                continue;
            }

            getSymbol(prod, &j, sym);

            if (isUpper(sym[0])) {
                Node *child = parse(sym);
                if (!child) {
                    success = 0;
                    break;
                }
                addChild(root, child);
            } else {
                if (match(sym)) {
                    addChild(root, createNode(sym));
                } else {
                    success = 0;
                    break;
                }
            }
        }

        if (success) return root;

        pos = savePos; // backtrack
    }

    return NULL;
}

// ---------------- PRINT TREE ----------------
void printTree(Node *root, int space) {
    if (!root) return;

    for (int i = 0; i < space; i++) printf(" ");
    printf("%s\n", root->symbol);

    if (root->childCount == 0) return;

    for (int i = 0; i < space; i++) printf(" ");

    if (root->childCount == 1) {
        printf("|\n");
    } else {
        printf("/");
        for (int i = 0; i < root->childCount - 2; i++)
            printf("|");
        printf("\\\n");
    }

    for (int i = 0; i < root->childCount; i++) {
        printTree(root->child[i], space + 3);
    }
}

// ---------------- SPLIT RHS ----------------
void splitRHS(int i, char *prod) {
    char temp[100];
    strcpy(temp, prod);

    char *token = strtok(temp, "|");
    while (token != NULL) {
        strcpy(rhs[i][altCount[i]++], token);
        token = strtok(NULL, "|");
    }
}

// ---------------- MAIN ----------------
int main() {
    printf("Enter number of productions: ");
    scanf("%d", &prodCount);

    printf("Enter productions:\n");

    for (int i = 0; i < prodCount; i++) {
        char temp[100];
        scanf("%s", temp);

        char *arrow = strstr(temp, "->");

        strncpy(lhs[i], temp, arrow - temp);
        lhs[i][arrow - temp] = '\0';

        splitRHS(i, arrow + 2);
    }

    printf("Enter input string: ");
    scanf("%s", input);

    Node *root = parse(lhs[0]);

    if (root && pos == strlen(input)) {
        printf("\nParsing Successful!\n\n");
        printTree(root, 0);
    } else {
        printf("\nParsing Failed!\n");
    }

    return 0;
}