/*
===============================================================================
   МАСТЕРСКАЯ КОДА — ВСЁ, ЧТО МЫ ПРОХОДИЛИ (метафора "работник и зарплата")
===============================================================================
Мы представляем, что программа на C — это маленькая мастерская:

- Шеф (boss / manager) = функция main()
- Работники (workers) = переменные и функции
- Зарплата (salary, result) = то, что функция возвращает (return)
- Библиотеки (libraries) = коробки с инструментами
- Отделы: массивы, указатели, стек, лексер, RPN, график, файлы, сортировка

Задача этого файла:
НЕ быть идеальной программой, а ПОМОЧЬ понять:
кто есть кто в коде и как это связано с реальной жизнью.
===============================================================================
*/

/*----------------------------- 1. БИБЛИОТЕКИ -------------------------------*/
/*
  Библиотека (library) = коробка с готовыми инструментами.
  Мы просто говорим: "подключи вот эту коробку".
*/

#include <stdio.h>    // stdio.h — "общение": printf, scanf, FILE, fopen, fclose
#include <stdlib.h>   // stdlib.h — память: malloc, free; выход: exit
#include <string.h>   // string.h — работа со строками: strlen, strcpy, strcmp
#include <math.h>     // math.h — математика: sin, cos, tan, sqrt, pow
#include <stdbool.h>  // stdbool.h — тип bool (true/false)
#include <ctype.h>    // ctype.h — проверки символов: isdigit, isalpha и др.
#include <time.h>     // time.h — время и рандом: time, srand, rand
#include <unistd.h>   // unistd.h — паузы sleep/usleep (например, в играх)
#include <stdarg.h>   // stdarg.h — функции с переменным числом аргументов
#include <ncurses.h>  // ncurses.h — рисовать в терминале (Ping-Pong / Game of Life)

/*
  Ncurses сильно завязан на терминал. Мы его подключили, но вызывать будем
  аккуратно (или комментировать вызов).
*/

/*---------------------- 2. ОБЩИЕ ПРАВИЛА (define/enum) ---------------------*/

#define FIELD_WIDTH 80   // ширина поля для графика
#define FIELD_HEIGHT 25  // высота поля для графика
#define PI_CONST 3.141592653589793

/* enum = список фиксированных значений, как уровни работников */
typedef enum {
    RANK_TRAINEE,  // стажёр
    RANK_JUNIOR,   // джуниор
    RANK_MIDDLE,   // мидл
    RANK_SENIOR,   // синьор
    RANK_LEAD      // тимлид
} Rank;

/* struct Worker — один сотрудник с несколькими полями */
typedef struct {
    int id;           // табельный номер
    char name[32];    // имя
    double salary;    // зарплата
    Rank rank;        // уровень
} Worker;

/*------------------------ 3. ТИПЫ ДАННЫХ КАК РАБОТНИКИ ---------------------*/
/*
  int    — целый работник (integer)
  double — старший финансист: точная дробная зарплата (double)
  float  — джуниор-финансист: тоже дробная, но меньше точности (float)
  char   — буква/символ (character)
  bool   — да/нет (boolean)
  array  — ряд ячеек одного типа (array)
  pointer — курьер, который хранит АДРЕС (pointer)
*/

/* int-работник: приносит целую сумму */
int give_int_salary(void) {
    int money = 100;
    return money;
}

/* double-работник: приносит точную сумму */
double give_double_salary(void) {
    double money = 123.45;
    return money;
}

/* float-работник (джуниор): менее точная дробная сумма */
float give_float_salary(void) {
    float money = 50.75f;  // суффикс f — тип float
    return money;
}

/* char-работник: приносит один символ (например, оценка A) */
char give_char_grade(void) {
    char grade = 'A';
    return grade;
}

/* bool-работник: сообщает true/false (да/нет) */
bool is_on_time(void) {
    return true;  // сегодня он пришёл вовремя
}

/* void-работник: работает, но зарплату не приносит (нет return) */
void clean_workshop(void) {
    printf("[void worker] Убрал мастерскую, но зарплату наружу не принёс.\n");
}

/*------------------- 4. МАССИВЫ (arrays) И УКАЗАТЕЛИ (pointers) ------------*/
/*
  Массив (array) = как полка с одинаковыми ячейками:
  int a[3] = {1,2,3}; — три "коробки" подряд: a[0], a[1], a[2].

  Указатель (pointer) = курьер, который знает АДРЕС переменной:
  int x; int *p = &x;  — p хранит "где лежит x".
*/

void demo_arrays_and_pointers(void) {
    printf("\n=== Массивы и указатели ===\n");

    int shelf[3] = { 10, 20, 30 };  // массив из 3 целых
    printf("  shelf[0] = %d, shelf[1] = %d, shelf[2] = %d\n",
           shelf[0], shelf[1], shelf[2]);

    int boss_salary = 1000;
    int *p = &boss_salary;          // указатель p хранит адрес boss_salary

    printf("  boss_salary = %d\n", boss_salary);
    *p = 1500;                      // через указатель меняем значение
    printf("  boss_salary после изменения через указатель = %d\n", boss_salary);
}

/*---------------- 5. СТАТИЧЕСКАЯ И ДИНАМИЧЕСКАЯ ПАМЯТЬ ---------------------*/
/*
  static/local/global memory vs dynamic (malloc/free).

  static int counter; — как шкафчик, который живёт всё время программы.
  malloc/free        — создаём и убираем временные шкафчики.
*/

static int global_counter = 0;  // static global — живёт всё время

void demo_static_dynamic(void) {
    printf("\n=== Статическая и динамическая память ===\n");

    static int local_static = 0; // static внутри функции: запоминает значение
    local_static++;
    global_counter++;

    printf("  local_static = %d, global_counter = %d\n",
           local_static, global_counter);

    /* динамическая память (dynamic memory) */
    int *dyn = (int *)malloc(sizeof(int) * 3);
    if (!dyn) {
        printf("  Не удалось выделить память dyn\n");
        return;
    }

    dyn[0] = 1;
    dyn[1] = 2;
    dyn[2] = 3;

    printf("  dyn: %d %d %d\n", dyn[0], dyn[1], dyn[2]);

    free(dyn);  // обязательно освобождаем
}

/*------------------------ 6. УСЛОВИЯ И ЛУПЫ (if / loops) -------------------*/
/*
  Операторы:

  +  -  *  /  %  — арифметика (arithmetic)
  == != < > <= >= — сравнение (comparison)
  && || !        — логика (logical)

  i++  /  ++i  /  i--  /  --i:

  i++  (post-increment)  — сначала использовать i, потом увеличить на 1.
  ++i  (pre-increment)   — сначала увеличить i, потом использовать.
  i--  и --i — аналогично, но уменьшают.

  В цикле for (i = 0; i < n; i++) разницы почти нет, 
  но внутри выражений это важно.
*/

void demo_control_flow(void) {
    printf("\n=== Условия и циклы ===\n");

    int hour = 8;

    if (hour < 9) {
        printf("  Работник ещё дома\n");
    } else if (hour == 9) {
        printf("  Работник только пришёл\n");
    } else {
        printf("  Работник уже работает\n");
    }

    printf("\n  Пример оператора && и ||:\n");
    bool is_rain = true;
    bool has_umbrella = false;

    if (is_rain && !has_umbrella) { // && — И, ! — НЕ
        printf("  Идёт дождь и нет зонта — останусь дома\n");
    } else if (is_rain || has_umbrella) { // || — ИЛИ
        printf("  Есть дождь или есть зонт — можно выйти, но осторожно\n");
    } else {
        printf("  Нет дождя и нет зонта — всё спокойно\n");
    }

    printf("\n  for-loop с i++:\n");
    for (int i = 0; i < 3; i++) { /* здесь i++ = i = i + 1 после тела цикла */
        printf("    задача #%d\n", i);  // сначала печатаем, потом увеличиваем
    }

    printf("\n  Демонстрация разницы i++ и ++i внутри выражения:\n");
    int a = 0;
    int b = a++; // b = 0, потом a становится 1
    printf("    после b = a++: a = %d, b = %d\n", a, b);

    a = 0;
    int c = ++a; // сначала a = 1, потом c = 1
    printf("    после c = ++a: a = %d, c = %d\n", a, c);

    printf("\n  while-loop:\n");
    int t = 3;
    while (t > 0) {
        printf("    осталось задач: %d\n", t);
        t--;  // уменьшили t на 1 (t = t - 1)
    }

    printf("\n  do-while-loop:\n");
    int coffee = 0;
    do {
        printf("    работник делает хотя бы один глоток кофе\n");
        coffee++;
    } while (coffee < 1);
}

/*--------------------------- 7. ДИНАМИЧЕСКАЯ ПАМЯТЬ ------------------------*/

void demo_malloc_free(void) {
    printf("\n=== malloc/free и массив ===\n");

    int n = 5;
    int *arr = (int *)malloc(sizeof(int) * n); // выделили массив из n int
    if (!arr) {
        printf("  ошибка malloc\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        arr[i] = (i + 1) * 10;
    }

    printf("  arr: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    free(arr); // освободили
}

/*--------------------------- 8. СТЕК (Stack) -------------------------------*/
/*
  Стек (stack) = стопка листочков. Можно положить сверху (push) и
  снять сверху (pop). В задачах с RPN мы так хранили числа.
*/

typedef struct {
    double data[16];
    int size;
} Stack;

void stack_init(Stack *s) {
    s->size = 0;
}

bool stack_push(Stack *s, double v) {
    if (s->size >= 16) return false;
    s->data[s->size] = v;
    s->size++;
    return true;
}

bool stack_pop(Stack *s, double *out) {
    if (s->size == 0) return false;
    s->size--;
    *out = s->data[s->size];
    return true;
}

void demo_stack(void) {
    printf("\n=== Стек ===\n");
    Stack st;
    stack_init(&st);

    stack_push(&st, 10.0);
    stack_push(&st, 20.0);
    stack_push(&st, 30.0);

    double x = 0.0;
    while (stack_pop(&st, &x)) {
        printf("  сняли со стека: %.2f\n", x);
    }
}

/*----------------- 9. ПРОСТОЙ ЛЕКСЕР (lexer) И RPN (калькулятор) -----------*/
/*
  Лексер (lexer) = работник, который читает строку и разбивает её
  на токены (tokens): числа, символ x, знаки и т.д.

  Здесь — очень упрощённая версия: либо "x", либо число.
*/

typedef enum {
    TOK_SIMPLE_NUM,
    TOK_SIMPLE_X
} SimpleTokenKind;

typedef struct {
    SimpleTokenKind kind;
    double value;
} SimpleToken;

bool simple_lexer(const char *expr, SimpleToken *out) {
    /* если строка ровно "x" */
    if (expr[0] == 'x' && expr[1] == '\0') {
        out->kind = TOK_SIMPLE_X;
        out->value = 0.0;
        return true;
    }

    /* пробуем прочитать число из строки */
    double v = 0.0;
    if (sscanf(expr, "%lf", &v) == 1) {
        out->kind = TOK_SIMPLE_NUM;
        out->value = v;
        return true;
    }

    return false; // ничего не поняли
}

/*
  Простая "RPN" (на самом деле просто eval одного токена):
  если токен — x, возвращаем x; если число — число.
*/

bool simple_eval(const SimpleToken *t, double x, double *out) {
    if (t->kind == TOK_SIMPLE_X) {
        *out = x;
        return true;
    }
    if (t->kind == TOK_SIMPLE_NUM) {
        *out = t->value;
        return true;
    }
    return false;
}

void demo_lexer_rpn(void) {
    printf("\n=== Lexer + простейший RPN ===\n");

    const char *expr = "x";
    SimpleToken tok;
    if (!simple_lexer(expr, &tok)) {
        printf("  лексер не понял выражение\n");
        return;
    }

    double y = 0.0;
    if (simple_eval(&tok, 2.5, &y)) {
        printf("  при x=2.5 получили y=%.2f\n", y);
    } else {
        printf("  не смогли вычислить\n");
    }
}

/*--------------------------- 10. ГРАФИК (graph) ----------------------------*/
/*
  В реальном проекте мы рисовали график функции на поле 25x80
  звездочками '*', а остальное заполняли '.'.

  Здесь покажем мини-пример — поле 5x10 и одна точка.
*/

void demo_graph_point(void) {
    printf("\n=== График: одна точка ===\n");
    char field[5][10];
    int y, x;

    for (y = 0; y < 5; y++) {
        for (x = 0; x < 10; x++) {
            field[y][x] = '.';
        }
    }

    int px = 5;
    int py = 2;
    field[py][px] = '*'; // ставим звёздочку

    for (y = 0; y < 5; y++) {
        for (x = 0; x < 10; x++) {
            putchar(field[y][x]);
        }
        putchar('\n');
    }
}

/*----------------- 11. ФАЙЛЫ, ШИФРОВАНИЕ, ИЗМЕНЕНИЕ ФАЙЛА ------------------*/
/*
  FILE, fopen, fclose, fgetc, fputc — работники по работе с файлами.
  Здесь простой пример: "шифрование" (encryption) —
  смещаем каждый символ на +1 в ASCII (a -> b, b -> c...).
*/

bool encrypt_file(const char *in_name, const char *out_name) {
    FILE *in = fopen(in_name, "r");
    if (!in) {
        printf("  не удалось открыть входной файл %s\n", in_name);
        return false;
    }

    FILE *out = fopen(out_name, "w");
    if (!out) {
        printf("  не удалось открыть выходной файл %s\n", out_name);
        fclose(in);
        return false;
    }

    int ch;
    while ((ch = fgetc(in)) != EOF) {
        /* простейший "шифр": каждый символ -> следующий */
        fputc(ch + 1, out);
    }

    fclose(in);
    fclose(out);
    return true;
}

/*------------------- 12. СОРТИРОВКА И БИНАРНЫЙ ПОИСК -----------------------*/
/*
  В заданиях по бинарникам мы сортировали массивы чисел.

  Здесь:
  - bubble_sort: простая сортировка (как работник, который многократно
    проходит по списку и меняет местами элементы).
  - binary_search: бинарный поиск — делит массив пополам.
*/

void bubble_sort(int *a, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (a[j] > a[j + 1]) {
                int tmp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = tmp;
            }
        }
    }
}

int binary_search(const int *a, int n, int target) {
    int left = 0;
    int right = n - 1;

    while (left <= right) {
        int mid = (left + right) / 2;
        if (a[mid] == target) return mid;
        if (a[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

void demo_sort_search(void) {
    printf("\n=== Сортировка и бинарный поиск ===\n");

    int nums[5] = { 30, 10, 50, 20, 40 };
    bubble_sort(nums, 5);

    printf("  отсортировано: ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", nums[i]);
    }
    printf("\n");

    int idx = binary_search(nums, 5, 20);
    printf("  поиск 20 -> индекс = %d\n", idx);
}

/*------------------------- 13. Ncurses мини-демо ---------------------------*/
/*
  В играх типа Ping-Pong / Game of Life мы с помощью ncurses рисовали в терминале.
  Здесь — микропример. Лучше не вызывать в автоматических тестах,
  но в реальном терминале это покажет текст в "режиме ncurses".
*/

void demo_ncurses(void) {
    initscr();            // запускаем ncurses
    printw("Ncurses: Hello!\n");
    refresh();            // обновить экран
    getch();              // ждём нажатие клавиши
    endwin();             // выходим из ncurses
}

/*---------------------- 14. DEVOPS / ПРОВЕРКИ / UBUNTU ---------------------*/
/*
  Это не код, а важные заметки по работе с проектами.

  1) Компиляция (compile) с правильными флагами:
     gcc -std=c11 -Wall -Wextra -Werror file.c -o prog

  2) Статический анализ (static analysis) — cppcheck:
     cppcheck --enable=all --suppress=missingIncludeSystem src/file.c

  3) Проверка памяти (memory) — valgrind:
     gcc -std=c11 -Wall -Wextra -Werror -g file.c -o prog
     valgrind --tool=memcheck --leak-check=yes ./prog

  4) AddressSanitizer (sanitize):
     gcc -std=c11 -Wall -Wextra -Werror -fsanitize=address -g file.c -o prog

  5) Стиль кода (style) — clang-format:
     clang-format -i file.c   (исправить)
     clang-format -n file.c   (только проверить)

  6) Ubuntu / WSL / Git:
     - В Windows ставим WSL: "wsl --install" в PowerShell (админ).
     - Ставим Ubuntu из Microsoft Store.
     - Внутри Ubuntu:
         sudo apt update
         sudo apt install build-essential git valgrind cppcheck clang-format
     - Git:
         git clone ...
         git status
         git add .
         git commit -m "..."
         git push

  Всё это — отдел "контроля качества кода":
  они не меняют логику программы, но следят, чтобы она была:
  - корректной,
  - безопасной,
  - аккуратной.
*/

/*------------------------------- 15. MAIN (шеф) ----------------------------*/
/*
  Шеф (main) вызывает всех работников/отделы по очереди, смотрит,
  кто что приносит и как работает.
*/

int main(void) {
    printf("=== Начало рабочего дня в мастерской кода ===\n\n");

    printf("[1] Работники с разной зарплатой (типы данных):\n");
    int s_int = give_int_salary();
    double s_double = give_double_salary();
    float s_float = give_float_salary();
    char grade = give_char_grade();
    bool on_time = is_on_time();

    printf("  int  salary: %d\n", s_int);
    printf("  double salary: %.2f\n", s_double);
    printf("  float salary: %.2f\n", s_float);
    printf("  char grade: %c\n", grade);
    printf("  bool on_time: %s\n", on_time ? "true" : "false");
    clean_workshop();

    printf("\n[2] Массивы и указатели:\n");
    demo_arrays_and_pointers();

    printf("\n[3] Условия, операторы и циклы:\n");
    demo_control_flow();

    printf("\n[4] Статическая и динамическая память:\n");
    demo_static_dynamic();

    printf("\n[5] malloc/free и динамический массив:\n");
    demo_malloc_free();

    printf("\n[6] Стек:\n");
    demo_stack();

    printf("\n[7] Лексер и RPN (упрощённо):\n");
    demo_lexer_rpn();

    printf("\n[8] Мини-график (одна точка):\n");
    demo_graph_point();

    printf("\n[9] Сортировка и бинарный поиск:\n");
    demo_sort_search();

    printf("\n[10] Шифрование файла (пример файла):\n");
    printf("  (в реальном запуске можно сделать encrypt_file(\"in.txt\",\"out.txt\"))\n");
    // encrypt_file("input.txt", "output.txt");

    printf("\n[11] Ncurses (игры, рисование в терминале):\n");
    printf("  (в реальном терминале можно вызвать demo_ncurses())\n");
    // demo_ncurses();

    printf("\n=== Конец рабочего дня в мастерской ===\n");
    return 0;
}

/*
===============================================================================
КРАТКИЙ ИТОГ ДЛЯ НОВИЧКА
===============================================================================
1. "Работники"-типы:
   - int    — целое число
   - double — дробное, очень точное
   - float  — дробное, но попроще (джуниор)
   - char   — один символ
   - bool   — да/нет (true/false)
   - array  — несколько значений подряд (а[0], а[1], а[2]…)
   - pointer — хранит АДРЕС другой переменной

2. Функции:
   - с типом (int/double/float/char/bool) — обязаны вернуть значение (return).
   - с типом void — ничего не возвращают, просто делают действие.

3. Операторы:
   - +, -, *, /, %        — обычная математика
   - ==, !=, <, >, <=, >= — сравнение
   - &&, ||, !            — логика (и, или, не)
   - i++, ++i, i--, --i   — увеличить/уменьшить счётчик на 1
       i++: сначала использовать, потом увеличить
       ++i: сначала увеличить, потом использовать

4. Лупы:
   - for   — повторить N раз
   - while — повторять, пока условие true
   - do-while — выполнить хотя бы один раз, потом проверять

5. Память:
   - static / глобальные — живут всё время программы
   - локальные           — живут внутри функции
   - malloc/free         — взять/освободить динамическую память

6. Стек:
   - кладём значения (push), снимаем сверху (pop)
   - использовали в RPN-калькуляторе

7. Лексер + RPN:
   - лексер читает текст вида "x" или "10" и делает "токены"
   - RPN считает выражение по токенам

8. Файлы:
   - FILE*, fopen, fclose, fgetc, fputc — открыть, читать, писать файл

9. Сортировка и бинарный поиск:
   - bubble_sort — упорядочивает массив
   - binary_search — быстро ищет элемент в отсортированном массиве

10. Ncurses:
   - позволяет рисовать внутри терминала (игры, анимации)

11. DevOps-проверки:
   - gcc + флаги — компиляция с предупреждениями
   - cppcheck, clang-format, valgrind, sanitize — проверка кода и памяти
   - git, Ubuntu/WSL — рабочее окружение

Если ты держишь в голове эту картинку "мастерской", где у каждого типа и 
функции есть роль и своя "зарплата", то разбирать реальные проекты 
становится намного проще.
===============================================================================
*/
