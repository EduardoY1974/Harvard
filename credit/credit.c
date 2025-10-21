#include <cs50.h>
#include <math.h>
#include <stdio.h>

int main(void)
{
    long cartao;
    long aux1;
    long aux2;
    int cont;
    int somatorio = 0;
    int fim = 0;
    int primeiro = 0;
    int segundo = 0;

    cartao = get_long("Número: ");

    aux1 = cartao;
    cont = 0;
    do
    {
        aux2 = aux1 % 10;
        aux1 = (aux1 - aux2) / 10;
        if (cont % 2 != 0)
        {
            aux2 = aux2 * 2;
            if (aux2 > 9)
            {
                somatorio = somatorio + aux2 % 10;
                somatorio = somatorio + 1;
            }
            else
                somatorio = somatorio + aux2;
        }
        else
            somatorio = somatorio + aux2;
        cont++;
        segundo = primeiro % 10;
        primeiro = fim;
        fim = aux1;
    }
    while (aux1 != 0);

    if (somatorio % 10 == 0)
    {
        if (((primeiro == 3 && segundo == 4) || (primeiro == 3 && segundo == 7)) && cont == 15)
            printf("AMEX\n");
        else if ((primeiro == 5 &&
                 (segundo == 1 || segundo == 2 || segundo == 3 || segundo == 4 || segundo == 5))&& cont == 16)
            printf("MASTERCARD\n");
        else if (primeiro == 4 && (cont >= 13 && cont <= 16))
            printf("VISA\n");
        else
            printf("INVALID\n");
    }
    else
        printf("INVALID\n");
}
