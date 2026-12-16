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