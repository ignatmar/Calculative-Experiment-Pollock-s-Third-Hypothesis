#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TERMS 5

long long tetra(long long n) { return n * (n + 1) * (n + 2) / 6; }
long long combination[MAX_TERMS];
int is_solution_found = 0;

void search_sum(long long remainder, int terms_used, int total_terms,
                long long *tetra_array, int start_position)
{
    if (is_solution_found) return;

    if (terms_used == total_terms)
    {
        if (remainder == 0) is_solution_found = 1;
        return;
    }

    for (int i = start_position; i >= 0; i--)
    {
        long long current_term = tetra_array[i];

        if (current_term > remainder) continue;

        if (current_term * (total_terms - terms_used) < remainder) break;

        combination[terms_used] = current_term;
        search_sum(remainder - current_term, terms_used + 1, total_terms,
                   tetra_array, i);

        if (is_solution_found) return;
    }
}

int main()
{
    clock_t start_time, end_time;
    double elapsed_time;

    start_time = clock();

    long long target_number;
    // printf("Введите число: ");
    scanf("%lld", &target_number);

    int max_n = (int)cbrt(6.0 * target_number) + 2;
    long long *tetra_array = (long long *)malloc(max_n * sizeof(long long));
    int tetra_count = 0;

    int n = 1;
    long long value;

    while ((value = tetra(n++)) <= target_number)
    {
        tetra_array[tetra_count++] = value;
    }

    int solution_depth = 0;
    for (int depth = 1; depth <= MAX_TERMS; depth++)
    {
        search_sum(target_number, 0, depth, tetra_array, tetra_count - 1);
        if (is_solution_found)
        {
            //solution_depth = depth;
            break;
        }
    }

    if (is_solution_found)
    {
        /*printf("Число %lld разложено на %d слагаемых:\n", target_number,
               solution_depth);
        for (int i = 0; i < solution_depth; i++)
        {
            printf("%lld%s", combination[i],
                   (i == solution_depth - 1 ? "\n" : " + "));
        }*/
    }
    else
    {
        printf("Для %lld решение не найдено в %d слагаемых.\n", target_number,
               MAX_TERMS);
    }

    free(tetra_array);

    end_time = clock();
    elapsed_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    printf("%.6f\n", elapsed_time);
    fflush(stdout);
    return 0;
}
