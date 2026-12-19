#include <iostream>
#include <cstdlib>
#include <ctime>

struct TStack
{
    int Value;
    TStack *Next;
};

int IsEmpty(const TStack *S)
{
    return S == nullptr;
}

void Push(TStack *&S, int v)
{
    if (S == nullptr)
    {
        S = new TStack;
        S->Next = nullptr;
        S->Value = v;
    }
    else
    {
        TStack *t = S;
        S = new TStack;
        S->Next = t;
        S->Value = v;
    }
}

int Pop(TStack *&S)
{
    if (IsEmpty(S))
        return 0;
    int result = S->Value;
    TStack *t = S->Next;
    delete S;
    S = t;
    return result;
}

void PrintStack(TStack *&S)
{
    TStack *temp = nullptr;
    while (!IsEmpty(S))
    {
        int val = Pop(S);
        std::cout << val << " ";
        Push(temp, val);
    }
    std::cout << std::endl;

    while (!IsEmpty(temp))
    {
        Push(S, Pop(temp));
    }
}

int FindMin(TStack *&S)
{
    if (IsEmpty(S))
        return 0;

    TStack *temp = nullptr;
    int minVal = Pop(S);
    Push(temp, minVal);

    while (!IsEmpty(S))
    {
        int val = Pop(S);
        if (val < minVal)
        {
            minVal = val;
        }
        Push(temp, val);
    }

    while (!IsEmpty(temp))
    {
        Push(S, Pop(temp));
    }

    return minVal;
}

void DestroyStack(TStack *&S)
{
    while (!IsEmpty(S))
    {
        Pop(S);
    }
}

void FillStack(TStack *&S)
{
    int choice, n;
    std::cout << "спосіб заповнення стека (1 - випадково, 2 - вручну): ";
    std::cin >> choice;

    std::cout << "введіть кількість елементів: ";
    std::cin >> n;

    if (choice == 1)
    {
        for (int i = 0; i < n; i++)
        {
            Push(S, rand() % 100);
        }
    }
    else
    {
        std::cout << "введіть " << n << " елементів: ";
        for (int i = 0; i < n; i++)
        {
            int val;
            std::cin >> val;
            Push(S, val);
        }
    }
}

int main()
{
    srand(time(0));
    TStack *S = nullptr;

    FillStack(S);

    std::cout << "\nелементи стека: ";
    PrintStack(S);

    if (!IsEmpty(S))
    {
        std::cout << "мінімальний елемент: " << FindMin(S) << std::endl;
    }

    DestroyStack(S);
    return 0;
}