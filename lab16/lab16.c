#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <math.h>
#include <time.h>

double* fullelements(double* ptrarray, int n);
int putelements(double* ptrarray, int n);
double* calcelements(double* ptrarray, int n);
double* fullrandom(double* ptrarray, int n);
double* deleteminmax(double* ptrarray, int* size);
double* insertaroundmin(double* ptrarray, int* size, double num);
int randsize(int minsize, int maxsize);
double* buildarrayd(double* a, int na, double* b, int nb, double* c, int nc, int* nd);

int main()
{
    int choice;
    int size, size2;
    double* ptrarray;
    double* resarray;
    double* randarray;
    double* a;
    double* b;
    double* c;
    double* d;
    int na, nb, nc, nd;

    setlocale(LC_ALL, "ru_RU.UTF-8");
    srand((unsigned int)time(NULL));

    do
    {
        printf("\n===== ЛАБОРАТОРНАЯ РАБОТА 16 =====\n");
        printf("1 - Задание 1 (Динамический массив и преобразование из ЛР 14)\n");
        printf("2 - Задание 2 (Вариант 7: удаление min/max и вставка -999 до и после min)\n");
        printf("3 - Задание 3 (ДЗ, Вариант 15: объединение 3 массивов без каждого 4-го элемента)\n");
        printf("0 - Выход\n");
        printf("Выберите пункт: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            printf("\nВведите размер массива: ");
            scanf("%d", &size);

            if (size < 1)
            {
                printf("Ошибка: неверный размер массива\n");
                break;
            }

            ptrarray = (double*)malloc(size * sizeof(double));
            if (ptrarray == NULL)
            {
                puts("error");
                return -1;
            }

            fullelements(ptrarray, size);
            printf("\nИсходный массив:\n");
            putelements(ptrarray, size);

            resarray = calcelements(ptrarray, size);
            if (resarray == NULL)
            {
                puts("error");
                free(ptrarray);
                return -1;
            }

            printf("\nПреобразованный массив (отрицательные обнулены):\n");
            putelements(resarray, size);

            free(ptrarray);
            free(resarray);
            break;

        case 2:
            printf("\nВведите размер массива (не менее 3): ");
            scanf("%d", &size2);

            if (size2 < 3)
            {
                printf("Ошибка: размер должен быть не менее 3\n");
                break;
            }

            randarray = (double*)malloc(size2 * sizeof(double));
            if (randarray == NULL)
            {
                puts("error");
                return -1;
            }

            fullrandom(randarray, size2);
            printf("\nИсходный массив случайных чисел [-1; 1]:\n");
            putelements(randarray, size2);

            randarray = deleteminmax(randarray, &size2);
            if (randarray == NULL)
            {
                puts("error");
                return -1;
            }

            printf("\nМассив после удаления минимального и максимального элементов:\n");
            putelements(randarray, size2);

            randarray = insertaroundmin(randarray, &size2, -999.0);
            if (randarray == NULL)
            {
                puts("error");
                return -1;
            }

            printf("\nМассив после вставки -999 до и после минимального элемента:\n");
            putelements(randarray, size2);

            free(randarray);
            break;

        case 3:
            na = randsize(10, 50);
            nb = randsize(10, 50);
            nc = randsize(10, 50);

            a = (double*)malloc(na * sizeof(double));
            b = (double*)malloc(nb * sizeof(double));
            c = (double*)malloc(nc * sizeof(double));

            if (a == NULL || b == NULL || c == NULL)
            {
                puts("error");
                free(a);
                free(b);
                free(c);
                return -1;
            }

            fullrandom(a, na);
            fullrandom(b, nb);
            fullrandom(c, nc);

            d = buildarrayd(a, na, b, nb, c, nc, &nd);
            if (d == NULL)
            {
                puts("error");
                free(a);
                free(b);
                free(c);
                return -1;
            }

            printf("\nМассив A (размер %d):\n", na);
            putelements(a, na);

            printf("\nМассив B (размер %d):\n", nb);
            putelements(b, nb);

            printf("\nМассив C (размер %d):\n", nc);
            putelements(c, nc);

            printf("\nИтоговый массив D без каждого 4-го элемента (размер %d):\n", nd);
            putelements(d, nd);

            free(a);
            free(b);
            free(c);
            free(d);
            break;

        case 0:
            printf("Завершение работы.\n");
            break;

        default:
            printf("Ошибка: неверный пункт меню.\n");
            break;
        }
    } while (choice != 0);

    return 0;
}

double* fullelements(double* ptrarray, int n)
{
    int i;
    double x, h;

    h = (n > 1) ? ((2.2 - 0.2) / (n - 1)) : 0.0;
    for (i = 0; i < n; i++)
    {
        x = 0.2 + i * h;
        ptrarray[i] = 1.8 * pow(x, 2) - sin(10.0 * x);
    }
    return ptrarray;
}

int putelements(double* ptrarray, int n)
{
    int i;

    for (i = 0; i < n; i++)
    {
        printf("array[%2d] = %8.4lf\n", i, ptrarray[i]);
    }
    return 0;
}

double* calcelements(double* ptrarray, int n)
{
    int i;
    double* newarray;

    newarray = (double*)malloc(n * sizeof(double));
    if (newarray == NULL)
    {
        return NULL;
    }

    for (i = 0; i < n; i++)
    {
        if (ptrarray[i] < 0.0)
        {
            newarray[i] = 0.0;
        }
        else
        {
            newarray[i] = ptrarray[i];
        }
    }
    return newarray;
}

double* fullrandom(double* ptrarray, int n)
{
    int i;

    for (i = 0; i < n; i++)
    {
        ptrarray[i] = -1.0 + 2.0 * ((double)rand() / RAND_MAX);
    }
    return ptrarray;
}

double* deleteminmax(double* ptrarray, int* size)
{
    int i, j;
    int imin, imax;
    int n;
    double* newptr;

    n = *size;
    if (ptrarray == NULL || n <= 2)
    {
        return ptrarray;
    }

    imin = 0;
    imax = 0;
    for (i = 1; i < n; i++)
    {
        if (ptrarray[i] < ptrarray[imin])
        {
            imin = i;
        }
        if (ptrarray[i] > ptrarray[imax])
        {
            imax = i;
        }
    }

    if (imin == imax)
    {
        imax = (imin == 0) ? 1 : 0;
    }

    j = 0;
    for (i = 0; i < n; i++)
    {
        if (i != imin && i != imax)
        {
            ptrarray[j] = ptrarray[i];
            j++;
        }
    }

    newptr = (double*)realloc(ptrarray, j * sizeof(double));
    if (newptr == NULL)
    {
        return ptrarray;
    }

    *size = j;
    return newptr;
}

double* insertaroundmin(double* ptrarray, int* size, double num)
{
    int i, imin;
    int oldsize, newsize;
    double* newptr;

    oldsize = *size;
    if (ptrarray == NULL || oldsize < 1)
    {
        return ptrarray;
    }

    imin = 0;
    for (i = 1; i < oldsize; i++)
    {
        if (ptrarray[i] < ptrarray[imin])
        {
            imin = i;
        }
    }

    newsize = oldsize + 2;
    newptr = (double*)realloc(ptrarray, newsize * sizeof(double));
    if (newptr == NULL)
    {
        return ptrarray;
    }

    for (i = newsize - 1; i > imin + 2; i--)
    {
        newptr[i] = newptr[i - 2];
    }

    newptr[imin + 2] = num;
    newptr[imin + 1] = newptr[imin];
    newptr[imin] = num;

    *size = newsize;
    return newptr;
}

int randsize(int minsize, int maxsize)
{
    return minsize + rand() % (maxsize - minsize + 1);
}

double* buildarrayd(double* a, int na, double* b, int nb, double* c, int nc, int* nd)
{
    int i, j;
    int total;
    double* d;

    total = (na - na / 4) + (nb - nb / 4) + (nc - nc / 4);
    d = (double*)malloc(total * sizeof(double));
    if (d == NULL)
    {
        return NULL;
    }

    j = 0;
    for (i = 0; i < na; i++)
    {
        if ((i + 1) % 4 != 0)
        {
            d[j] = a[i];
            j++;
        }
    }

    for (i = 0; i < nb; i++)
    {
        if ((i + 1) % 4 != 0)
        {
            d[j] = b[i];
            j++;
        }
    }

    for (i = 0; i < nc; i++)
    {
        if ((i + 1) % 4 != 0)
        {
            d[j] = c[i];
            j++;
        }
    }

    *nd = j;
    return d;
}