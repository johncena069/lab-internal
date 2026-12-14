
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct student {
    char usn[15];
    char name[30];
    int sem;
    char dept[10];
    struct student *next;
} Student;

Student *head = NULL;

Student *readStudent(void)
{
    Student *s = (Student *)malloc(sizeof(Student));

    if (s == NULL) {
        printf("Memory not available.\n");
        exit(1);
    }

    printf("Enter USN: ");
    scanf("%14s", s->usn);

    printf("Enter Name: ");
    scanf("%29s", s->name);

    printf("Enter Semester (1-8): ");

    if (scanf("%d", &s->sem) != 1)
        exit(1);

    while (s->sem < 1 || s->sem > 8) {
        printf("Invalid semester.\nEnter Semester (1-8): ");

        if (scanf("%d", &s->sem) != 1)
            exit(1);
    }

    printf("Enter Department: ");
    scanf("%9s", s->dept);

    s->next = NULL;

    return s;
}

void freeList(void)
{
    Student *temp;

    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

void createList(void)
{
    int n = 0, i;
    Student *s, *last = NULL;

    freeList();

    printf("Enter number of students: ");

    if (scanf("%d", &n) != 1)
        exit(1);

    for (i = 0; i < n; i++) {
        s = readStudent();

        if (head == NULL)
            head = s;
        else
            last->next = s;

        last = s;
    }

    printf("List created with %d students.\n", n > 0 ? n : 0);
}

void printStudent(Student *s)
{
    printf("%-12s %-15s %-4d %s\n",
           s->usn, s->name, s->sem, s->dept);
}

void display(void)
{
    Student *temp = head;

    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }

    printf("USN Name Sem Dept\n");

    while (temp != NULL) {
        printStudent(temp);
        temp = temp->next;
    }
}

void displaySem(void)
{
    int sem, found = 0;
    Student *temp = head;

    printf("Enter semester: ");
    scanf("%d", &sem);

    while (temp != NULL) {
        if (temp->sem == sem) {
            if (found == 0)
                printf("USN Name Sem Dept\n");

            printStudent(temp);
            found = 1;
        }

        temp = temp->next;
    }

    if (found == 0)
        printf("No students in semester %d.\n", sem);
}

void insertAfter(void)
{
    char name[30];
    Student *temp = head, *s;

    printf("Enter name of student to insert after: ");
    scanf("%29s", name);

    while (temp != NULL && strcmp(temp->name, name) != 0)
        temp = temp->next;

    if (temp == NULL) {
        printf("Student %s not found.\n", name);
        return;
    }

    s = readStudent();

    s->next = temp->next;
    temp->next = s;

    printf("Student inserted after %s.\n", name);
}

void deleteStudent(void)
{
    char usn[15];
    Student *temp = head, *prev = NULL;

    printf("Enter USN to delete: ");
    scanf("%14s", usn);

    while (temp != NULL && strcmp(temp->usn, usn) != 0) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Student with USN %s not found.\n", usn);
        return;
    }

    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;

    free(temp);

    printf("Student with USN %s deleted.\n", usn);
}

int main(void)
{
    int choice;

    for (;;) {
        printf("\n1.Create List\n2.View All\n3.Display by Semester"
               "\n4.Insert After Name\n5.Delete by USN\n6.Exit\nChoice: ");

        if (scanf("%d", &choice) != 1 || choice == 6)
            break;

        if (choice >= 3 && choice <= 5 && head == NULL) {
            printf("List is empty.\n");
            continue;
        }

        switch (choice) {
            case 1:
                createList();
                break;

            case 2:
                display();
                break;

            case 3:
                displaySem();
                break;

            case 4:
                insertAfter();
                break;

            case 5:
                deleteStudent();
                break;

            default:
                printf("Invalid choice!\n");
        }
    }

    freeList();

    return 0;
}
