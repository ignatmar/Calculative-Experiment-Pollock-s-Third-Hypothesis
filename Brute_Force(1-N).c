#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_K 5

long long tetra(long long n) { return n * (n + 1) * (n + 2) / 6; }

int main()
{
    clock_t start = clock();

    long long NNN;
    scanf("%lld", &NNN);

    int **reachable = malloc((MAX_K + 1) * sizeof(int *));

    for (int i = 0; i <= MAX_K; i++)
        reachable[i] = calloc(NNN + 1, sizeof(int));

    char *result = calloc(NNN + 1, sizeof(char));

    reachable[0][0] = 1;

    long long tetra_nums[200];
    int tcount = 0;

    for (long long n = 1;; n++)
    {
        long long t = tetra(n);
        if (t > NNN) break;
        tetra_nums[tcount++] = t;
    }

    for (int k = 1; k <= MAX_K; k++)
    {
        for (int i = 0; i <= NNN; i++)
        {
            if (!reachable[k - 1][i]) continue;

            for (int j = 0; j < tcount; j++)
            {
                int next = i + tetra_nums[j];
                if (next <= NNN)
                {
                    reachable[k][next] = 1;
                }
            }
        }
    }

    for (int k = 1; k <= MAX_K; k++)
    {
        for (int i = 0; i <= NNN; i++)
        {
            if (reachable[k][i]) result[i] = 1;
        }
    }

    for (int i = 1; i <= NNN; i++)
    {
        if (result[i] == 0)
        {
            printf("Not representable: %d\n", i);

            clock_t end = clock();
            double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
            printf("Время работы: %.6f секунд\n", time_spent);

            return 0;
        }
    }

    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

    printf("%.6f\n", time_spent);
    fflush(stdout);
    return 0;
}