#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <windows.h>

#define PI 3.141592653589793
#define LIMIT 10000.0
#define MAX_POINTS 10000
#define WIDTH 61
#define HEIGHT 21

// Вычисление функции Y(x)
double calculate_Y(double x) {
    if (!isfinite(x) || fabs(x) > LIMIT)
        return NAN;

    return x * x - PI * x * cos(PI * x);
}

// Вычисление кусочной функции V(x)
double calculate_V(double x) {
    double d, r;

    // Проверка допустимости аргумента
    if (!isfinite(x) || fabs(x) > LIMIT)
        return NAN;

    d = 1 + x * x;

    // Проверка знаменателя
    if (d == 0)
        return NAN;

    if (x < 0) {
        return (1 + x + x * x) / d;
    }
    else if (x < 1) {
        r = 1 + 2 * x / d;

        // Проверка подкоренного выражения
        if (r < 0)
            return NAN;

        return sqrt(r);
    }

    // Формула для x >= 1 пока неизвестна
    return NAN;
}

// Ввод числа с проверкой корректности
double read_number(void) {
    double x;
    char line[128], extra;
    int i, c;

    while (1) {
        if (fgets(line, sizeof(line), stdin) == NULL)
            exit(0);

        for (i = 0; line[i] != '\0' && line[i] != '\n'; i++) {}

        if (line[i] != '\n' && !feof(stdin)) {
            while ((c = getchar()) != '\n' && c != EOF) {}

            printf("Слишком длинная строка. Повторите ввод: ");
            continue;
        }

        if (sscanf(line, "%lf %c", &x, &extra) == 1 &&
            isfinite(x))
            return x;

        printf("Ошибка! Введите число: ");
    }
}

// Формирование одномерного массива значений функции
double* tabl_func(double (*func)(double), double xmin,
    double xmax, double dx, int* n) {

    static double values[MAX_POINTS];
    double x;
    int i;

    // Определение количества элементов массива
    *n = (int)floor((xmax - xmin) / dx + 1e-10) + 1;

    // Заполнение массива значениями функции
    for (i = 0; i < *n; i++) {
        x = xmin + i * dx;

        if (x > xmax)
            x = xmax;

        values[i] = func(x);
    }

    return values;
}

// Сортировка массива методом пузырька
// '+' — по возрастанию
// '-' — по убыванию
double* sort_func(double* x, int n, char c) {
    int i, j;
    double temp;

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {

            // Сравнение соседних элементов
            if ((c == '+' && x[j] > x[j + 1]) ||
                (c == '-' && x[j] < x[j + 1])) {

                // Обмен элементов местами
                temp = x[j];
                x[j] = x[j + 1];
                x[j + 1] = temp;
            }
        }
    }

    return x;
}

// Построение графика функции
void print_graph(double (*func)(double), double a, double b) {
    double y[WIDTH], x, min = 0, max = 0;
    int i, j, row, count = 0;

    // Вычисление значений для графика
    for (i = 0; i < WIDTH; i++) {
        x = a + (b - a) * i / (WIDTH - 1);

        if (i == WIDTH - 1)
            x = b;

        y[i] = func(x);

        // Пропуск недопустимых значений
        if (!isfinite(y[i]))
            continue;

        // Поиск минимума и максимума
        if (count == 0 || y[i] < min)
            min = y[i];

        if (count == 0 || y[i] > max)
            max = y[i];

        count++;
    }

    if (count == 0) {
        printf("Нет допустимых точек для графика.\n");
        return;
    }

    // Защита от деления на ноль
    if (max == min) {
        max += 1;
        min -= 1;
    }

    printf("\n--- ГРАФИК ФУНКЦИИ ---\n");

    // Построение графика с автоматическим масштабом
    for (i = 0; i < HEIGHT; i++) {
        printf("%12.4g |",
            max - (max - min) * i / (HEIGHT - 1));

        for (j = 0; j < WIDTH; j++) {

            if (!isfinite(y[j])) {
                printf(" ");
                continue;
            }

            row = (int)((max - y[j]) / (max - min)
                * (HEIGHT - 1) + 0.5);

            if (row == i)
                printf("*");
            else
                printf(" ");
        }

        printf("\n");
    }

    printf("              +");

    for (i = 0; i < WIDTH; i++)
        printf("-");

    printf("\n");
    printf("Начало x: %.4f, конец x: %.4f\n", a, b);
    printf("Пропущено точек: %d\n", WIDTH - count);
}

// Главная функция программы
int main(void) {
    double choice, a, b, h, x, order;
    double* values;
    double (*func)(double);
    int i, n, valid;

    // Настройка русской кодировки
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    // Главное меню программы
    while (1) {
        printf("\n====================================\n");
        printf("   ПРОГРАММА ТАБУЛИРОВАНИЯ ФУНКЦИЙ\n");
        printf("    Подзадача 2. Вариант 28\n");
        printf("====================================\n");
        printf("1. Табулировать функцию Y(x)\n");
        printf("2. Табулировать функцию V(x)\n");
        printf("0. Выход\n");
        printf("Выберите функцию: ");

        choice = read_number();

        if (choice == 0)
            break;

        // Выбор математической функции
        if (choice == 1)
            func = calculate_Y;
        else if (choice == 2)
            func = calculate_V;
        else {
            printf("Ошибка! Неверный пункт меню.\n");
            continue;
        }

        // Ввод параметров табуляции
        printf("Введите начало интервала: ");
        a = read_number();

        printf("Введите конец интервала: ");
        b = read_number();

        printf("Введите шаг: ");
        h = read_number();

        // Проверка границ интервала
        if (a >= b || fabs(a) > LIMIT || fabs(b) > LIMIT) {
            printf("Ошибка! Требуется -10000 <= a < b <= 10000.\n");
            continue;
        }

        // Проверка шага
        if (h <= 0) {
            printf("Ошибка! Шаг должен быть больше нуля.\n");
            continue;
        }

        // Проверка количества элементов массива
        if ((b - a) / h > MAX_POINTS - 1 ||
            a + h <= a || b - h >= b) {
            printf("Ошибка! Слишком маленький шаг.\n");
            continue;
        }

        // Формирование массива результатов
        values = tabl_func(func, a, b, h, &n);

        // Вывод таблицы значений
        printf("\n--- ТАБЛИЦА ЗНАЧЕНИЙ ---\n");

        if (choice == 1)
            printf("%12s | %15s\n", "x", "Y(x)");
        else
            printf("%12s | %15s\n", "x", "V(x)");

        printf("-------------+----------------\n");

        for (i = 0; i < n; i++) {
            x = a + i * h;

            if (x > b)
                x = b;

            if (isfinite(values[i]))
                printf("%12.4f | %15.4f\n", x, values[i]);
            else
                printf("%12.4f | нет значения\n", x);
        }

        // Построение графика
        print_graph(func, a, b);

        // Исключение недопустимых значений перед сортировкой
        valid = 0;

        for (i = 0; i < n; i++) {
            if (isfinite(values[i])) {
                values[valid] = values[i];
                valid++;
            }
        }

        if (valid == 0) {
            printf("Нет допустимых значений для сортировки.\n");
            continue;
        }

        // Меню выбора направления сортировки
        do {
            printf("\n--- СОРТИРОВКА ---\n");
            printf("1. По возрастанию\n");
            printf("2. По убыванию\n");
            printf("0. Без сортировки\n");
            printf("Ваш выбор: ");

            order = read_number();

            if (order != 0 && order != 1 && order != 2)
                printf("Ошибка! Неверный пункт меню.\n");

        } while (order != 0 && order != 1 && order != 2);

        // Выполнение сортировки
        if (order != 0) {

            if (order == 1)
                values = sort_func(values, valid, '+');
            else
                values = sort_func(values, valid, '-');

            // Вывод отсортированного массива
            printf("\n--- ОТСОРТИРОВАННЫЙ МАССИВ ---\n");

            if (choice == 1)
                printf("%8s | %15s\n", "N", "Y(x)");
            else
                printf("%8s | %15s\n", "N", "V(x)");

            printf("---------+----------------\n");

            for (i = 0; i < valid; i++) {
                printf("%8d | %15.4f\n", i + 1, values[i]);
            }
        }
    }

    printf("\nРабота программы завершена.\n");

    return 0;
}