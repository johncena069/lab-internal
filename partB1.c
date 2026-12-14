
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

char stack[MAX];
int top = -1;

void push(char c)
{
    stack[++top] = c;
}

char pop(void)
{
    return stack[top--];
}

int isOperator(char c)
{
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '%' || c == '^';
}

int isOpen(char c)
{
    return c == '(' || c == '{' || c == '[';
}

int isClose(char c)
{
    return c == ')' || c == '}' || c == ']';
}

int isMatch(char open, char close)
{
    return (open == '(' && close == ')') ||
           (open == '{' && close == '}') ||
           (open == '[' && close == ']');
}

int precedence(char c)
{
    if (c == '^') return 3;
    if (c == '*' || c == '/' || c == '%') return 2;
    if (c == '+' || c == '-') return 1;
    return 0;
}

int validate(char exp[])
{
    int i, needOperand = 1;
    char c;

    top = -1;

    for (i = 0; exp[i] != '\0'; i++) {
        c = exp[i];

        if (isalnum(c)) {
            if (!needOperand) return 0;
            needOperand = 0;
        }
        else if (isOperator(c)) {
            if (needOperand) return 0;
            needOperand = 1;
        }
        else if (isOpen(c)) {
            if (!needOperand) return 0;
            push(c);
        }
        else if (isClose(c)) {
            if (needOperand) return 0;
            if (top == -1 || !isMatch(pop(), c))
                return 0;
        }
        else {
            return 0;
        }
    }

    if (needOperand || top != -1)
        return 0;

    return 1;
}

void infixToPostfix(char exp[], char postfix[])
{
    int i, j = 0;
    char c;

    top = -1;

    for (i = 0; exp[i] != '\0'; i++) {
        c = exp[i];

        if (isalnum(c)) {
            postfix[j++] = c;
        }
        else if (isOpen(c)) {
            push(c);
        }
        else if (isClose(c)) {
            while (!isOpen(stack[top]))
                postfix[j++] = pop();

            pop();
        }
        else {
            while (top != -1 && !isOpen(stack[top]) &&
                   (precedence(stack[top]) > precedence(c) ||
                   (precedence(stack[top]) == precedence(c) && c != '^')))
                postfix[j++] = pop();

            push(c);
        }
    }

    while (top != -1)
        postfix[j++] = pop();

    postfix[j] = '\0';
}

int main(void)
{
    char exp[MAX], postfix[MAX];

    printf("Enter infix expression (without spaces): ");
    scanf("%99s", exp);

    if (validate(exp)) {
        infixToPostfix(exp, postfix);
        printf("Valid expression.\n");
        printf("Postfix: %s\n", postfix);
    }
    else {
        printf("Invalid expression.\n");
    }

    return 0;
}
