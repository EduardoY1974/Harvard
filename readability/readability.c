#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

int main()
{
    string texto;

    float frases = 0;
    float palavras = 1;
    float letras = 0;
    texto = get_string("Text: ");

    for (int i = 0; i < strlen(texto); i++)
    {
        if (texto[i] != ' ' && (texto[i] != '.' && texto[i] != '!' && texto[i] != '?' &&
                                texto[i] != ';' && texto[i] != '\'' && texto[i] != ',' &&
                                texto[i] != '\"' && texto[i] != ':' && texto[i] != '-'))
            letras++;
        if (texto[i] == ' ')
            palavras++;
        if (texto[i] == '.' || texto[i] == '!' || texto[i] == '?')
            frases++;
    }
    float indice = 0.0588 * (letras / palavras) * 100 - 0.296 * (frases / palavras) * 100 - 15.8;
    int valorInt = (int) round(indice);
    if (valorInt >= 16)
        printf("Grade 16+\n");
    else
    {
        if (valorInt < 1)
            printf("Before Grade 1\n");
        else
            printf("Grade %d\n", valorInt);
    }
}
