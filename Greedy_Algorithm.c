#include <stdio.h>

int main()
{
    int number;
    scanf("%d", &number);

    int sum = 0;
    int count = 0;
    int buffer[5];
    while (sum != number)
    {
        for (int n = 1;; n++)
        {
            if ((n + 1) * (n + 2) * (n + 3) / 6 + sum > number)
            {
                int tmp = n * (n + 1) * (n + 2) / 6;
                sum += tmp;
                buffer[count++] = tmp;
                break;
            }
        }
    }
    printf("number: %d\nsum: %d\ncount: %d\n", number, sum, count);
    for (int i = 0; i < count; i++)
    {
        printf("number %d: %d\n", i + 1, buffer[i]);
    }
}
