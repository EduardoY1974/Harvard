#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int argumento_correto(int argc, string argv[]);

int main(int argc, string argv[])
{
    int resp = argumento_correto(argc, argv);
    int indice;
    if (resp == 0)
    {
        string chave = argv[1];
        string teste = get_string("plaintext: ");
        printf("ciphertext: ");
        for (int i = 0; i < strlen(teste); i++)
        {
            if (isalpha(teste[i]))
            {
                indice = tolower(teste[i]) - 'a';
                if (isupper(teste[i]))
                    printf("%c", toupper(chave[indice]));
                else
                    printf("%c", tolower(chave[indice]));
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
        printf("Uso: ./substitution chave de substituição\n");
        return 1;
    }
    string arg = argv[1];
    if (strlen(arg) != 26)
    {
        printf("A chave deve conter 26 caracteres.\n");
        return 1;
    }
    for (int i = 0; i < strlen(arg); i++)
    {
        if (!isalpha(arg[i]))
        {
            printf("Somente caracteres\n");
            return 1;
        }
    }
    for (int i = 0; i < strlen(arg) - 1; i++)
    {
        for (int j = i + 1; j < strlen(arg); j++)
            if (toupper(arg[i]) == toupper(arg[j]))
            {
                printf("Somente caracteres diferentes\n");
                return 1;
            }
    }
    return 0;
}
