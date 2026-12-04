#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

#define SORT_N 7000 //длина массива для 2ого задания

// ================= ЗАДАНИЕ 1: МАТРИЦЫ =================

int** create_matrix(int n) {
    int** m = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        m[i] = (int*)malloc(n * sizeof(int));
    }
    return m;
}

void free_matrix(int** m, int n) {
    for (int i = 0; i < n; i++) {
        free(m[i]);
    }
    free(m);
}

void run_task1(void) {
    int sizes[] = { 100, 200, 400, 1000, 2000, 4000, 10000 };
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);

    printf("\n--- Задание 1: Умножение матриц ---\n");
    printf("%-10s | %-20s | %-20s\n", "Размер N", "Умножение (сек)", "Вся программа (сек)");
    printf("--------------------------------------------------------\n");

    for (int s = 0; s < num_sizes; s++) {
        int n = sizes[s];
        clock_t start_all, end_all, start_mul, end_mul;

        start_all = clock();

        int** a = create_matrix(n);
        int** b = create_matrix(n);
        int** c = create_matrix(n);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                a[i][j] = rand() % 100 + 1;
                b[i][j] = rand() % 100 + 1;
            }
        }

        start_mul = clock();
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                int elem_c = 0;
                for (int r = 0; r < n; r++) {
                    elem_c += a[i][r] * b[r][j];
                }
                c[i][j] = elem_c;
            }
        }
        end_mul = clock();

        free_matrix(a, n);
        free_matrix(b, n);
        free_matrix(c, n);

        end_all = clock();

        double time_mul = (double)(end_mul - start_mul) / CLOCKS_PER_SEC;
        double time_all = (double)(end_all - start_all) / CLOCKS_PER_SEC;

        printf("%-10d | %-20.4f | %-20.4f\n", n, time_mul, time_all);
    }
}

// ================= ЗАДАНИЕ 2: СОРТИРОВКИ =================

void shell(int* items, int count) {
    int i, j, gap, k;
    int x, a[5];
    a[0] = 9; a[1] = 5; a[2] = 3; a[3] = 2; a[4] = 1;

    for (k = 0; k < 5; k++) {
        gap = a[k];
        for (i = gap; i < count; ++i) {
            x = items[i];
            for (j = i - gap; (j >= 0) && (x < items[j]); j = j - gap) {
                items[j + gap] = items[j];
            }
            items[j + gap] = x;
        }
    }
}

void qs(int* items, int left, int right) {
    int i, j;
    int x, y;
    i = left;
    j = right;
    x = items[(left + right) / 2];

    do {
        while ((items[i] < x) && (i < right)) i++;
        while ((x < items[j]) && (j > left)) j--;
        if (i <= j) {
            y = items[i];
            items[i] = items[j];
            items[j] = y;
            i++;
            j--;
        }
    } while (i <= j);

    if (left < j) qs(items, left, j);
    if (i < right) qs(items, i, right);
}

int cmp(const void* a, const void* b) {
    int x = *(const int*)a;
    int y = *(const int*)b;
    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}

void copy_array(int* src, int* dst, int n) {
    for (int i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

void fill_random(int* arr, int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 10000;
    }
}

void fill_asc(int* arr, int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = i;
    }
}

void fill_desc(int* arr, int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = n - i;
    }
}

void fill_half(int* arr, int n) {
    int half = n / 2;
    for (int i = 0; i < half; i++) {
        arr[i] = i;
    }
    for (int i = half; i < n; i++) {
        arr[i] = n - i;
    }
}

void test_sorts(const char* name, int* orig, int* temp, int n) {
    clock_t start, end;
    double t_shell, t_qs, t_qsort;

    copy_array(orig, temp, n);
    start = clock();
    shell(temp, n);
    end = clock();
    t_shell = (double)(end - start) / CLOCKS_PER_SEC;

    copy_array(orig, temp, n);
    start = clock();
    qs(temp, 0, n - 1);
    end = clock();
    t_qs = (double)(end - start) / CLOCKS_PER_SEC;

    copy_array(orig, temp, n);
    start = clock();
    qsort(temp, n, sizeof(int), cmp);
    end = clock();
    t_qsort = (double)(end - start) / CLOCKS_PER_SEC;

    printf("%-22s | %-12.4f | %-12.4f | %-12.4f\n", name, t_shell, t_qs, t_qsort);
}

void run_task2(void) {
    int* orig = (int*)malloc(SORT_N * sizeof(int));
    int* temp = (int*)malloc(SORT_N * sizeof(int));

    printf("\n--- Задание 2: Сортировки (N = %d, время в сек) ---\n", SORT_N);
    printf("%-22s | %-12s | %-12s | %-12s\n", "Тип набора", "Shell", "qs", "qsort");
    printf("------------------------------------------------------------------\n");

    fill_random(orig, SORT_N);
    test_sorts("Случайный", orig, temp, SORT_N);

    fill_asc(orig, SORT_N);
    test_sorts("Возрастающий", orig, temp, SORT_N);

    fill_desc(orig, SORT_N);
    test_sorts("Убывающий", orig, temp, SORT_N);

    fill_half(orig, SORT_N);
    test_sorts("Возр. + Убыв.", orig, temp, SORT_N);

    free(orig);
    free(temp);
}

// ================= ГЛАВНАЯ ФУНКЦИЯ =================

int main(void) {
    setlocale(LC_ALL, "Russian");
    srand((unsigned int)time(NULL));

    int choice;
    do {
        printf("\nВыберите задание:\n");
        printf("1 - Задание 1 (умножение матриц)\n");
        printf("2 - Задание 2 (сравнение сортировок)\n");
        printf("0 - Выход\n");
        printf("> ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            run_task1();
            break;
        case 2:
            run_task2();
            break;
        case 0:
            printf("Выход из программы.\n");
            break;
        default:
            printf("Неверный пункт меню.\n");
        }
    } while (choice != 0);

    return 0;
}