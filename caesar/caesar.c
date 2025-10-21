#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int argumento_correto(int argc, string argv[]);

char ALPHAB[] = {'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm',
                 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z'};

int main(int argc, string argv[])
{
    int resp = argumento_correto(argc, argv);
    int Ci;
    int indice;
    if (resp == 0)
    {
        int desloc = atoi(argv[1]);
        string teste = get_string("plaintext: ");
        printf("ciphertext: ");
        for (int i = 0; i < strlen(teste); i++)
        {
            if (isalpha(teste[i]))
            {
                Ci = 0;
                indice = tolower(teste[i]) - 'a';
                Ci = (indice + desloc) % 26;
                if (isupper(teste[i]))
                    printf("%c", toupper(ALPHAB[Ci]));
                else
                    printf("%c", ALPHAB[Ci]);
            }
            else
                printf("%c", teste[i]);
        }
        printf("\n");
        return 0;
    }
    return 1;
}

int argumento_correto(int argc, string argv[])
{
    if (argc > 2 || argc < 2)
    {
        printf("Usage: ./caesar key\n");
        return 1;
    }
    string arg = argv[1];
    for (int i = 0; i < strlen(arg); i++)
    {
        if (isalpha(arg[i]))
        {
            printf("Usage: ./caesar key\n");
            return 1;
        }
    }
    return 0;
}
