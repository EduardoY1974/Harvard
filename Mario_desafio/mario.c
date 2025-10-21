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

    int cont = 0;

    for (int i = 0; i < n; i++)
    {
        for (int x = 1; x <= n; x++)
            if (x >= (n - i))
            {
                printf("#");
                cont++;
            }
            else
                printf(" ");
        printf("  ");
        for (int x = 0; x < cont; x++)
            printf("#");
        cont = 0;
        printf("\n");
    }
}
