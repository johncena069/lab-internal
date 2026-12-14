
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 11

typedef struct part {
    char partNo[15];
    char name[20];
    char modelNo[15];
    char desc[40];
    struct part *nextP, *nextM;
} Part;

Part *byPart[SIZE], *byModel[SIZE];

int hash(char *key)
{
    unsigned int h = 0;

    while (*key != '\0') {
        h = (h * 31 + (unsigned char)*key) % SIZE;
        key++;
    }

    return h;
}

Part *findByPart(char *partNo)
{
    Part *p = byPart[hash(partNo)];

    while (p != NULL && strcmp(p->partNo, partNo) != 0)
        p = p->nextP;

    return p;
}

Part *findByModel(char *modelNo)
{
    Part *p = byModel[hash(modelNo)];

    while (p != NULL && strcmp(p->modelNo, modelNo) != 0)
        p = p->nextM;

    return p;
}

void addPart(void)
{
    Part *p = (Part *)malloc(sizeof(Part));
    int h;

    if (p == NULL) {
        printf("Memory not available.\n");
        return;
    }

    printf("Enter Part Number: ");
    scanf("%14s", p->partNo);

    printf("Enter Part Name: ");
    scanf(" %19[^\n]", p->name);

    printf("Enter Model Number: ");
    scanf("%14s", p->modelNo);

    printf("Enter Description: ");
    scanf(" %39[^\n]", p->desc);

    if (findByPart(p->partNo) != NULL || findByModel(p->modelNo) != NULL) {
        printf("Part Number or Model Number already exists.\n");
        free(p);
        return;
    }

    h = hash(p->partNo);
    p->nextP = byPart[h];
    byPart[h] = p;

    h = hash(p->modelNo);
    p->nextM = byModel[h];
    byModel[h] = p;

    printf("Part %s added.\n", p->partNo);
}

Part *askAndFind(void)
{
    int ch = 0;
    char key[15];
    Part *p;

    printf("Enter 1 for Part Number, 2 for Model Number: ");
    scanf("%d", &ch);

    if (ch != 1 && ch != 2) {
        printf("Invalid option.\n");
        return NULL;
    }

    printf("Enter key: ");
    scanf("%14s", key);

    if (ch == 1)
        p = findByPart(key);
    else
        p = findByModel(key);

    if (p == NULL)
        printf("Part not found.\n");

    return p;
}

void removePart(void)
{
    Part *p = askAndFind(), *t, *prev;
    int h;

    if (p == NULL)
        return;

    h = hash(p->partNo);

    t = byPart[h];
    prev = NULL;

    while (t != p) {
        prev = t;
        t = t->nextP;
    }

    if (prev == NULL)
        byPart[h] = p->nextP;
    else
        prev->nextP = p->nextP;

    h = hash(p->modelNo);

    t = byModel[h];
    prev = NULL;

    while (t != p) {
        prev = t;
        t = t->nextM;
    }

    if (prev == NULL)
        byModel[h] = p->nextM;
    else
        prev->nextM = p->nextM;

    printf("Part %s removed.\n", p->partNo);

    free(p);
}

void searchPart(void)
{
    Part *p = askAndFind();

    if (p != NULL) {
        printf("Part Number : %s\n", p->partNo);
        printf("Part Name : %s\n", p->name);
        printf("Model Number: %s\n", p->modelNo);
        printf("Description : %s\n", p->desc);
    }
}

void displayAll(void)
{
    int i, count = 0;
    Part *p;

    for (i = 0; i < SIZE; i++)
        for (p = byPart[i]; p != NULL; p = p->nextP) {
            if (count == 0)
                printf("Bucket Part No Name Model No Description\n");

            printf("%-6d %-10s %-12s %-10s %s\n",
                   i, p->partNo, p->name, p->modelNo, p->desc);

            count++;
        }

    if (count == 0)
        printf("Repository is empty.\n");
}

int main(void)
{
    int choice, i;
    Part *p;

    for (i = 0; i < SIZE; i++) {
        byPart[i] = NULL;
        byModel[i] = NULL;
    }

    for (;;) {
        printf("\n1.Add Part\n2.Remove Part\n3.Search Part"
               "\n4.Display All\n5.Exit\nChoice: ");

        if (scanf("%d", &choice) != 1 || choice == 5)
            break;

        switch (choice) {
            case 1:
                addPart();
                break;

            case 2:
                removePart();
                break;

            case 3:
                searchPart();
                break;

            case 4:
                displayAll();
                break;

            default:
                printf("Invalid choice!\n");
        }
    }

    for (i = 0; i < SIZE; i++)
        while (byPart[i] != NULL) {
            p = byPart[i];
            byPart[i] = p->nextP;
            free(p);
        }

    return 0;
}
