#include <iostream>
#include <cstdlib>
#include <ctime>

#define TreeSize 15
#define MaxValue 20

struct TTree
{
    double Value;
    TTree *Left, *Right;
};

void AddTreeItem(TTree *&T, double v)
{
    if (!T)
    {
        T = new TTree;
        T->Left = T->Right = nullptr;
        T->Value = v;
    }
    else if (v < T->Value)
        AddTreeItem(T->Left, v);
    else
        AddTreeItem(T->Right, v);
}

void DestroyTree(TTree *&T)
{
    if (T != nullptr)
    {
        DestroyTree(T->Left);
        DestroyTree(T->Right);
        delete T;
        T = nullptr;
    }
}

void PreOrderLeft(TTree *T)
{
    if (T != nullptr)
    {
        std::cout << T->Value << " ";
        PreOrderLeft(T->Left);
        PreOrderLeft(T->Right);
    }
}

void InOrderLeft(TTree *T)
{
    if (T != nullptr)
    {
        InOrderLeft(T->Left);
        std::cout << T->Value << " ";
        InOrderLeft(T->Right);
    }
}

void PostOrderLeft(TTree *T)
{
    if (T != nullptr)
    {
        PostOrderLeft(T->Left);
        PostOrderLeft(T->Right);
        std::cout << T->Value << " ";
    }
}

void PreOrderRight(TTree *T)
{
    if (T != nullptr)
    {
        std::cout << T->Value << " ";
        PreOrderRight(T->Right);
        PreOrderRight(T->Left);
    }
}

void InOrderRight(TTree *T)
{
    if (T != nullptr)
    {
        InOrderRight(T->Right);
        std::cout << T->Value << " ";
        InOrderRight(T->Left);
    }
}

void PostOrderRight(TTree *T)
{
    if (T != nullptr)
    {
        PostOrderRight(T->Right);
        PostOrderRight(T->Left);
        std::cout << T->Value << " ";
    }
}

int MaxDepth(TTree *T)
{
    if (T == nullptr)
        return -1;
    int l = MaxDepth(T->Left);
    int r = MaxDepth(T->Right);
    return (l > r ? l : r) + 1;
}

int main()
{
    srand(time(0));

    TTree *T = nullptr;

    std::cout << "numbers: ";
    for (int i = 0; i < TreeSize; i++)
    {
        double k = (rand() % (MaxValue * 10)) / 10.0;
        AddTreeItem(T, k);
        std::cout << k << " ";
    }

    std::cout << std::endl
              << "left pre-order:   ";
    PreOrderLeft(T);
    std::cout << std::endl
              << "left in-order:    ";
    InOrderLeft(T);
    std::cout << std::endl
              << "left post-order:  ";
    PostOrderLeft(T);

    std::cout << std::endl
              << "right pre-order:  ";
    PreOrderRight(T);
    std::cout << std::endl
              << "right in-order:   ";
    InOrderRight(T);
    std::cout << std::endl
              << "right post-order: ";
    PostOrderRight(T);

    std::cout << std::endl
              << "max depth: " << MaxDepth(T) << std::endl;

    DestroyTree(T);
    if (T == nullptr)
        std::cout << "tree is empty" << std::endl;

    return 0;
}