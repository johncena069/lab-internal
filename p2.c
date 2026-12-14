
#include <stdio.h>
#include <stdlib.h>

#define MAX_DIM 100
#define MAX_TERMS (MAX_DIM * MAX_DIM)

typedef struct {
    int row, col, value;
} Term;

typedef struct {
    int rows, cols, count;
    Term term[MAX_TERMS];
} SparseMatrix;

void readMatrix(SparseMatrix *s, const char *name)
{
    printf("Enter rows and columns of %s: ", name);

    if (scanf("%d%d", &s->rows, &s->cols) != 2 ||
        s->rows < 1 || s->rows > MAX_DIM ||
        s->cols < 1 || s->cols > MAX_DIM) {
        fprintf(stderr, "Invalid dimensions (use 1..100).\n");
        exit(EXIT_FAILURE);
    }

    s->count = 0;

    printf("Enter %s elements row by row:\n", name);

    for (int i = 0; i < s->rows; i++) {
        for (int j = 0; j < s->cols; j++) {
            int value;

            if (scanf("%d", &value) != 1 ||
                value < -1000000 || value > 1000000) {
                fprintf(stderr, "Invalid value (use -1000000..1000000).\n");
                exit(EXIT_FAILURE);
            }

            if (value != 0)
                s->term[s->count++] = (Term){i, j, value};
        }
    }
}

void display(const SparseMatrix *s, const char *name)
{
    printf("\n%s: %d x %d, %d nonzero entries\n",
           name, s->rows, s->cols, s->count);

    printf("Row\tColumn\tValue\n");

    for (int i = 0; i < s->count; i++)
        printf("%d\t%d\t%d\n", s->term[i].row,
               s->term[i].col, s->term[i].value);

    printf("Matrix form:\n");

    int k = 0;

    for (int i = 0; i < s->rows; i++) {
        for (int j = 0; j < s->cols; j++) {
            int value = 0;

            if (k < s->count && s->term[k].row == i &&
                s->term[k].col == j)
                value = s->term[k++].value;

            printf("%d%c", value, j == s->cols - 1 ? '\n' : '\t');
        }
    }
}

int add(const SparseMatrix *a, const SparseMatrix *b, SparseMatrix *c)
{
    if (a->rows != b->rows || a->cols != b->cols)
        return 0;

    c->rows = a->rows;
    c->cols = a->cols;
    c->count = 0;

    int i = 0, j = 0;

    while (i < a->count && j < b->count) {
        Term x = a->term[i], y = b->term[j];

        int p = x.row * a->cols + x.col;
        int q = y.row * b->cols + y.col;

        if (p < q) {
            c->term[c->count++] = x;
            i++;
        }
        else if (p > q) {
            c->term[c->count++] = y;
            j++;
        }
        else {
            int sum = x.value + y.value;

            if (sum != 0)
                c->term[c->count++] = (Term){x.row, x.col, sum};

            i++;
            j++;
        }
    }

    while (i < a->count)
        c->term[c->count++] = a->term[i++];

    while (j < b->count)
        c->term[c->count++] = b->term[j++];

    return 1;
}

void transpose(const SparseMatrix *a, SparseMatrix *t)
{
    t->rows = a->cols;
    t->cols = a->rows;
    t->count = 0;

    for (int col = 0; col < a->cols; col++) {
        for (int i = 0; i < a->count; i++) {
            if (a->term[i].col == col)
                t->term[t->count++] = (Term){col, a->term[i].row,
                                             a->term[i].value};
        }
    }
}

int main(void)
{
    static SparseMatrix a, b, c, t;

    readMatrix(&a, "A");
    readMatrix(&b, "B");

    display(&a, "A");
    display(&b, "B");

    if (add(&a, &b, &c))
        display(&c, "A + B");
    else
        printf("\nAddition is not possible: dimensions must match.\n");

    transpose(&a, &t);
    display(&t, "Transpose of A");

    transpose(&b, &t);
    display(&t, "Transpose of B");

    return 0;
}
