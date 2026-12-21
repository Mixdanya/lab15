#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

#define MAX_R 20
#define MAX_C 20
#define S7 7

int task1();
int task2();
int dz();
void fill_matrix7(int a[S7][S7]);
void print_matrix7(int a[S7][S7]);
void transpose_matrix7(int src[S7][S7], int dst[S7][S7]);

int main()
{
    setlocale(LC_ALL, "ru_RU.UTF-8");
    srand((unsigned int)time(NULL));
    task1();
    task2();
    dz();
    return 0;
}

int task1()
{
    char a[MAX_R][MAX_C];
    int rows, cols, i, j;
    int r_check, c_check, found = 0, diag_len;
    char diag_val, min_r, max_c;
    printf("\nЗадание 1\n");
    printf("Введите количество строк и столбцов (1..20): ");
    if (scanf("%d %d", &rows, &cols) != 2 || rows < 1 || rows > MAX_R || cols < 1 || cols > MAX_C)
    {
        printf("Неверная размерность.\n");
        return 0;
    }
    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < cols; j++)
        {
            a[i][j] = (char)('A' + (j % 26));
        }
    }
    printf("     ");
    for (j = 0; j < cols; j++)
        printf("%4d", j);
    printf("\n");
    for (i = 0; i < rows; i++)
    {
        printf("%4d:", i);
        for (j = 0; j < cols; j++)
            printf("%4c", a[i][j]);
        printf("\n");
    }
    printf("Элемент в левом нижнем углу a[%d][0] = %c\n", rows - 1, a[rows - 1][0]);

    printf("Введите номер строки для поиска минимума (0..%d): ", rows - 1);
    if (scanf("%d", &r_check) != 1 || r_check < 0 || r_check >= rows) return 0;
    min_r = a[r_check][0];
    for (j = 1; j < cols; j++)
    {
        if (a[r_check][j] < min_r) min_r = a[r_check][j];
    }
    printf("Минимальный элемент в строке %d: %c\n", r_check, min_r);

    printf("Введите номер столбца для поиска максимума (0..%d): ", cols - 1);
    if (scanf("%d", &c_check) != 1 || c_check < 0 || c_check >= cols) return 0;
    max_c = a[0][c_check];
    for (i = 1; i < rows; i++)
    {
        if (a[i][c_check] > max_c) max_c = a[i][c_check];
    }
    printf("Максимальный элемент в столбце %d: %c\n", c_check, max_c);

    printf("Введите букву для поиска на главной диагонали: ");
    if (scanf(" %c", &diag_val) != 1) return 0;
    diag_len = (rows < cols) ? rows : cols;
    for (i = 0; i < diag_len; i++)
    {
        if (a[i][i] == diag_val)
        {
            printf("Значение найдено на диагонали в позиции [%d][%d]\n", i, i);
            found = 1;
        }
    }
    if (!found)
        printf("Значение на главной диагонали не найдено.\n");
    return 0;
}

void fill_matrix7(int a[S7][S7])
{
    int i, j;
    for (i = 0; i < S7; i++)
    {
        for (j = 0; j < S7; j++)
        {
            a[i][j] = -10 + rand() % 21;
        }
    }
}

void print_matrix7(int a[S7][S7])
{
    int i, j;
    for (i = 0; i < S7; i++)
    {
        for (j = 0; j < S7; j++)
            printf("%4d", a[i][j]);
        printf("\n");
    }
}

void transpose_matrix7(int src[S7][S7], int dst[S7][S7])
{
    int i, j;
    for (i = 0; i < S7; i++)
    {
        for (j = 0; j < S7; j++)
        {
            dst[j][i] = src[i][j];
        }
    }
}

int task2()
{
    int a[S7][S7], t[S7][S7];
    int i, j;
    int sum_c2_gt10 = 0, sum_r3_le25 = 0, cnt_r1_nz = 0, cnt_c2_ltm5 = 0;
    int sum_c3_even = 0, cnt_c3_even = 0;
    int sum_r4_m3 = 0, cnt_r4_m3 = 0;
    int sum_r5_neg = 0;
    int pairs_row = 0, pairs_col = 0;
    int max_val, max_r = 0, max_c = 0;

    printf("\nЗадание 2\n");
    fill_matrix7(a);
    transpose_matrix7(a, t);
    printf("Исходный массив 7x7:\n");
    print_matrix7(a);
    printf("Транспонированный массив 7x7:\n");
    print_matrix7(t);

    for (i = 0; i < S7; i++)
    {
        if (a[i][1] > 10) sum_c2_gt10 += a[i][1];
        if (a[i][1] < -5) cnt_c2_ltm5++;
        if (a[i][2] % 2 == 0)
        {
            sum_c3_even += a[i][2];
            cnt_c3_even++;
        }
    }
    for (j = 0; j < S7; j++)
    {
        if (a[0][j] != 0) cnt_r1_nz++;
        if (a[2][j] <= 25) sum_r3_le25 += a[2][j];
        if (a[3][j] % 3 == 0)
        {
            sum_r4_m3 += a[3][j];
            cnt_r4_m3++;
        }
        if (a[4][j] < 0) sum_r5_neg += a[4][j];
    }

    printf("Сумма элементов 2-го столбца > 10: %d\n", sum_c2_gt10);
    printf("Сумма элементов 3-й строки <= 25: %d\n", sum_r3_le25);
    printf("Ненулевых элементов в 1-й строке: %d\n", cnt_r1_nz);
    printf("Элементов 2-го столбца < -5: %d\n", cnt_c2_ltm5);
    if (cnt_c3_even > 0)
        printf("Среднее четных элементов 3-го столбца: %.2lf\n", (double)sum_c3_even / cnt_c3_even);
    else
        printf("Четных элементов в 3-м столбце нет.\n");
    if (cnt_r4_m3 > 0)
        printf("Среднее кратных 3 элементов 4-й строки: %.2lf\n", (double)sum_r4_m3 / cnt_r4_m3);
    else
        printf("Кратных 3 элементов в 4-й строке нет.\n");
    printf("Сумма отрицательных элементов 5-й строки: %d\n", sum_r5_neg);

    for (i = 0; i < S7; i++)
    {
        for (j = 0; j < S7 - 1; j++)
        {
            if (a[i][j] == a[i][j + 1]) pairs_row++;
        }
    }
    for (j = 0; j < S7; j++)
    {
        for (i = 0; i < S7 - 1; i++)
        {
            if (a[i][j] == a[i + 1][j]) pairs_col++;
        }
    }
    printf("Пар одинаковых соседей в строках: %d\n", pairs_row);
    printf("Пар одинаковых соседей в столбцах: %d\n", pairs_col);
    printf("Всего пар одинаковых соседей: %d\n", pairs_row + pairs_col);

    max_val = a[0][0];
    for (i = 0; i < S7; i++)
    {
        for (j = 0; j < S7; j++)
        {
            if (a[i][j] > max_val || (a[i][j] == max_val && i >= max_r))
            {
                max_val = a[i][j];
                max_r = i;
                max_c = j;
            }
        }
    }
    printf("Максимальный элемент: %d, координаты: [%d][%d]\n", max_val, max_r, max_c);
    return 0;
}

int dz()
{
    int m[MAX_R][MAX_C];
    int rows, cols, i, j, best_row = 0;
    int row_sum, max_sum = 0;
    printf("\nДомашнее задание\n");
    printf("Введите размеры матрицы (строки столбцы, 1..20): ");
    if (scanf("%d %d", &rows, &cols) != 2 || rows < 1 || rows > MAX_R || cols < 1 || cols > MAX_C)
    {
        printf("Неверные размеры.\n");
        return 0;
    }
    for (i = 0; i < rows; i++)
    {
        row_sum = 0;
        for (j = 0; j < cols; j++)
        {
            m[i][j] = -20 + rand() % 41;
            row_sum += m[i][j];
            printf("%4d", m[i][j]);
        }
        printf("  | сумма = %d\n", row_sum);
        if (i == 0 || row_sum > max_sum)
        {
            max_sum = row_sum;
            best_row = i;
        }
    }
    printf("Строка с максимальной суммой: %d (сумма = %d)\n", best_row, max_sum);
    return 0;
}
