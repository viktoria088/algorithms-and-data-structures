#include <iostream>
#include <cstdlib>
#include <ctime>

struct TQueueItem
{
    int Value;
    TQueueItem *Next;
    TQueueItem *Prev;
};

struct TQueue
{
    TQueueItem *Head;
    TQueueItem *Tail;
};

TQueue InitQueue()
{
    TQueue r;
    r.Head = nullptr;
    r.Tail = nullptr;
    return r;
}

int IsEmpty(const TQueue &Q)
{
    return Q.Head == nullptr;
}

void Enqueue(TQueue &Q, int v)
{
    if (Q.Tail == nullptr)
    {
        Q.Head = new TQueueItem;
        Q.Head->Value = v;
        Q.Head->Next = nullptr;
        Q.Head->Prev = nullptr;
        Q.Tail = Q.Head;
    }
    else
    {
        Q.Tail->Next = new TQueueItem;
        Q.Tail->Next->Value = v;
        Q.Tail->Next->Next = nullptr;
        Q.Tail->Next->Prev = Q.Tail;
        Q.Tail = Q.Tail->Next;
    }
}

int Dequeue(TQueue &Q)
{
    if (IsEmpty(Q))
        return 0;
    int result = Q.Head->Value;
    TQueueItem *t = Q.Head;
    Q.Head = Q.Head->Next;
    delete t;
    if (Q.Head != nullptr)
        Q.Head->Prev = nullptr;
    else
        Q.Tail = nullptr;
    return result;
}

void PrintQueue(TQueue &Q)
{
    TQueue temp = InitQueue();
    while (!IsEmpty(Q))
    {
        int val = Dequeue(Q);
        std::cout << val << " ";
        Enqueue(temp, val);
    }
    std::cout << std::endl;

    while (!IsEmpty(temp))
    {
        Enqueue(Q, Dequeue(temp));
    }
}

int Contains(TQueue &Q, int val)
{
    TQueue temp = InitQueue();
    int found = 0;

    while (!IsEmpty(Q))
    {
        int item = Dequeue(Q);
        if (item == val)
        {
            found = 1;
        }
        Enqueue(temp, item);
    }

    while (!IsEmpty(temp))
    {
        Enqueue(Q, Dequeue(temp));
    }

    return found;
}

TQueue MergeUnique(TQueue &Q1, TQueue &Q2)
{
    TQueue Result = InitQueue();
    TQueue temp = InitQueue();

    while (!IsEmpty(Q1))
    {
        int val = Dequeue(Q1);
        if (!Contains(Result, val))
        {
            Enqueue(Result, val);
        }
        Enqueue(temp, val);
    }
    while (!IsEmpty(temp))
    {
        Enqueue(Q1, Dequeue(temp));
    }

    while (!IsEmpty(Q2))
    {
        int val = Dequeue(Q2);
        if (!Contains(Result, val))
        {
            Enqueue(Result, val);
        }
        Enqueue(temp, val);
    }
    while (!IsEmpty(temp))
    {
        Enqueue(Q2, Dequeue(temp));
    }

    return Result;
}

void DestroyQueue(TQueue &Q)
{
    while (!IsEmpty(Q))
    {
        Dequeue(Q);
    }
}

void FillQueue(TQueue &Q, const char *name)
{
    int choice, n;
    std::cout << "спосіб заповнення для " << name << " (1 - випадково, 2 - вручну): ";
    std::cin >> choice;

    std::cout << "введіть кількість елементів: ";
    std::cin >> n;

    if (choice == 1)
    {
        for (int i = 0; i < n; i++)
        {
            Enqueue(Q, rand() % 20);
        }
    }
    else
    {
        std::cout << "введіть " << n << " елементів: ";
        for (int i = 0; i < n; i++)
        {
            int val;
            std::cin >> val;
            Enqueue(Q, val);
        }
    }
}

int main()
{
    srand(time(0));

    TQueue Queue1 = InitQueue();
    TQueue Queue2 = InitQueue();

    FillQueue(Queue1, "queue1");
    FillQueue(Queue2, "queue2");

    std::cout << "\nqueue1: ";
    PrintQueue(Queue1);

    std::cout << "queue2: ";
    PrintQueue(Queue2);

    TQueue Queue = MergeUnique(Queue1, Queue2);

    std::cout << "сформована queue: ";
    PrintQueue(Queue);

    DestroyQueue(Queue1);
    DestroyQueue(Queue2);
    DestroyQueue(Queue);

    return 0;
}