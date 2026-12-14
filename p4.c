
#include <stdio.h>
#define MAX 5

int queue[MAX], front = 0, rear = 0, count = 0;

void addJob(int id)
{
    if (count == MAX)
        printf("Queue Overflow!\n");
    else {
        queue[rear] = id;
        rear = (rear + 1) % MAX;
        count++;
        printf("Added job: %d\n", id);
    }
}

void processJob(void)
{
    if (count == 0)
        printf("Queue Underflow!\n");
    else {
        printf("Processed job: %d\n", queue[front]);
        front = (front + 1) % MAX;
        count--;
    }
}

void display(void)
{
    printf("Print jobs waiting: %d\n", count);
}

int main(void)
{
    int choice, id;

    for (;;) {
        printf("\n1.Add job  2.Process job  3.Waiting count  4.Exit\nChoice: ");

        if (scanf("%d", &choice) != 1)
            return 1;

        switch (choice) {
            case 1:
                printf("Enter job ID: ");
                if (scanf("%d", &id) != 1)
                    return 1;
                addJob(id);
                break;

            case 2:
                processJob();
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
