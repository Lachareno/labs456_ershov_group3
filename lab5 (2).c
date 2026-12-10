// Лабораторная 5.
// - указатели на функции
// - структуры

#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "book.h"

double sum(double a, double b) {
    return a + b;
}

double sub(double a, double b) {
    return a - b;
}

double mul(double a, double b) {
    return a * b;
}

double myDiv(double a, double b) {
    return a / b;
}

double power(double a, double b) {
    return pow(a, b);
}

int skipSpaces() {
    int ch = getchar();
    while (ch == ' ' || ch == '\t') {
        ch = getchar();
    }
    return ch;
}

int checkEndOfLine() {
    int ok = 1;
    int ch = getchar();
    while (ch != '\n' && ch != EOF) {
        if (ch != ' ' && ch != '\t') {
            ok = 0;
        }
        ch = getchar();
    }
    return ok;
}

int readWord(char word[], int maxLen) {
    int i = 0;
    int ch = getchar();
    while (ch != ' ' && ch != '\t' && ch != '\n' && ch != EOF) {
        if (i < maxLen - 1) {
            word[i] = (char)ch;
            i++;
        }
        ch = getchar();
    }
    word[i] = '\0';
    return ch;
}

int readValue(double ans, double* result, int* stopChar) {
    char word[64];
    int res = scanf("%lf", result);
    if (res == EOF) {
        *stopChar = EOF;
        return -1;
    }
    if (res == 1) {
        *stopChar = 0;
        if (!isfinite(*result))
        {
            return 0;
        }
        return 1;
    }

    *stopChar = readWord(word, 64);
    if (strcmp(word, "ANS") == 0) {
        *result = ans;
        return 1;
    }
    if (strcmp(word, "x") == 0) {
        return 2;
    }
    return 0;
}

void swapBytes(char* a, char* b, size_t size) {
    size_t i;
    for (i = 0; i < size; i++) {
        char temp = a[i];
        a[i] = b[i];
        b[i] = temp;
    }
}

void sort(void* arr, int count, size_t elemSize, char (*cmp)(void*, void*)) {
    int i, j;
    char* bytes = (char*)arr;

    if (arr == NULL || cmp == NULL || count <= 1 || elemSize == 0) {
        return;
    }

    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - 1 - i; j++) {
            char* elem1 = bytes + j * elemSize;
            char* elem2 = bytes + (j + 1) * elemSize;
            if (cmp(elem1, elem2) > 0) {
                swapBytes(elem1, elem2, elemSize);
            }
        }
    }
}

char cmpInt(void* a, void* b) {
    int x = *(int*)a;
    int y = *(int*)b;
    if (x < y) {
        return -1;
    }
    if (x > y) {
        return 1;
    }
    return 0;
}

char cmpDouble(void* a, void* b) {
    double x = *(double*)a;
    double y = *(double*)b;
    if (x < y) {
        return -1;
    }
    if (x > y) {
        return 1;
    }
    return 0;
}

char cmpStr(void* a, void* b) {
    char* s1 = *(char**)a;
    char* s2 = *(char**)b;
    int res = strcmp(s1, s2);
    if (res < 0) {
        return -1;
    }
    if (res > 0) {
        return 1;
    }
    return 0;
}

int calcNunber(int n) {
    return n + 10;
}

int calcAnotherNumber(int n) {
    return n * 3;
}

int calcSquare(int n) {
    return pow(n, 2);
}

int calcMinus(int n) {
    return -n;
}

void fillBook(Book* book, const cha * author, const char* title, int year, double price, const char* category) {
    snprintf(book->author, sizeof(book->author), "%s", author);
    snprintf(book->title, sizeof(book->title), "%s", title);
    book->year = year;
    book->price = price;
    snprintf(book->category, sizeof(book->category), "%s", category);
}

void printBook(const Book* book) {
    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Year: %d\n", book->year);
    printf("Price: %.2f\n", book->price);
    printf("Category: %s\n\n", book->category);
}

int main()
{
    // --- Задание 1. Указатель на функцию. "Калькулятор" ---
    // Напишите функции:
    // 1) sum - принимает два значения типа double и возвращает сумму
    // 2) sub - разность
    // 3) mul - произведение
    // 4) div - результат деления
    // 5) возведение в степень - можно воспользоваться pow() из <math.h>

    // Сделайте интерфейс калькулятора.
    // Пока пользователь хочет пользоваться калькулятором (пока не введёт символ 'x'),
    // он может вводить два значения (два числа) и знак операции;
    // результат выводится на экран.
    // Также пользователь может вводить в качестве одного из значений ANS,
    // что соответствует последнему результату вычислений.
    // Если ввод некорректный, нужно сообщить об этом пользователю и продолжить работу

    /* Пример:
        (пользователь) 1 + 4
        (вывод) 5
        (пользователь) 3 * ANS
        (вывод) 15
        (пользователь) 3++
        (вывод) incorrect input, please try again
        (пользователь) x
        (вывод) bye bye
    */
    double ans = 0;

    while (1) {
        double a, b, res;
        char op;
        int ch, status, stopChar;
        double (*func)(double, double) = NULL;

        status = readValue(ans, &a, &stopChar);
        if (status == -1) {
            break;
        }
        if (status == 2) {
            if (stopChar == '\n' || stopChar == EOF || checkEndOfLine()) {
                printf("bye bye\n");
                break;
            }
            printf("incorrect input, please try again\n");
            continue;
        }
        if (status == 0 || stopChar == '\n' || stopChar == EOF) {
            if (stopChar != '\n' && stopChar != EOF) {
                checkEndOfLine();
            }
            printf("incorrect input, please try again\n");
            continue;
        }

        ch = skipSpaces();
        if (ch == '\n' || ch == EOF) {
            printf("incorrect input, please try again\n");
            continue;
        }
        op = (char)ch;

        status = readValue(ans, &b, &stopChar);
        if (status == -1) {
            printf("incorrect input, please try again\n");
            break;
        }
        if (status != 1) {
            if (stopChar != '\n' && stopChar != EOF) {
                checkEndOfLine();
            }
            printf("incorrect input, please try again\n");
            continue;
        }
        if (stopChar != '\n' && stopChar != EOF && !checkEndOfLine()) {
            printf("incorrect input, please try again\n");
            continue;
        }

        switch (op) {
        case '+':
            func = sum;
            break;
        case '-':
            func = sub;
            break;
        case '*':
            func = mul;
            break;
        case '/':
            func = myDiv;
            break;
        case '^':
            func = power;
            break;
        default:
            func = NULL;
            break;
        }

        if (func == NULL) {
            printf("incorrect input, please try again\n");
            continue;
        }

        if (op == '/' && b == 0) {
            printf("incorrect input, please try again\n");
            continue;
        }

        res = func(a, b);
        if (!isfinite(res)) {
            printf("incorrect input, please try again\n");
            continue;
        }
        if (res == 0) {
            res = 0;
        }
        ans = res;
        printf("%g\n", ans);
    }


    // --- Задание 2. Указатель на функцию в качестве аргумента ---
    // 2а. Реализуйте функцию сортировки любых объектов sort, которая принимает следующие параметры:
    // 1) указатель на первый сортируемый элемент (void*)
    // 2) количество сортируемых элементов
    // 3) размер элемента в байтах
    // 4) указатель на функцию сравнения элементов, которая принимает также два указателя и возвращает char
    //    (отрицательный, 0 или положительный)

    // В качестве примера напишите функцию cmpInt,
    // которая принимает два void указателя и
    // возвращает тип char - результат сравнения:
    // <0 - первый элемент меньше, чем второй
    // =0 - равны
    // >0 - первый элемент больше, чем второй

    // Пример использования:
    /*
    {
        int a = {5, 7, 3, -1, 2, 3};
        int aLen = 6;
        sort((void*)a, aLen, sizeof(int), cmpInt);
    }
    */

    {
        int a[] = {5, 7, 3, -1, 2, 3};
        int aLen = 6;
        int i;
        sort((void*)a, aLen, sizeof(int), cmpInt);
        for (i = 0; i < aLen; i++) {
            printf("%d ", a[i]);
        }
        printf("\n");
    }

    // Задание 2б. По аналогии с 8а создайте вспомогательную
    // функцию cmpDouble. Примените функцию сортировки к массиву дробных чисел
    {
        double d[] = {3.14, -2.5, 0.0, 1.5, -0.1};
        int dLen = 5;
        int i;
        sort((void*)d, dLen, sizeof(double), cmpDouble);
        for (i = 0; i < dLen; i++) {
            printf("%g ", d[i]);
        }
        printf("\n");
    }
    // Задание 2в. По аналогии с 8а создайте вспомогательные
    // функцию cmpStr; вызовите написанную ранее функцию
    // для сортировки массива указателей на строки.
    //  char* arStr[] = {"QQQ", "SDF", "ABC"...};
    {
        char* arStr[] = {"QQQ", "SDF", "ABC", "XYZ", "AAA"};
        int strLen = 5;
        int i;
        sort((void*)arStr, strLen, sizeof(char*), cmpStr);
        for (i = 0; i < strLen; i++) {
            printf("%s ", arStr[i]);
        }
        printf("\n");
    }
    // --- Задание 3. Массивы указателей на функцию ---
    // Напишите несколько функций вида
    // int calcNumber(int);
    // int calcAnotherNumber(int);
    // и так далее

    {
        int(*funcs[])(int) = {calcNunber, calcAnotherNumber, calcSquare, calcMinus};
        int funcsCount = 4;
        int value;
        scanf("%d", &value);
        
        for (int i = 0; i < funcsCount; i++) {
            printf("funcs[%d](%d) = %d\n", i, value, funcs[i](value));
        }
    }

    // Объявите и проинициализируйте массив указателей на функции.
    // Вызовите различные функции из массива

    // --- Задание 4. Структуры ---
    // Задание 4a. Объявите структуру Book, описывающую книгу
    // (автор, заглавие, год издания, цена, категория…).
    // Подумайте, какого типа могут быть поля структуры.
    // Объявление структуры рекомендуется выносить в заголовочный файл.

    // Задание 4б. Создайте разными способами (статический, динамический)
    // экземпляры (объекты) типа Book

    // Задание 4в. Заполните поля созданных объектов.
    // Напоминание: в строках нужна "защита" от выхода за границы массива.

    // Задание 4г. Напишите функцию, выводящую на экран реквизиты книги.
    // Подумайте, как эффективнее передавать экземпляр Book в функцию.
    {
        Book book1;
        Book* book2 = malloc(sizeof(Book));

        fillBook(&book1, "Brian Kernighan, Dennis Ritchie", "The C Programming Language", 1988, 1200.5, "Programming");
        printBook(&book1);

        fillBook(book2, "Joanne Rowling", "Harry Potter and the Philosopher's Stone", 1997, 1250.0, "Fantasy");
        printBook(book2);
        free(book2);
    }
    return 0;
}