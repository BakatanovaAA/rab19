// Вариант 2. Записать в файл поля структуры "Поезд" (задание 3 работы 18):
// № поезда, пункт и время прибытия, пункт и время отбытия.
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

#define N 10

typedef struct {
    int nomer;
    char otkuda[30];
    int ch_otb, min_otb;
    char kuda[30];
    int ch_prib, min_prib;
} Poezd;

int writefile(char* fname, Poezd* p, int size);

int main()
{
    system("chcp 1251 > nul");
    setlocale(LC_ALL, "Rus");
    Poezd p[N];
    char fname[50];
    int n, i;

    printf("Сколько поездов (от 5 до %d): ", N);
    scanf("%d", &n);
    if (n < 5 || n > N)
    {
        printf("Ошибка: от 5 до %d\n", N);
        return 0;
    }

    for (i = 0; i < n; i++)
    {
        printf("\nПоезд %d\n", i + 1);
        printf("Номер поезда: ");
        scanf("%d", &p[i].nomer);
        printf("Пункт отбытия: ");
        scanf("%29s", p[i].otkuda);
        printf("Время отбытия (часы минуты): ");
        scanf("%d%d", &p[i].ch_otb, &p[i].min_otb);
        printf("Пункт прибытия: ");
        scanf("%29s", p[i].kuda);
        printf("Время прибытия (часы минуты): ");
        scanf("%d%d", &p[i].ch_prib, &p[i].min_prib);
    }

    printf("\nИмя файла: ");
    scanf("%49s", fname);
    if (writefile(fname, p, n) == 0) printf("Ошибка открытия файла для записи\n");
    else printf("Записей в файле %s: %d\n", fname, n);

    return 0;
}

int writefile(char* fname, Poezd* p, int size)
{
    FILE* out;
    int i, ok = 0;
    out = fopen(fname, "wt");
    if (out != NULL)
    {
        for (i = 0; i < size; i++)
            fprintf(out, "Поезд: %4d ; Отбытие: %15s %02d:%02d ; Прибытие: %15s %02d:%02d\n",
                p[i].nomer, p[i].otkuda, p[i].ch_otb, p[i].min_otb,
                p[i].kuda, p[i].ch_prib, p[i].min_prib);
        fclose(out);
        ok = 1;
    }
    return ok;
}
