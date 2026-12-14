
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    int key;
    char info[20];
    struct node *left, *right;
} Node;

Node *root = NULL;

Node *insert(Node *t, int key, char *info)
{
    if (t == NULL) {
        t = (Node *)malloc(sizeof(Node));
        if (t == NULL) {
            printf("Memory not available.\n");
            exit(1);
        }
        t->key = key;
        strcpy(t->info, info);
        t->left = NULL;
        t->right = NULL;
    } else if (key < t->key)
        t->left = insert(t->left, key, info);
    else
        t->right = insert(t->right, key, info);

    return t;
}

Node *search(int key, int *level)
{
    Node *t = root;
    *level = 0;

    while (t != NULL && t->key != key) {
        if (key < t->key)
            t = t->left;
        else
            t = t->right;

        (*level)++;
    }

    return t;
}

void inorder(Node *t)
{
    if (t != NULL) {
        inorder(t->left);
        printf("%-6d %s\n", t->key, t->info);
        inorder(t->right);
    }
}

void preorder(Node *t)
{
    if (t != NULL) {
        printf("%d ", t->key);
        preorder(t->left);
        preorder(t->right);
    }
}

void freeTree(Node *t)
{
    if (t != NULL) {
        freeTree(t->left);
        freeTree(t->right);
        free(t);
    }
}

void insertRecords(void)
{
    int n, i, key, level;
    char info[20];

    printf("Enter number of records: ");
    if (scanf("%d", &n) != 1)
        exit(1);

    for (i = 0; i < n; i++) {
        printf("Enter key and information: ");
        if (scanf("%d %19s", &key, info) != 2)
            exit(1);

        if (search(key, &level) != NULL)
            printf("Key %d already exists. Not inserted.\n", key);
        else {
            root = insert(root, key, info);
            printf("Key %d inserted.\n", key);
        }
    }
}

int main(void)
{
    int choice, key, level;
    Node *t;

    for (;;) {
        printf("\n1.Insert\n2.Display All\n3.Search\n4.Exit\nChoice: ");

        if (scanf("%d", &choice) != 1 || choice == 4)
            break;

        if ((choice == 2 || choice == 3) && root == NULL) {
            printf("Tree is empty.\n");
            continue;
        }

        switch (choice) {
            case 1:
                insertRecords();
                break;

            case 2:
                printf("Key Information (inorder - sorted)\n");
                inorder(root);
                printf("Preorder (hierarchy): ");
                preorder(root);
                printf("\n");
                break;

            case 3:
                printf("Enter key to search: ");
                if (scanf("%d", &key) != 1)
                    break;

                t = search(key, &level);

                if (t == NULL)
                    printf("Key %d not found.\n", key);
                else
                    printf("Key %d found at level %d: %s\n", key, level, t->info);
                break;

            default:
                printf("Invalid choice!\n");
        }
    }

    freeTree(root);
    return 0;
}
