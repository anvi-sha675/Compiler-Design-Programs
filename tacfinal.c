#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX 50

char stack[MAX];
int top = -1;

// Push
void push(char ch) {
    stack[++top] = ch;
}

// Pop
char pop() {
    return stack[top--];
}

// Priority
int priority(char ch) {

    if (ch == '*' || ch == '/')
        return 2;

    if (ch == '+' || ch == '-')
        return 1;

    return 0;
}

// Infix to Postfix
void infixToPostfix(char infix[], char postfix[]) {

    int j = 0;

    for (int i = 0; infix[i] != '\0'; i++) {

        char ch = infix[i];

        // Operand
        if (isalnum(ch)) {
            postfix[j++] = ch;
        }

        // (
        else if (ch == '(') {
            push(ch);
        }

        // )
        else if (ch == ')') {

            while (stack[top] != '(') {
                postfix[j++] = pop();
            }

            pop();
        }

        // Operator
        else {

            while (top != -1 &&
                   priority(stack[top]) >= priority(ch)) {

                postfix[j++] = pop();
            }

            push(ch);
        }
    }

    // Remaining operators
    while (top != -1) {
        postfix[j++] = pop();
    }

    postfix[j] = '\0';
}

// Generate TAC
void TAC(char postfix[]) {

    char temp[50][10];
    int t = -1;
    int count = 1;

    for (int i = 0; postfix[i] != '\0'; i++) {

        char ch = postfix[i];

        // Operand
        if (isalnum(ch)) {

            temp[++t][0] = ch;
            temp[t][1] = '\0';
        }

        // Operator
        else {

            char op2[10], op1[10];

            strcpy(op2, temp[t--]);
            strcpy(op1, temp[t--]);

            char res[10];

            sprintf(res, "t%d", count++);

            printf("%s = %s %c %s\n",
                   res, op1, ch, op2);

            strcpy(temp[++t], res);
        }
    }
}

int main() {

    char infix[MAX], postfix[MAX];

    printf("Enter expression: ");
    scanf("%s", infix);

    infixToPostfix(infix, postfix);

    printf("\nPostfix Expression: %s\n\n", postfix);

    printf("Three Address Code:\n");

    TAC(postfix);

    return 0;
}