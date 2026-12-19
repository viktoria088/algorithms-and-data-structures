// варіант 7: випукла оболонка множини точок

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 12
#define MaxCoord 20

struct TPoint
{
    double x, y;
};

double Cross(TPoint A, TPoint B, TPoint C)
{
    return (B.x - A.x) * (C.y - A.y) - (B.y - A.y) * (C.x - A.x);
}

void HullRec(TPoint *S, int n, TPoint P, TPoint Q, TPoint *res, int &cnt)
{
    TPoint *left = (TPoint *)malloc(n * sizeof(TPoint));
    int m = 0;
    int best = -1;
    double bestVal = 0;

    for (int i = 0; i < n; i++)
    {
        double c = Cross(P, Q, S[i]);
        if (c > 0)
        {
            left[m] = S[i];
            if (c > bestVal)
            {
                bestVal = c;
                best = m;
            }
            m++;
        }
    }

    if (m > 0)
    {
        TPoint C = left[best];
        HullRec(left, m, P, C, res, cnt);
        res[cnt++] = C;
        HullRec(left, m, C, Q, res, cnt);
    }
    free(left);
}

int ConvexHull(TPoint *S, int n, TPoint *res)
{
    int cnt = 0;
    if (n == 0)
        return 0;

    int mn = 0, mx = 0;
    for (int i = 1; i < n; i++)
    {
        if (S[i].x < S[mn].x || (S[i].x == S[mn].x && S[i].y < S[mn].y))
            mn = i;
        if (S[i].x > S[mx].x || (S[i].x == S[mx].x && S[i].y > S[mx].y))
            mx = i;
    }
    TPoint A = S[mn], B = S[mx];

    res[cnt++] = A;
    HullRec(S, n, A, B, res, cnt);
    if (mn != mx)
    {
        res[cnt++] = B;
        HullRec(S, n, B, A, res, cnt);
    }
    return cnt;
}

int main()
{
    srand((unsigned)time(NULL));

    TPoint pts[N], hull[N + 2];
    for (int i = 0; i < N; i++)
    {
        pts[i].x = rand() % MaxCoord;
        pts[i].y = rand() % MaxCoord;
    }

    printf("Точки:\n");
    for (int i = 0; i < N; i++)
        printf("(%.0f, %.0f) ", pts[i].x, pts[i].y);
    printf("\n\n");

    int k = ConvexHull(pts, N, hull);

    printf("Випукла оболонка (%d точок, за годинниковою стрілкою):\n", k);
    for (int i = 0; i < k; i++)
        printf("(%.0f, %.0f) ", hull[i].x, hull[i].y);
    printf("\n");
    return 0;
}