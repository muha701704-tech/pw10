#include <stdio.h>
#include <stdlib.h>
#include "stringfunc.h"

int compare(const char* a, const char* b)
{
    int i = 0;

    while (a[i] == b[i])
    {
        if (a[i] == '\0')
        {
            return 0;
        }
        i++;
    }

    return 1;
}

/* Задача 1: частота символов.
   Вывод по возрастанию кода символа. */

int task1(void)
{
    int c;
    int a[256] = {0};
    int i;

    c = getchar();

    while (c != EOF)
    {
        a[c]++;
        c = getchar();
    }

    if (ferror(stdin))
    {
        fprintf(stderr, "Read error\n");
        return 1;
    }

    for (i = 0; i < 256; i++)
    {
        if (a[i] > 0)
        {
            if (i == '\n')
            {
                printf("\\n\t%d\n", a[i]);
            }
            else if (i == '\t')
            {
                printf("\\t\t%d\n", a[i]);
            }
            else if (i == '\r')
            {
                printf("\\r\t%d\n", a[i]);
            }
            else
            {
                printf("%c\t%d\n", i, a[i]);
            }
        }
    }

    return 0;
}

/* Задача 2/7: добавление восклицательных знаков.
   Используются строки с LF; любая строка с символами непустая. */

int task2(void)
{
    int c;
    int n = 0;

    c = getchar();

    while (c != EOF)
    {
        if (c == '\n')
        {
            if (n > 0)
            {
                putchar('!');
            }

            putchar('\n');
            n = 0;
        }
        else
        {
            n++;
            putchar(c);
        }

        c = getchar();
    }

    if (ferror(stdin))
    {
        fprintf(stderr, "Read error\n");
        return 1;
    }

    if (n > 0)
    {
        putchar('!');
    }

    return 0;
}

static size_t length(const char* a)
{
    size_t i = 0;

    while (a[i] != '\0')
    {
        i++;
    }

    return i;
}

static void copy(char* a, const char* b)
{
    size_t i = 0;

    while (b[i] != '\0')
    {
        a[i] = b[i];
        i++;
    }

    a[i] = '\0';
}

static int find(const char* a, int c)
{
    size_t i = 0;

    while (a[i] != '\0')
    {
        if ((unsigned char)a[i] == c)
        {
            return 1;
        }

        i++;
    }

    return 0;
}

static int is_space(int c)
{
    return find(" \t\n\r", c);
}

static int is_digit(int c)
{
    return c >= '0' && c <= '9';
}

/* KOI8-R: русские и латинские буквы, включая ё и Ё. */

static int is_letter(int c)
{
    return (c >= 'a' && c <= 'z') ||
           (c >= 'A' && c <= 'Z') ||
           (c >= 192 && c <= 255) ||
           c == 163 || c == 179;
}

static int is_upper(int c)
{
    return (c >= 'A' && c <= 'Z') ||
           (c >= 224 && c <= 255) ||
           c == 179;
}

static int is_word(int c)
{
    if (is_space(c))
    {
        return 0;
    }

    return is_letter(c) || is_digit(c);
}

/* Задача 3/3: поиск самого длинного слова.
   При равной длине сохраняется первое слово. */

int task3(void)
{
    int c;
    size_t n = 0;
    size_t max = 0;
    size_t cap = 0;

    char* a = NULL;
    char* b = NULL;
    char* p;

    while (1)
    {
        c = getchar();

        if (c != EOF && is_word(c))
        {
            if (n + 1 >= cap)
            {
                cap += 1024;
                p = realloc(a, cap);

                if (p == NULL)
                {
                    free(a);
                    free(b);
                    fprintf(stderr, "Memory error\n");
                    return 1;
                }

                a = p;
            }

            a[n] = (char)c;
            n++;
        }
        else
        {
            if (n > 0)
            {
                a[n] = '\0';

                if (length(a) > max)
                {
                    p = realloc(b, n + 1);

                    if (p == NULL)
                    {
                        free(a);
                        free(b);
                        fprintf(stderr, "Memory error\n");
                        return 1;
                    }

                    b = p;
                    copy(b, a);
                    max = n;
                }

                n = 0;
            }

            if (c == EOF)
            {
                break;
            }
        }
    }

    if (ferror(stdin))
    {
        free(a);
        free(b);
        fprintf(stderr, "Read error\n");
        return 1;
    }

    if (b != NULL)
    {
        printf("%s", b);
    }

    putchar('\n');

    free(a);
    free(b);

    return 0;
}

/* Задача 4/5: смена регистра.
   Буквы без пары, цифры и остальные символы не изменяются. */

int task4(void)
{
    int c;

    c = getchar();

    while (c != EOF)
    {
        if (is_letter(c))
        {
            if (is_upper(c))
            {
                if (c == 179)
                {
                    c = 163;
                }
                else if (c >= 'A' && c <= 'Z')
                {
                    c = c + ('a' - 'A');
                }
                else
                {
                    c = c - 32;
                }
            }
            else
            {
                if (c == 163)
                {
                    c = 179;
                }
                else if (c >= 'a' && c <= 'z')
                {
                    c = c - ('a' - 'A');
                }
                else
                {
                    c = c + 32;
                }
            }
        }

        putchar(c);
        c = getchar();
    }

    if (ferror(stdin))
    {
        fprintf(stderr, "Read error\n");
        return 1;
    }

    return 0;
}
