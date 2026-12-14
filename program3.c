
#include <stdio.h>
#define MAX 20

int stack[MAX], top = -1;

void push(int x)
{
    if (top == MAX - 1)
        printf("Stack Overflow!\n");
    else {
        stack[++top] = x;
        printf("Pushed: %d\n", x);
    }
}

void pop(void)
{
    if (top == -1)
        printf("Stack Underflow!\n");
    else
        printf("Popped: %d\n", stack[top--]);
}

void display(void)
{
    int i;
    if (top == -1)
        printf("Stack is empty.\n");
    else {
        printf("Stack (top to bottom), %d/%d elements:\n",
               top + 1, MAX);
        for (i = top; i >= 0; i--)
            printf("%d ", stack[i]);
        printf("\n");
    }
}

int main(void)
{
    int choice, x;
    for (;;) {
        printf("\n1.Push  2.Pop  3.Display  4.Exit\nChoice: ");
        if (scanf("%d", &choice) != 1)
            return 1;

        switch (choice) {
            case 1:
                printf("Enter an integer: ");
                if (scanf("%d", &x) != 1)
                    return 1;
                push(x);
                break;
            case 2:
                pop();
                break;
            case 3:
                display();
                break;
            case 4:
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
}
