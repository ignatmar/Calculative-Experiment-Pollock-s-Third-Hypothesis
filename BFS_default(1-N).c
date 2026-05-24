#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

long long tetra(int n) { return n * (n + 1) * (n + 2) / 6; }

int main()
{
    clock_t start, end;
    double cpu_time_used;
    start = clock();

    long long number;
    scanf("%lld", &number);
    int max_n = (int)cbrt(6.0 * number) + 2;
    int tetra_count = 0;
    long long *tetra_nums = (long long *)malloc(max_n * sizeof(long long));
    for (int n = 1; tetra(n) <= number; n++)
    {
        tetra_nums[tetra_count++] = tetra(n);
    }

    int *dist = (int *)malloc((number + 1) * sizeof(int));
    long long *prev = (long long *)malloc((number + 1) * sizeof(long long));
    long long *queue = (long long *)malloc((number + 1) * sizeof(long long));

    for (long long N = 1; N <= number; N++)
    {
        for (long long i = 0; i <= N; i++)
        {
            dist[i] = 1000;
            prev[i] = -1;
        }

        dist[0] = 0;
        long long head = 0, tail = 0;
        queue[tail++] = 0;

        while (head < tail)
        {
            long long cur = queue[head++];

            if (dist[cur] >= 5) continue;

            for (int i = 0; i < tetra_count; i++)
            {
                long long next = cur + tetra_nums[i];
                if (next <= N && dist[next] > dist[cur] + 1)
                {
                    dist[next] = dist[cur] + 1;
                    prev[next] = cur;
                    queue[tail++] = next;

                    if (next == N)
                    {
                        head = tail;
                        break;
                    }
                }
            }
        }

        if (dist[N] > 5)
        {
            printf("Больше 5 слагаемых\n", N);
        }
        else
        {
            if (N % (number / 10) == 0)
            {
                // printf("%lld\n", N);
            }
        }
    }

    free(tetra_nums);
    free(dist);
    free(prev);
    free(queue);

    end = clock();
    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("%.6f\n", cpu_time_used);
    fflush(stdout);
    return 0;
}
