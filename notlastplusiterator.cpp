
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ListSize 15
#define MaxValue 20

struct TListItem
{
    char Value;
    TListItem *Next;
};

struct TList
{
    TListItem *First;
};

struct TListIterator
{
    TListItem *pointer;
};

TList InitList()
{
    TList r;
    r.First = NULL;
    return r;
}

void AddListItem(TList &List, char val)
{
    if (List.First == NULL)
    {
        List.First = (TListItem *)malloc(sizeof(TListItem));
        List.First->Next = NULL;
        List.First->Value = val;
    }
    else
    {
        TListItem *t = List.First;

        while (t->Next != NULL)
        {
            t = t->Next;
        }

        t->Next = (TListItem *)malloc(sizeof(TListItem));
        t->Next->Next = NULL;
        t->Next->Value = val;
    }
}

void DestroyList(TList &List)
{
    TListItem *t = List.First, *r;

    while (t != NULL)
    {
        r = t->Next;
        free(t);
        t = r;
    }

    List.First = NULL;
}

void PrintList(const TList &List)
{
    TListItem *t = List.First;

    while (t != NULL)
    {
        printf("%d ", t->Value);
        t = t->Next;
    }

    printf("\n");
}

TListIterator InitIterator()
{
    TListIterator r;
    r.pointer = NULL;
    return r;
}

inline int IsValid(TListIterator It)
{
    return It.pointer != NULL;
}

void MoveNext(TListIterator &It)
{
    if (IsValid(It))
        It.pointer = It.pointer->Next;
}

int GetValue(const TListIterator &It)
{
    if (IsValid(It))
        return It.pointer->Value;

    return 0;
}

void SetValue(const TListIterator &It, char v)
{
    if (IsValid(It))
        It.pointer->Value = v;
}

TListIterator GetBegin(TList &L)
{
    TListIterator r;
    r.pointer = L.First;
    return r;
}

void BubbleSortList(TList &List)
{
    if (List.First == NULL)
        return;

    bool swapped;

    do
    {
        swapped = false;

        TListIterator It = GetBegin(List);

        while (IsValid(It) && It.pointer->Next != NULL)
        {
            TListIterator Next = It;
            MoveNext(Next);

            if (GetValue(It) > GetValue(Next))
            {
                char temp = GetValue(It);
                SetValue(It, GetValue(Next));
                SetValue(Next, temp);

                swapped = true;
            }

            MoveNext(It);
        }

    } while (swapped);
}

int main()
{
    srand((unsigned int)time(NULL));

    TList L = InitList();

    for (int i = 0; i < ListSize; i++)
    {
        AddListItem(L, (char)(rand() % MaxValue));
    }

    printf("Початковий список:\n");
    PrintList(L);

    BubbleSortList(L);

    printf("Відсортований список:\n");
    PrintList(L);

    DestroyList(L);

    return 0;
}
