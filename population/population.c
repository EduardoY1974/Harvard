#include <cs50.h>
#include <stdio.h>

int main(void)
{
    int pop_ini = 0, pop_fim = 0;
    int vida, morte, total = 0;
    int cont_anos = 0;

    do
    {
        pop_ini = get_int("Start size: ");
    }
    while (pop_ini < 9);
    do
    {
        pop_fim = get_int("End size: ");
    }
    while (pop_fim < pop_ini);

    total = pop_ini;
    if (pop_ini != pop_fim)
    {
        do
        {
            vida = total / 3;
            morte = total / 4;
            total = total + vida - morte;
            cont_anos++;
        }
        while (total < pop_fim);
    }

    printf("Years: %d\n", cont_anos);
}
