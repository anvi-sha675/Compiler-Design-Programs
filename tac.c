#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

char stack[MAX];
int top = -1;

// Stack operations
void push(char c) {
    stack[++top] = c;
}

char pop() {
    return stack[top--];
}

char peek() {
    return stack[top];
}

// Operator precedence
int precedence(char op) {
    if(op == '+' || op == '-') return 1;
    if(op == '*' || op == '/') return 2;
    return 0;
}

// Infix to Postfix
void infixToPostfix(char *infix, char *postfix) {
    int k = 0;

    for(int i = 0; infix[i]; i++) {

        if(isalnum(infix[i])) {
            postfix[k++] = infix[i];
        }
        else if(infix[i] == '(') {
            push(infix[i]);
        }
        else if(infix[i] == ')') {
            while(peek() != '(')
                postfix[k++] = pop();
            pop(); // remove '('
        }
        else {
            while(top != -1 && precedence(peek()) >= precedence(infix[i])) {
                postfix[k++] = pop();
            }
            push(infix[i]);
        }
    }

    while(top != -1)
        postfix[k++] = pop();

    postfix[k] = '\0';
}

// TAC generation from postfix
void generateTAC(char *postfix) {
    char stack[MAX][MAX];
    int top = -1;
    int tempCount = 1;

    for(int i = 0; postfix[i]; i++) {

        if(isalnum(postfix[i])) {
            char operand[2] = {postfix[i], '\0'};
            strcpy(stack[++top], operand);
        }
        else {
            char op2[MAX], op1[MAX];
            strcpy(op2, stack[top--]);
            strcpy(op1, stack[top--]);

            char temp[10];
            sprintf(temp, "t%d", tempCount++);

            printf("%s=%s%c%s\n", temp, op1, postfix[i], op2);

            strcpy(stack[++top], temp);
        }
    }
}

int main() {
    char infix[MAX], postfix[MAX];

    printf("Enter expression: ");
    scanf("%s", infix);

    infixToPostfix(infix, postfix);

    printf("\nPostfix: %s\n\n", postfix);

    generateTAC(postfix);

    return 0;
}