#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#define MAX_SIZE 50
#define SIZE_7 7
#define WORKERS 20
#define MONTHS 12



// 1.1 единицы - номер строки (i), тысячи - номер столбца (j)
void fill_task1_var6(int arr[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            arr[i][j] = j * 1000 + i;
        }
    }
}


// 1.2: Вывод в виде таблицы с индексами строк и столбцов
void print_task1(int arr[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    printf("\n     ");
    for (int j = 0; j < cols; j++) {
        printf("[%4d] ", j);
    }
    printf("\n");


    for (int i = 0; i < rows; i++) {
        printf("[%2d] ", i);
        for (int j = 0; j < cols; j++) {
            printf("%6d ", arr[i][j]);
        }

        printf("\n");
    }
}

// 1.4: Поиск минимума в строке, максимума в столбце и значения на диагонали
void search_task1(int arr[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    int r, c, target;

    // а) минимальный в заданной строке
    printf("\nВведите номер строки для поиска минимума (0..%d): ", rows - 1);
    scanf("%d", &r);
    if (r >= 0 && r < rows) {
        int min_val = arr[r][0];
        for (int j = 1; j < cols; j++) {
            if (arr[r][j] < min_val) min_val = arr[r][j];
        }
        printf("Минимальный элемент в строке %d: %d\n", r, min_val);
    }


    // б) максимальный в указанном столбце
    printf("Введите номер столбца для поиска максимума (0..%d): ", cols - 1);
    scanf("%d", &c);

    if (c >= 0 && c < cols) {
        int max_val = arr[0][c];
        for (int i = 1; i < rows; i++) {
            if (arr[i][c] > max_val) max_val = arr[i][c];
        }

        printf("Максимальный элемент в столбце %d: %d\n", c, max_val);
    }


    // в) заданное значение на главной диагонали
    printf("Введите значение для поиска на главной диагонали: ");
    scanf("%d", &target);
    int diag_limit = (rows < cols) ? rows : cols;
    int found = 0;
    for (int i = 0; i < diag_limit; i++) {
        if (arr[i][i] == target) {
            printf("Значение %d найдено на диагонали в позиции [%d][%d]\n", target, i, i);
            found = 1;
        }
    }
    if (!found) {
        printf("Значение %d на главной диагонали не найдено.\n", target);
    }

}



void fill_random_7x7(int mat[SIZE_7][SIZE_7]) {
    for (int i = 0; i < SIZE_7; i++) {
        for (int j = 0; j < SIZE_7; j++) {
            // Случайное число от -10 до 10
            mat[i][j] = rand() % 21 - 10;
        }

    }
}

void print_7x7(int mat[SIZE_7][SIZE_7]) {
    for (int i = 0; i < SIZE_7; i++) {
        for (int j = 0; j < SIZE_7; j++) {
            printf("%4d ", mat[i][j]);
        }
        printf("\n");
    }
}


// Транспонирование 
void transpose_7x7(int src[SIZE_7][SIZE_7], int dst[SIZE_7][SIZE_7]) {
    for (int i = 0; i < SIZE_7; i++) {
        for (int j = 0; j < SIZE_7; j++) {
            dst[j][i] = src[i][j];
        }
    }

}

// 2.2 (Пункт 6): среднее арифметическое элементов 4-й строки (индекс 3), кратных 3
void avg_row4_div3(int mat[SIZE_7][SIZE_7]) {
    int sum = 0, count = 0;
    int row_idx = 3; // Четвертая строка по счету имеет индекс 3
    for (int j = 0; j < SIZE_7; j++) {
        if (mat[row_idx][j] % 3 == 0) {
            sum += mat[row_idx][j];
            count++;

        }
    }
    if (count > 0) {
        printf("2.2 (п.6) Среднее арифметическое кратных 3 в 4-й строке: %.2lf\n", (double)sum / count);
    }
    else {
        printf("2.2 (п.6) В 4-й строке нет элементов, кратных 3.\n");
    }
}

// 2.3: Подсчет пар одинаковых соседних элементов (в строках и столбцах)
void count_equal_neighbors(int mat[SIZE_7][SIZE_7]) {
    int row_pairs = 0, col_pairs = 0;
    for (int i = 0; i < SIZE_7; i++) {
        for (int j = 0; j < SIZE_7; j++) {
            if (j + 1 < SIZE_7 && mat[i][j] == mat[i][j + 1]) row_pairs++;
            if (i + 1 < SIZE_7 && mat[i][j] == mat[i + 1][j]) col_pairs++;
        }
    }
    printf("2.3 Пар одинаковых соседей: в строках = %d, в столбцах = %d (всего = %d)\n",
        row_pairs, col_pairs, row_pairs + col_pairs);
}

// 2.4: Координаты самого нижнего максимального элемента
void find_lowest_max(int mat[SIZE_7][SIZE_7]) {
    int max_val = mat[0][0];
    int max_r = 0, max_c = 0;

    for (int i = 0; i < SIZE_7; i++) {
        for (int j = 0; j < SIZE_7; j++) {


            if (mat[i][j] >= max_val) {
                max_val = mat[i][j];
                max_r = i;
                max_c = j;
            }
        }
    }
    printf("2.4 Максимальный элемент = %d, координаты самого нижнего: [%d][%d]\n", max_val, max_r, max_c);

}



void fill_salaries(double sal[WORKERS][MONTHS]) {
    for (int i = 0; i < WORKERS; i++) {
        for (int j = 0; j < MONTHS; j++) {

            sal[i][j] = 30000 + (rand() % 50001);
        }
    }
}

double calc_yearly_salary(double sal[WORKERS][MONTHS], int worker_num) {
    double total = 0.0;
    int row = worker_num - 1; 
    for (int j = 0; j < MONTHS; j++) {
        total += sal[row][j];
    }
    return total;
}

int main(void) {
    SetConsoleOutputCP(65001);
    srand((unsigned int)time(NULL));

    // --- ЗАДАНИЕ 1 ---
    printf("ЗАДАНИЕ 1\n");
    int arr1[MAX_SIZE][MAX_SIZE];
    int rows, cols;


    printf("Введите количество строк и столбцов (от 2 до %d): ", MAX_SIZE);
    scanf("%d %d", &rows, &cols);

    if (rows < 2 || rows > MAX_SIZE || cols < 2 || cols > MAX_SIZE) {
        printf("Ошибка: размерность должна быть от 2 до %d!\n", MAX_SIZE);
        return 1;
    }

    fill_task1_var6(arr1, rows, cols);
    print_task1(arr1, rows, cols);

    //любой элемент в предпоследнем столбце (индекс cols - 2)
    printf("\n1.3 Элемент в первой строке предпоследнего столбца [%d][%d] = %d\n",
        0, cols - 2, arr1[0][cols - 2]);

    search_task1(arr1, rows, cols);



    // ЗАДАНИЕ 2 
    printf("\nЗАДАНИЕ 2\n");
    int mat[SIZE_7][SIZE_7], trans[SIZE_7][SIZE_7];

    fill_random_7x7(mat);
    printf("Исходная матрица 7x7:\n");
    print_7x7(mat);


    transpose_7x7(mat, trans);
    printf("\nТранспонированная матрица 7x7:\n");
    print_7x7(trans);

    printf("\n");

    avg_row4_div3(mat);
    count_equal_neighbors(mat);
    find_lowest_max(mat);



    printf("\nЗАДАНИЕ 3\n");
    double salaries[WORKERS][MONTHS];
    fill_salaries(salaries);

    int person;
    printf("Введите порядковый номер сотрудника (от 1 до %d): ", WORKERS);
    scanf("%d", &person);

    if (person >= 1 && person <= WORKERS) {
        double year_sum = calc_yearly_salary(salaries, person);
        printf("Общая зарплата сотрудника №%d за год: %.2lf руб.\n", person, year_sum);
    }
    else {
        printf("Ошибка: сотрудника с таким номером нет.\n");
    }

    return 0;
}
