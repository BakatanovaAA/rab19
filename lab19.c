#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>

int func_zapis(char* fname, char* mode, double x);
double f(double x);
int func_tabul(char* fname, char* mode, double a, double b, double h);

int main()
{
    setlocale(LC_ALL, "Rus");
    setlocale(LC_NUMERIC, "C");
    double a, b, h;
    int choice, kol = 0;

    printf("Задание 1\n");
    if (func_zapis("number.txt", "wt", 5) == 0 || func_zapis("number.txt", "at", 12.56) == 0)
        printf("Ошибка открытия файла для записи\n");
    else printf("Числа 5 и 12.56 записаны в number.txt\n");

    printf("\nЗадание 2\n");
    printf("F(x) = x^2 + sin(5x)\n");
    printf("Введите a, b, h: ");
    scanf("%lf%lf%lf", &a, &b, &h);
    if (h <= 0 || a > b)
    {
        printf("Ошибка: нужно h > 0 и a <= b\n");
        return 0;
    }
    printf("1 - запись в новый файл\n");
    printf("2 - дозапись в существующий\n");
    printf("Ваш выбор: ");
    scanf("%d", &choice);
    if (choice == 1 || choice == 2)
    {
        if (choice == 1) kol = func_tabul("temp.txt", "wt", a, b, h);
        else kol = func_tabul("temp.txt", "at", a, b, h);
        if (kol == 0) printf("Ошибка открытия файла для записи\n");
        else printf("В temp.txt записано строк: %d\n", kol);
    }
    else printf("Нет такого пункта\n");

    return 0;
}

int func_zapis(char* fname, char* mode, double x)
{
    FILE* out;
    int ok = 0;
    out = fopen(fname, mode);
    if (out != NULL)
    {
        fprintf(out, "%g\n", x);
        fclose(out);
        ok = 1;
    }
    return ok;
}

double f(double x)
{
    return x * x + sin(5 * x);
}

int func_tabul(char* fname, char* mode, double a, double b, double h)
{
    FILE* out;
    double x;
    int i = 0;
    out = fopen(fname, mode);
    if (out != NULL)
    {
        x = a;
        while (x <= b + h / 2)
        {
            fprintf(out, "%.3lf %.3lf\n", x, f(x));
            i++;
            x = a + i * h;
        }
        fclose(out);
    }
    return i;
}
