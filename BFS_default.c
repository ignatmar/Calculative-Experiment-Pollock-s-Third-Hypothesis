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
    // printf("Введите число: ");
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

    for (long long i = 0; i <= number; i++)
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
            if (next <= number && dist[next] > dist[cur] + 1)
            {
                dist[next] = dist[cur] + 1;
                prev[next] = cur;
                queue[tail++] = next;

                if (next == number)
                {
                    head = tail;
                    break;
                }
            }
        }
    }

    if (dist[number] > 5)
    {
        printf("Больше 5 слагаемых\n", number);
    }
    else
    {

        long long *path = (long long *)malloc(dist[number] * sizeof(long long));
        long long temp = number;
        int idx = 0;
        while (temp > 0)
        {
            int p = prev[temp];
            path[idx++] = temp - p;
            temp = p;
        }
        /*
        printf("слагаемые: ");
        for (int i = idx - 1; i >= 0; i--)
        {
            printf("%d ", path[i]);
        }
        printf("\n");
        */
        free(path);
    }

    free(tetra_nums);
    free(dist);
    free(prev);
    free(queue);

    end = clock();
    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    // printf("\nВремя выполнения: %.6f секунд\n", cpu_time_used);
    printf("%.6f\n", cpu_time_used);
    fflush(stdout);
    return 0;
}
