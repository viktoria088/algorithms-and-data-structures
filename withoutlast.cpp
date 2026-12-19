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

TList InitList()
{
    TList r;
    r.First = NULL;
    return r;
}
void AddListItem(TList &List, char val) // O(n)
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

void BubbleSortList(TList &List)
{
    if (List.First == NULL)
        return;

    bool swapped;
    TListItem *ptr;
    TListItem *lptr = NULL;

    do
    {
        swapped = false;
        ptr = List.First;

        while (ptr->Next != lptr)
        {
            if (ptr->Value > ptr->Next->Value)
            {
                char temp = ptr->Value;
                ptr->Value = ptr->Next->Value;
                ptr->Next->Value = temp;
                swapped = true;
            }
            ptr = ptr->Next;
        }
        lptr = ptr;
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
