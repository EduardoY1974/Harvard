#include <cs50.h>
#include <stdio.h>

int main(void)
{
    int n;
    do
    {
        n = get_int("Tamanho: ");
    }
    while (n < 1 || n > 8);

    for (int i = 0; i < n; i++)
    {
        for (int x = 1; x <= n; x++)
            if (x >= (n - i))
                printf("#");
            else
                printf(" ");
        printf("\n");
    }
}
