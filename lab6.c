#include "book.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string.h>

/*
    ╔═══════════════════════════════╗
    ║          THE BOSS LAB         ║
    ╚═══════════════════════════════╝
         .-=========-.
         ( o )   ( o )
          |/ \___/ \|
           \  | |  /
            \_____/
             |   |
        /----|   |----\
       /     |   |     \.          /|
      /      |___|      \.        / |
     /      /=====\      \.      /  |
    /      |#######|      \.    /___/
   /       |#######|       \.    || 
  /        |#######|        \.   ||
 /         |#######|         \   ||
/          |#######|          \  ||
*/

void printMenu(){
    printf("\n");
    printf("+============================================+\n");
    printf("|               КАРТОТЕКА КНИГ               |\n");
    printf("+============================================+\n");
    printf("| [1] Распечатать картотеку                  |\n");
    printf("| [2] Добавить новую книгу                   |\n");
    printf("| [3] Удалить книгу                          |\n");
    printf("| [4] Редактировать (цена / категория)       |\n");
    printf("| [5] Сохранить картотеку в файл             |\n");
    printf("| [6] Загрузить картотеку из файла           |\n");
    printf("| [7] Отсортировать картотеку                |\n");
    printf("+--------------------------------------------+\n");
    printf("| [0] Выход из программы                     |\n");
    printf("+============================================+\n");
    printf("Выберите действие > ");
}

int checkEndOfLine(){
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

void readLine(char buf[], int size) {
    int len;
    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    len = (int)strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    } else {
        checkEndOfLine();
    }
}


void printBook(const Book* book) {
    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Year: %d\n", book->year);
    printf("Price: %.2f\n", book->price);
    printf("Category: %s\n\n", book->category);
}

void printBooks(Book* books, int count){
    if (count == 0) {
        printf("В картотеке пока пусто!\n");
    } else {
        for (int i = 0; i < count; i++) {
            printf("--- Карточка #%d ---\n", i + 1);
            printBook(&books[i]);
        }
    }
}

void addBook(Book** books, int* count) {
    *books = realloc(*books, (*count + 1) * sizeof(Book));
    if (*books == NULL) {
        printf("  [!] Ошибка выделения памяти!\n");
        return;
    }
    Book* book = &(*books)[*count];

    

    printf("\n+--------------------------------------------+\n");
    printf("|          ДОБАВЛЕНИЕ НОВОЙ КНИГИ            |\n");
    printf("+--------------------------------------------+\n");

    printf("  [1/5] Название   > ");
    readLine(book->title, sizeof(book->title));

    printf("  [2/5] Автор      > ");
    readLine(book->author, sizeof(book->author));

    printf("  [3/5] Год        > ");
    while (1) {
        int res = scanf("%d", &book->year);
        if (res == EOF) {
            return;
        }
        if (checkEndOfLine() && res == 1 && book->year > 0) {
            break;
        }
        printf("  [!] Некорректный год, повторите > ");
    }

    printf("  [4/5] Цена       > ");
    while (1) {
        int res = scanf("%lf", &book->price);
        if (res == EOF) {
            return;
        }
        if (checkEndOfLine() && res == 1 && book->price >= 0) {
            break;
        }
        printf("  [!] Некорректная цена, повторите > ");
    }

    printf("  [5/5] Категория  > ");
    readLine(book->category, sizeof(book->category));

    (*count)++;
    printf("+--------------------------------------------+\n");
    printf("  [+] Книга #%d добавлена в картотеку!\n", *count);
}

void deleteBook(Book** books, int* count) {
    int number, i;

    printf("\n+--------------------------------------------+\n");
    printf("|         УДАЛЕНИЕ КНИГИ ИЗ КАРТОТЕКИ        |\n");
    printf("+--------------------------------------------+\n");

    if (*count == 0) {
        printf("  [!] Удалять нечего — картотека пуста!\n");
        return;
    }

    printBooks(*books, *count);
    printf("  Введите номер книги (1..%d, 0 - отмена) > ", *count);

    while (1) {
        int res = scanf("%d", &number);
        if (res == EOF) {
            return;
        }
        if (!checkEndOfLine() || res != 1 || number < 0 || number > *count) {
            printf("  [!] Некорректный номер, повторите > ");
            continue;
        }
        if (number == 0) {
            printf("  [i] Удаление отменено.\n");
            return;
        }
        break;
    }

    for (i = number - 1; i < *count - 1; i++) {
        (*books)[i] = (*books)[i + 1];
    }
    (*count)--;

    if (*count == 0) {
        free(*books);
        *books = NULL;
    } else {
        *books = realloc(*books, *count * sizeof(Book));
    }

    printf("+--------------------------------------------+\n");
    printf("  [-] Книга #%d удалена! Осталось книг: %d\n", number, *count);
}

void editBook(Book* books, int count) {
    int number, field;
    Book* book;

    printf("\n+--------------------------------------------+\n");
    printf("|            РЕДАКТИРОВАНИЕ КНИГИ            |\n");
    printf("+--------------------------------------------+\n");

    if (count == 0) {
        printf("  [!] Редактировать нечего — картотека пуста!\n");
        return;
    }

    printBooks(books, count);
    printf("  Введите номер книги (1..%d, 0 - отмена) > ", count);

    while (1) {
        int res = scanf("%d", &number);
        if (res == EOF) {
            return;
        }
        if (!checkEndOfLine() || res != 1 || number < 0 || number > count) {
            printf("  [!] Некорректный номер, повторите > ");
            continue;
        }
        if (number == 0) {
            printf("  [i] Редактирование отменено.\n");
            return;
        }
        break;
    }

    book = &books[number - 1];
    printf("\n  Что изменить у книги #%d?\n", number);
    printf("  [1] Цена (сейчас: %.2f)\n", book->price);
    printf("  [2] Категория (сейчас: %s)\n", book->category);
    printf("  [0] Отмена\n");
    printf("  Выбор > ");

    while (1) {
        int res = scanf("%d", &field);
        if (res == EOF) {
            return;
        }
        if (!checkEndOfLine() || res != 1 || field < 0 || field > 2) {
            printf("  [!] Некорректный выбор, повторите > ");
            continue;
        }
        break;
    }

    if (field == 0) {
        printf("  [i] Редактирование отменено.\n");
        return;
    }

    if (field == 1) {
        printf("  Новая цена > ");
        while (1) {
            int res = scanf("%lf", &book->price);
            if (res == EOF) {
                return;
            }
            if (checkEndOfLine() && res == 1 && book->price >= 0) {
                break;
            }
            printf("  [!] Некорректная цена, повторите > ");
        }
    } else {
        printf("  Новая категория > ");
        readLine(book->category, sizeof(book->category));
    }

    printf("+--------------------------------------------+\n");
    printf("  [~] Книга #%d обновлена!\n", number);
}


int main()
{
    // Задание 6.1. Создаем «картотеку» книг (структура Book из ЛР5).
    // «Картотека» - это массив структур => нужно такой массив создать.
    // Замечание: размер массива придется увеличивать по мере добавления книг
    // Пользователь должен иметь возможность выполнять
    // разные действия с картотекой => нужно такую возможность ему
    // предоставить: это может выглядеть как вывод "меню" (перечень
    // возможных действий и соответствующих реакций пользователя), например:
    // Распечатать содержимое картотеки: карточки книг и номера карточек (1)
    // Ввести новую книгу с клавиатуры (2)
    // Удалить существующую(ие) (3)
    // Редактировать поля "цена" или "категория" (4)
    // Записать текущее содержимое картотеки в файл (5)
    // Считать из файла содержимое в картотеку (6)
    // ... // по желанию можно добавить другие опции
    // Выход из программы

    // для файлового ввода/вывода используйте функции fprintf и fscanf
    int count = 0;
    Book* books = NULL;

    while(1){
        int choise;
        int res;
        printMenu();
        res = scanf("%d", &choise);
        if (res == EOF) {
            break;
        }
        if (!checkEndOfLine() || res != 1) {
            printf("  [!] Некорректный ввод, выберите пункт меню.\n");
            continue;
        }

        switch (choise){
            case 1:
                printBooks(books, count);
                break;
            case 2:
                addBook(&books, &count);
                break;
            case 3:
                deleteBook(&books, &count);
                break;
            case 4:
                editBook(books, count);
                break;
            case 0:
                free(books);
                return 0;
            default:
                printf("  [!] Неизвестный пункт меню.\n");
                break;
        }
    }

    free(books);

    // Задание 2. Предоставьте пользователю возможность выводить перечень книг
    // в определенном порядке - напишите функцию (функции) сортировки массива
    // по любому из полей структуры.
    // Замечание: признак "по какому полю сортируем" можно ввести с помощью перечисления (enum)
}