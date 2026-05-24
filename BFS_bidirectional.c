#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX_TERMS 5

long long tetra(long long n) { return n * (n + 1) * (n + 2) / 6; }

typedef struct
{
    int value;
    int depth;
} Node;

int main()
{
    clock_t start = clock();

    int N;
    scanf("%d", &N);

    int *tetra_nums = malloc((int)cbrt((double)N * 6) * 4);
    int tcount = 0;

    for (long long n = 1;; n++)
    {
        long long t = tetra(n);
        if (t > N) break;
        tetra_nums[tcount++] = t;
    }

    char *visited_start = calloc(N + 1, sizeof(char));
    char *visited_end = calloc(N + 1, sizeof(char));

    Node *queue_start = malloc((N + 1) * sizeof(Node));
    Node *queue_end = malloc((N + 1) * sizeof(Node));

    int hs = 0, ts = 0;
    int he = 0, te = 0;

    queue_start[ts++] = (Node){0, 0};
    visited_start[0] = 1;

    queue_end[te++] = (Node){N, 0};
    visited_end[N] = 1;

    int found = 0;

    while (hs < ts && he < te)
    {
        Node cur1 = queue_start[hs++];

        if (cur1.depth < 3)
        {
            for (int i = 0; i < tcount; i++)
            {
                int next = cur1.value + tetra_nums[i];

                if (next > N) break;

                if (visited_end[next])
                {
                    found = 1;
                    goto finish;
                }

                if (!visited_start[next])
                {
                    visited_start[next] = 1;
                    queue_start[ts++] = (Node){next, cur1.depth + 1};
                }
            }
        }

        Node cur2 = queue_end[he++];

        if (cur2.depth < 2)
        {
            for (int i = 0; i < tcount; i++)
            {
                int next = cur2.value - tetra_nums[i];

                if (next < 0) continue;

                if (visited_start[next])
                {
                    found = 1;
                    goto finish;
                }

                if (!visited_end[next])
                {
                    visited_end[next] = 1;
                    queue_end[te++] = (Node){next, cur2.depth + 1};
                }
            }
        }
    }

finish:

    if (!found) printf("NO\n");

    clock_t end = clock();

    printf("%.6f\n", (double)(end - start) / CLOCKS_PER_SEC);

    free(visited_start);
    free(visited_end);
    free(queue_start);
    free(queue_end);

    return 0;
}