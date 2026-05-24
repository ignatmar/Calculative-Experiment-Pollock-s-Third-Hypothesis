#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TERMS 5

long long tetra(long long n) { return n * (n + 1) * (n + 2) / 6; }

typedef struct
{
    int value;
    int depth;
} Node;

int check(int N, long long *tetra_nums, int tcount)
{
    char *visited_start = calloc(N + 1, 1);
    char *visited_end = calloc(N + 1, 1);

    Node *qs = malloc((N + 1) * sizeof(Node));
    Node *qe = malloc((N + 1) * sizeof(Node));

    int hs = 0, ts = 0;
    int he = 0, te = 0;

    qs[ts++] = (Node){0, 0};
    qe[te++] = (Node){N, 0};

    visited_start[0] = 1;
    visited_end[N] = 1;

    int found = 0;

    while (hs < ts && he < te)
    {
        Node a = qs[hs++];

        if (a.depth < 3)
        {
            for (int i = 0; i < tcount; i++)
            {
                int nx = a.value + tetra_nums[i];
                if (nx > N) break;

                if (visited_end[nx])
                {
                    found = 1;
                    goto end;
                }

                if (!visited_start[nx])
                {
                    visited_start[nx] = 1;
                    qs[ts++] = (Node){nx, a.depth + 1};
                }
            }
        }

        Node b = qe[he++];

        if (b.depth < 2)
        {
            for (int i = 0; i < tcount; i++)
            {
                int nx = b.value - tetra_nums[i];
                if (nx < 0) continue;

                if (visited_start[nx])
                {
                    found = 1;
                    goto end;
                }

                if (!visited_end[nx])
                {
                    visited_end[nx] = 1;
                    qe[te++] = (Node){nx, b.depth + 1};
                }
            }
        }
    }

end:
    free(visited_start);
    free(visited_end);
    free(qs);
    free(qe);

    return found;
}

int main()
{
    clock_t start = clock();

    int LIMIT;
    scanf("%d", &LIMIT);

    long long tetra_nums[200];
    int tcount = 0;

    for (long long n = 1;; n++)
    {
        long long t = tetra(n);
        if (t > LIMIT) break;
        tetra_nums[tcount++] = t;
    }

    for (int i = 1; i <= LIMIT; i++)
    {
        if (!check(i, tetra_nums, tcount))
        {
            printf("NO: %d\n", i);
            return 0;
        }
    }

    clock_t end = clock();
    printf("%.6f\n", (double)(end - start) / CLOCKS_PER_SEC);

    return 0;
}