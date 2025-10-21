#include <cs50.h>
#include <math.h>
#include <stdio.h>

int main(void)
{
    float n;
    float centavos;
    do
    {
        n = get_float("Troca devida: ");
        centavos = round(n * 100);
    }
    while (centavos < 1 || centavos > 340000013025280);

    int cont_moedas = 0;

    do
    {
        if (centavos >= 25)
        {
            centavos = centavos - 25;
            cont_moedas++;
        }
        else
        {
            if (centavos >= 10)
            {
                centavos = centavos - 10;
                cont_moedas++;
            }
            else
            {
                if (centavos >= 5)
                {
                    centavos = centavos - 5;
                    cont_moedas++;
                }
                else
                {
                    centavos = centavos - 1;
                    cont_moedas++;
                }
            }
        }
    }
    while (centavos != 0);

    printf("%d \n", cont_moedas);
}
