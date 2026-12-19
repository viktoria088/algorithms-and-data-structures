#include <stdio.h>
#include <stdlib.h>

#define MAX_LEN 256

struct TListItem
{
    char Value;
    TListItem *Next, *Prev;
};

struct TList
{
    TListItem *First, *Last;
};

TList InitList()
{
    TList r;
    r.First = NULL;
    r.Last = NULL;
    return r;
}

void AddListItem(TList &List, char val)
{
    if (List.First == NULL)
    {
        List.First = (TListItem *)malloc(sizeof(TListItem));
        List.First->Next = NULL;
        List.First->Prev = NULL;
        List.First->Value = val;
        List.Last = List.First;
    }
    else
    {
        List.Last->Next = (TListItem *)malloc(sizeof(TListItem));
        List.Last->Next->Prev = List.Last;
        List.Last->Next->Next = NULL;
        List.Last->Next->Value = val;
        List.Last = List.Last->Next;
    }
}

void RevertCase(TList &List)
{
    TListItem *t = List.First;
    while (t != NULL)
    {
        if (t->Value >= 'a' && t->Value <= 'z')
        {
            t->Value = t->Value - ('a' - 'A');
        }
        else if (t->Value >= 'A' && t->Value <= 'Z')
        {
            t->Value = t->Value + ('a' - 'A');
        }
        t = t->Next;
    }
}

void PrintList(const TList &List)
{
    TListItem *t = List.First;
    while (t != NULL)
    {
        printf("%c", t->Value);
        t = t->Next;
    }
    printf("\n");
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
    List.Last = NULL;
}

int main()
{
    TList L = InitList();
    char buffer[MAX_LEN];

    printf("Введіть рядок тексту: ");
    if (fgets(buffer, sizeof(buffer), stdin) != NULL)
    {
        for (int i = 0; buffer[i] != '\0'; i++)
        {
            if (buffer[i] == '\n')
                continue;
            AddListItem(L, buffer[i]);
        }
    }

    printf("\nПочатковий список:\n");
    PrintList(L);

    RevertCase(L);

    printf("\nСписок після RevertCase:\n");
    PrintList(L);

    DestroyList(L);

    return 0;
}