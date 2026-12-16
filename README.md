# Домашние задание к работе номер 16
## Условие Задачи
Сгенерировать три массива со случайными вещественными числами а0, а1, а2, ..., an, b0, b1, b2 ..., bm, с0, с1,с2, ..., сl, количество элементов случайно в интервале от 10 до 50. Реализовать функцию, которая возвращает новый массив. Все 4 массива вывести на экран;
Массив d0, d1, d2, ..., dn, каждый элемент которого определяется по правилу di = max (аi, bi, сi), в случае исчерпания элементов в одном из массивов опять используются его элементы, начиная с 0.
## 1. Алгоритм и блок-схема
### Алгоритм:
1. Начало
2. Объявляем переменные размеров массивов:
- **sizea = 10 + rand() % 41** - размерность массива A;
- **sizeb = 10 + rand() % 41** - размерность массива B;
- **sizec = 10 + rand() % 41** - размерность массива C;
- **sized = 0** - размерность массива D;
3. Объявляем динамические массивы:
- ****double* a = (double*)malloc(sizea * sizeof(double))** - массив A;
- ****double* b = (double*)malloc(sizeb * sizeof(double))** - массив B;
- ****double* c = (double*)malloc(sizec * sizeof(double))** - массив C;
4. Через условие проводим проверку на то, пусти ли массивы или нет;
5. Объявляем первые функции:
- **full_elements(a, sizea)** - функция заполнения массива A;
- **full_elements(b, sizeb)** - функция заполнения массива B;
- **full_elements(c, sizec)** - функция заполнения массива C;
6. Через условие проводим проверку на то, равен ли массив 0 или же его размер равен 0;
7. Объявляем вторые функции:
- **put_elements(a, sizea)** - Функция вывода массива A;
- **put_elements(b, sizeb)** - Функция вывода массива B;
- **put_elements(c, sizec)** - Функция вывода массива C;
8. Освобождаем память от массивов через free();
9. Приравниваем массивы к NULL (пустоте);
10. Конец.
### Блок-схемы:
## Полностью программа
![diagram](https://github.com/ArtificialEntity/Lab_16/blob/main/Lab_16_diagram.png)
## Функция full_elements(double* ptr_array, int size)
![diagram1](https://github.com/ArtificialEntity/Lab_16/blob/main/Lab_16_diagram_1.png)
## Функция put_elements(double* ptr_array, int size)
![diagram2](https://github.com/ArtificialEntity/Lab_16/blob/main/Lab_16_diagram_2.png)
## Функция calc_array(double* a, int size_a, double* b, int size_b, double* c, int size_c, int* size_d)
![diagram3](https://github.com/ArtificialEntity/Lab_16/blob/main/Lab_16_diagram_3.png)
## 2. Реализация программы
```﻿c
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>

double* full_elements(double* ptr_array, int size);
int put_elements(double* ptr_array, int size);
double* calc_array(double* a, int size_a, double* b, int size_b, double* c, int size_c, int* size_d);

int main() 
{
    setlocale(LC_CTYPE, "RUS");

    srand((unsigned int)time(NULL));

    int sizea = 10 + rand() % 41;
    int sizeb = 10 + rand() % 41;
    int sizec = 10 + rand() % 41;
    int sized = 0;

    double* a = (double*)malloc(sizea * sizeof(double));
    double* b = (double*)malloc(sizeb * sizeof(double));
    double* c = (double*)malloc(sizec * sizeof(double));

    if (a == NULL || b == NULL || c == NULL) 
    {
        puts("Ошибка");

        if (a) free(a);

        if (b) free(b);

        if (c) free(c);

        return -1;
    }

    full_elements(a, sizea);
    full_elements(b, sizeb);
    full_elements(c, sizec);

    double* d = calc_array(a, sizea, b, sizeb, c, sizec, &sized);

    if (d == NULL && sized > 0) 
    {
        puts("Ошибка");

        free(a); free(b); free(c);

        a = b = c = NULL;

        return -1;
    }

    printf("\nМассив A:\n");
    put_elements(a, sizea);

    printf("\nМассив B:\n");
    put_elements(b, sizeb);

    printf("\nМассив C:\n");
    put_elements(c, sizec);

    printf("\nМассив D:\n");
    put_elements(d, sized);

    free(a);
    free(b);
    free(c);
    free(d);

    a = b = c = d = NULL;

    return 0;
}

double* full_elements(double* ptr_array, int size) 
{
    for (int i = 0; i < size; i++) 
    {
        ptr_array[i] = rand() % 1001;
    }
    return ptr_array;
}

int put_elements(double* ptr_array, int size) 
{
    for (int i = 0; i < size; i++) 
    {
        printf("array[%d] = %.2lf\n", i, ptr_array[i]);
    }
    return size;
}

double* calc_array(double* a, int size_a, double* b, int size_b, double* c, int size_c, int* size_d)
{
    int max_size = size_a;

    if (size_b > max_size) 
    {
        max_size = size_b;
    }
    if (size_c > max_size) 
    {
        max_size = size_c;
    }

    *size_d = max_size;

    if (max_size == 0) 
    {
        return NULL;
    }

    double* d = (double*)malloc(max_size * sizeof(double));

    if (d == NULL)
    {
        return NULL;
    }

    for (int i = 0; i < max_size; i++)
    {
        double ai = a[i % size_a];

        double bi = b[i % size_b];

        double ci = c[i % size_c];

        double m = ai;

        if (bi > m)
        {
            m = bi;
        }

        if (ci > m)
        {
            m = ci;
        }

        d[i] = m;
    }

    return d;
}
```
## 3. Результаты работы программы
Пример:
```
Массив A:
array[0] = 740.00
array[1] = 753.00
array[2] = 263.00
array[3] = 808.00
array[4] = 55.00
array[5] = 102.00
array[6] = 785.00
array[7] = 249.00
array[8] = 35.00
array[9] = 635.00
array[10] = 696.00
array[11] = 102.00
array[12] = 724.00
array[13] = 110.00
array[14] = 847.00
array[15] = 842.00
array[16] = 157.00
array[17] = 26.00
array[18] = 704.00
array[19] = 909.00
array[20] = 679.00

Массив B:
array[0] = 356.00
array[1] = 158.00
array[2] = 554.00
array[3] = 768.00
array[4] = 28.00
array[5] = 239.00
array[6] = 484.00
array[7] = 860.00
array[8] = 481.00
array[9] = 624.00
array[10] = 584.00
array[11] = 397.00
array[12] = 473.00
array[13] = 876.00
array[14] = 347.00
array[15] = 716.00
array[16] = 380.00
array[17] = 682.00
array[18] = 194.00
array[19] = 148.00
array[20] = 523.00
array[21] = 32.00
array[22] = 886.00
array[23] = 390.00
array[24] = 738.00
array[25] = 16.00
array[26] = 894.00
array[27] = 10.00
array[28] = 353.00
array[29] = 975.00
array[30] = 315.00
array[31] = 10.00

Массив C:
array[0] = 601.00
array[1] = 736.00
array[2] = 177.00
array[3] = 951.00
array[4] = 191.00
array[5] = 896.00
array[6] = 151.00
array[7] = 790.00
array[8] = 157.00
array[9] = 266.00
array[10] = 515.00
array[11] = 199.00
array[12] = 662.00
array[13] = 366.00
array[14] = 347.00
array[15] = 504.00
array[16] = 956.00
array[17] = 711.00
array[18] = 596.00
array[19] = 536.00
array[20] = 539.00
array[21] = 602.00
array[22] = 6.00
array[23] = 572.00

Массив D:
array[0] = 740.00
array[1] = 753.00
array[2] = 554.00
array[3] = 951.00
array[4] = 191.00
array[5] = 896.00
array[6] = 785.00
array[7] = 860.00
array[8] = 481.00
array[9] = 635.00
array[10] = 696.00
array[11] = 397.00
array[12] = 724.00
array[13] = 876.00
array[14] = 847.00
array[15] = 842.00
array[16] = 956.00
array[17] = 711.00
array[18] = 704.00
array[19] = 909.00
array[20] = 679.00
array[21] = 740.00
array[22] = 886.00
array[23] = 572.00
array[24] = 808.00
array[25] = 736.00
array[26] = 894.00
array[27] = 951.00
array[28] = 353.00
array[29] = 975.00
array[30] = 635.00
array[31] = 790.00
```
## 4. Информация о разработчике
Коваленко Вадим Валерьевич, бТИИ-261
