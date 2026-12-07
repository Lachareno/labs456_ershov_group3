#include <stdio.h>
#include <stdlib.h>
#include "minunit.h"
#include <time.h>
#include <stdbool.h>

void exchange(void *i, void *j, size_t size) {
    unsigned char *a =  (unsigned char *)i;
    unsigned char *b =  (unsigned char *)j;
    for (int k = 0; k < size; k++) {
        unsigned char temp = a[k];
        a[k] = b[k];
        b[k] = temp;
    }
}

MU_TEST(test_exchange_int) {
    int a = 10, b = 20;
    exchange(&a, &b, sizeof(int));
    mu_check(a == 20);
    mu_check(b == 10);
}

MU_TEST(test_exchange_negative) {
    int a = -5, b = 100;
    exchange(&a, &b, sizeof(int));
    mu_check(a == 100);
    mu_check(b == -5);
}

MU_TEST(test_exchange_double) {
    double a = 1.5, b = 9.5;
    exchange(&a, &b, sizeof(double));
    mu_check(a == 9.5);
    mu_check(b == 1.5);
}

MU_TEST(test_exchange_char) {
    char a = 'A', b = 'Z';
    exchange(&a, &b, sizeof(char));
    mu_check(a == 'Z');
    mu_check(b == 'A');
}

MU_TEST(test_exchange_array) {
    int a[] = {1, 2, 3};
    int b[] = {4, 5, 6};
    exchange(a, b, sizeof(a));
    mu_check(a[0] == 4 && a[1] == 5 && a[2] == 6);
    mu_check(b[0] == 1 && b[1] == 2 && b[2] == 3);
}

MU_TEST(test_exchange_zero_size) {
    int a = 7, b = 8;
    exchange(&a, &b, 0);
    mu_check(a == 7);
    mu_check(b == 8);
}

MU_TEST_SUITE(test_exchange_suite) {
    MU_RUN_TEST(test_exchange_int);
    MU_RUN_TEST(test_exchange_negative);
    MU_RUN_TEST(test_exchange_double);
    MU_RUN_TEST(test_exchange_char);
    MU_RUN_TEST(test_exchange_array);
    MU_RUN_TEST(test_exchange_zero_size);
}

int find_min(int **arr, int x, int y) {
    int arr_min = 100000;
    for (int i = 0; i < x; i++){
        for (int j = 0; j < y; j++) {
            if (arr[i][j] < arr_min) {
                arr_min = arr[i][j];
            }
        }
    }
    return arr_min;
}

int myStrCmp(char *s1, char *s2) {
    int i = 0;
    while ((s1[i] == s2[i]) && (s1[i] != '\0')) {
        i++;
    }
    return (unsigned char)s1[i] - (unsigned char)s2[i];
}

int printArray(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    return 0;
}

bool isUnique(int *arr, int size, int x){
    for (int i = 0; i < size; i++) {
        if (arr[i] == x) {
            return false;
        }
    }
    return true;
}

void addUnique(int **arr, int *size, int x) {
    if (isUnique(*arr, *size, x)) {
        *arr = (int *)realloc(*arr, (*size + 1) * sizeof(int));
        (*arr)[*size] = x;
        (*size)++;
    }
    else {
        printf("chislo uzhe v massive\n");
    }
}

int sumN(int n){
    if (n == 0) {
        return 0;
    } else {
        return n + sumN(n - 1);
    }
}

int fibonachi(int n) {
    if (n == 1) {
        return 0;
    } else if (n == 2) {
        return 1;
    } else {
        return fibonachi(n - 1) + fibonachi(n - 2);
    }
    
}

int *myMin(int *arr, int size){
    int minIdx = 0;
    for (int i = 1; i < size; i++) {
        if (arr[i] < arr[minIdx]) {
            minIdx = i;
        }
    }
    return &arr[minIdx];
}

int main()
{
    printf("Task 1:\n");
    // Задание 1 (творческое). exchange
    // Напишите функцию exchange(void *i, void *j, size_t size), которая меняет значения двух ячеек местами.
    // Местами должны поменяться `size` байт.
    // Напишите как можно больше тестов для этой функции (не меньше 5)
    // При желании: используйте фреймворк наподобие MinUnit https://github.com/siu/minunit
    MU_RUN_SUITE(test_exchange_suite);
    MU_REPORT();
    printf("%c\n", MU_EXIT_CODE);

    printf("Task 2:\n");
    // Задание 2. Указатели на массивы в качестве аргументов.
    // Напишите функцию поиска минимального элемента в динамическом двухмерном массиве целых чисел
    srand((unsigned int)time(NULL));
    int x, y;
    scanf("%d %d", &x, &y);

    int **arr = (int **)malloc(x * sizeof(int *));
    for (int i = 0; i < x; i++) {
        arr[i] = (int *)malloc(y * sizeof(int));
    }

    for (int i = 0; i < x; i++) {
        for (int j = 0; j < y; j++) {
            arr[i][j] = rand() % 1000 - 500;
        }
    }

    printf("%d\n", find_min(arr, x, y));

    for(int i = 0; i < x; i++) {
        for (int j = 0; j < y; j++) {
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }

    for (int i = 0; i < x; i++) {
        free(arr[i]);
    }
    free(arr);

    printf("Task 3: \n");
    // Задание 3. Напишите функцию сравнения двух строк - `myStrCmp`:
    // Функция должна принимать два указателя на сравниваемые
    // строки (возможно, понадобится сказать компилятору, что функция
    // не имеет права модифицировать содержимое строк)
    // Функция должна возвращать отрицательное значение, если
    // первая строка лексиграфически меньше второй, 0 - если они равны
    // и положительное значение, если первая строка больше второй.
    // Вспомните, что признаком конца строки является нулевой байт.
    // Пользоваться функцией `strcmp` из библиотеки нельзя
    char s1[100];
    char s2[100];
    scanf("%99s %99s", s1, s2);

    printf("%d\n", myStrCmp(s1, s2));

    printf("Task 4: \n");
    // Задание 4. Создайте одномерный динамический массив, заполните его значениями.
    // Напишите функцию, которая добавляет в массив новое значение только при условии,
    // что такого значения в массиве еще нет. Подсказка: при этом размер
    // массива должен увеличиться!
    // Для проверки напишите функцию, которая выводит значения всех элементов на экран

    int startLen, n;
    scanf("%d %d", &startLen, &n);

    int *arr2 = (int *)malloc((startLen) * sizeof(int));
    for (int i = 0; i < startLen; i++){
        arr2[i] = rand() % 100;
    }

    int size = startLen;

    printArray(arr2, size);
    for (int i = 0; i < n; i++){
        int num;
        scanf("%d", &num);
        addUnique(&arr2, &size, num);
        printArray(arr2, size);
    }
    free(arr2);

    printf("Task 5:\n");
    // Задание 5. Рекурсивные функции.
    // 5a. Напишите рекурсивную функцию вычисления суммы первых N натуральных чисел
    // 5б. Напишите рекурсивную функцию для вычисления N-го числа Фибоначчи
    int test1, test2;
    scanf("%d %d", &test1, &test2);
    if (test1 >= 0) {
        printf("%d ", sumN(test1));
    } 
    if (test2 > 0) {
        printf("%d", fibonachi(test2));
    }
    printf("\n");

    printf("Task 6:\n");
    // Задание 6. Возвращение адреса.
    // Напишите функцию, которая находит минимальное значение в массиве,
    // таким образом, чтобы ее вызов можно было использовать слева от знака
    // равенства: *myMin(параметры) = 0;
    // подсказка: функция должна возвращать указатель
    int arr3[10];
    for (int i = 0; i < 10; i++){
        int num;
        scanf("%d", &num);
        arr3[i] = num;
    }
    printArray(arr3, 10);
    *myMin(arr3, 10) = 0;
    printArray(arr3, 10);
    return 0;
}
