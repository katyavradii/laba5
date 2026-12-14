/*
 * Лабораторна робота №5 (двовимірні динамічні масиви, варіант 3)
 * Виконала: Врадій Катерина, група РБ-61
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#endif

int read_int(const char *msg, int lo, int hi) {
    int v;
    do {
        printf("%s [%d..%d]: ", msg, lo, hi);
        scanf("%d", &v);
    } while (v < lo || v > hi);
    return v;
}

void free_matrix(int **m, int rows) {
    int i;
    if (!m) return;
    for (i = 0; i < rows; i++) free(m[i]);
    free(m);
}

int **create_matrix(int rows, int cols) {
    int i, **m = (int **)malloc(rows * sizeof(int *));
    if (!m) return NULL;
    for (i = 0; i < rows; i++) {
        m[i] = (int *)malloc(cols * sizeof(int));
        if (!m[i]) { free_matrix(m, i); return NULL; }
    }
    return m;
}

void print_matrix(int **m, int rows, int cols) {
    int i, j;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) printf("%5d", m[i][j]);
        printf("\n");
    }
}

void fill_matrix(int **m, int rows, int cols, int mode, char name) {
    int i, j;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            if (mode == 1) { printf("%c[%d][%d] = ", name, i, j); scanf("%d", &m[i][j]); }
            else if (mode == 2) m[i][j] = rand() % 21 - 10;
            else m[i][j] = i + j;
        }
    }
}

/* Варіант 3 (непарний): екстремуми вище головної діагоналі (i < j) */
void max_min(int **a, int n, int *max_all, int *max_abv, int *min_abv) {
    int i, j, first = 1;
    *max_all = a[0][0]; *max_abv = 0; *min_abv = 0;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (a[i][j] > *max_all) *max_all = a[i][j];
            if (i < j) {
                if (first) { *max_abv = *min_abv = a[i][j]; first = 0; }
                else {
                    if (a[i][j] > *max_abv) *max_abv = a[i][j];
                    if (a[i][j] < *min_abv) *min_abv = a[i][j];
                }
            }
        }
    }
}

int **transpose_b(int **b, int nb, int mb) {
    int i, j, **t = create_matrix(mb, nb);
    if (!t) return NULL;
    for (i = 0; i < nb; i++)
        for (j = 0; j < mb; j++) t[j][i] = b[i][j];
    return t;
}

int **mult_a_b(int **a, int na, int **b, int nb, int mb) {
    int i, j, k, **c;
    if (na != nb || !(c = create_matrix(na, mb))) return NULL;
    for (i = 0; i < na; i++)
        for (j = 0; j < mb; j++) {
            c[i][j] = 0;
            for (k = 0; k < na; k++) c[i][j] += a[i][k] * b[k][j];
        }
    return c;
}

void sort_row(int *row, int n) {
    int i, j, tmp;
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - 1 - i; j++)
            if (row[j] > row[j + 1]) { tmp = row[j]; row[j] = row[j + 1]; row[j + 1] = tmp; }
}

void sort_all(int **a, int n) {
    int i, j, tmp, total = n * n;
    for (i = 0; i < total - 1; i++)
        for (j = 0; j < total - 1 - i; j++)
            if (a[j / n][j % n] > a[(j + 1) / n][(j + 1) % n]) {
                tmp = a[j / n][j % n];
                a[j / n][j % n] = a[(j + 1) / n][(j + 1) % n];
                a[(j + 1) / n][(j + 1) % n] = tmp;
            }
}

void print_sums(int **a, int na, int **b, int nb, int mb) {
    int i, j, sum;
    printf("Суми рядків A:\n");
    for (i = 0; i < na; i++) {
        for (sum = 0, j = 0; j < na; j++) sum += a[i][j];
        printf("Рядок %d: %d\n", i, sum);
    }
    printf("Суми стовпців B:\n");
    for (j = 0; j < mb; j++) {
        for (sum = 0, i = 0; i < nb; i++) sum += b[i][j];
        printf("Стовпець %d: %d\n", j, sum);
    }
}

int main(void) {
    int na = 3, nb, mb, mode, choice, cont = 1;
    int **a, **b;
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    srand((unsigned)time(NULL));
    printf("Лабораторна робота №5 (варіант 3). Матриця A: %dx%d\n", na, na);
    nb = read_int("Рядків матриці B (для A*B потрібно 3)", 1, 100);
    mb = read_int("Стовпців матриці B", 1, 100);

    a = create_matrix(na, na);
    b = create_matrix(nb, mb);
    if (!a || !b) { free_matrix(a, na); free_matrix(b, nb); return 1; }

    mode = read_int("Заповнення (1 — клавіатура, 2 — випадкові -10..10, 3 — i+j)", 1, 3);
    fill_matrix(a, na, na, mode, 'A');
    fill_matrix(b, nb, mb, mode, 'B');
    printf("\nПочаткова A:\n"); print_matrix(a, na, na);
    printf("Початкова B:\n"); print_matrix(b, nb, mb);

    while (cont == 1) {
        printf("\n1-Макс/мін A  2-Трансп. B  3-A*B  4-Сорт. A  5-Суми  0-Вихід\n");
        choice = read_int("Вибір", 0, 5);
        if (choice == 0) break;
        if (choice != 2) { printf("\nМатриця A:\n"); print_matrix(a, na, na); }
        if (choice == 2 || choice == 3 || choice == 5) { printf("Матриця B:\n"); print_matrix(b, nb, mb); }

        if (choice == 1) {
            int max_all, max_abv, min_abv;
            max_min(a, na, &max_all, &max_abv, &min_abv);
            printf("Макс A = %d | Макс вище діаг. = %d | Мін вище діаг. = %d\n", max_all, max_abv, min_abv);
        } else if (choice == 2) {
            int **t = transpose_b(b, nb, mb);
            if (t) { printf("Транспонована B:\n"); print_matrix(t, mb, nb); free_matrix(t, mb); }
        } else if (choice == 3) {
            int **c = mult_a_b(a, na, b, nb, mb);
            if (!c) printf("Добуток неможливий: na != nb.\n");
            else { printf("Результат A * B:\n"); print_matrix(c, na, mb); free_matrix(c, na); }
        } else if (choice == 4) {
            if (read_int("1 — уся A, 2 — рядок A", 1, 2) == 1) sort_all(a, na);
            else sort_row(a[read_int("Номер рядка", 0, na - 1)], na);
            printf("A після сортування:\n"); print_matrix(a, na, na);
        } else if (choice == 5) {
            print_sums(a, na, b, nb, mb);
        }
        cont = read_int("Продовжити? (1 — так, 0 — ні)", 0, 1);
    }

    free_matrix(a, na);
    free_matrix(b, nb);
    return 0;
}
