#include <iostream>
#include <cstdlib>
#include <ctime>

#define ArraySize 15
#define MaxValue 20

long long Compares, Swaps;

void GnomeSort(int *a, int n)
{
    int i = 0;
    while (i < n)
    {
        if (i == 0)
            i++;
        else
        {
            Compares++;
            if (a[i] >= a[i - 1])
                i++;
            else
            {
                int t = a[i];
                a[i] = a[i - 1];
                a[i - 1] = t;
                Swaps++;
                i--;
            }
        }
    }
}

void PrintArray(int *a, int n)
{
    for (int i = 0; i < n; i++)
        std::cout << a[i] << " ";
    std::cout << std::endl;
}

void FillArray(int *a, int n, int type)
{
    for (int i = 0; i < n; i++)
    {
        if (type == 0)
            a[i] = rand() % 1000;
        else if (type == 1)
            a[i] = i;
        else
            a[i] = n - i;
    }
}

int main()
{
    srand(time(0));

    int a[ArraySize];
    for (int i = 0; i < ArraySize; i++)
        a[i] = rand() % MaxValue;

    std::cout << "array before: ";
    PrintArray(a, ArraySize);
    GnomeSort(a, ArraySize);
    std::cout << "array after:  ";
    PrintArray(a, ArraySize);

    const char *names[] = {"random", "sorted", "reversed"};
    for (int type = 0; type < 3; type++)
    {
        std::cout << std::endl
                  << names[type] << std::endl;
        std::cout << "n  compares  swaps  time(ms)" << std::endl;
        for (int n = 1000; n <= 16000; n *= 2)
        {
            int *b = new int[n];
            FillArray(b, n, type);
            Compares = Swaps = 0;
            clock_t start = clock();
            GnomeSort(b, n);
            double ms = (clock() - start) * 1000.0 / CLOCKS_PER_SEC;
            std::cout << n << "  " << Compares << "  " << Swaps << "  " << ms << std::endl;
            delete[] b;
        }
    }
    return 0;
}