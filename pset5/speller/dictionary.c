// Implements a dictionary's functionality

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "dictionary.h"

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// TODO: Choose number of buckets in hash table
const unsigned int N = 26;
int countWord = 0;

// Hash table
node *table[N];

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    int HashNum = hash(word);
    node *cursor = table[HashNum];
    while (cursor != NULL)
    {
        if (strcasecmp(cursor->word, word) == 0)
            return true;
        cursor = cursor->next;
    }
    return false;
}

// Hashes word to a number
unsigned int hash(const char *word)
{
    return toupper(word[0]) - 'A';
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    FILE *DictFile = fopen(dictionary, "r");

    if (DictFile == NULL)
        return false;

    char str[LENGTH + 1];
    while (fscanf(DictFile, "%s", str) != EOF)
    {
        node *temp = malloc(sizeof(node));
        if (temp == NULL)
            return false;

        strcpy(temp->word, str);

        int HashNum = hash(str);

        if (table[HashNum] == NULL)
            temp->next = NULL;
        else
            temp->next = table[HashNum];

        table[HashNum] = temp;
        countWord++;
    }
    fclose(DictFile);
    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    return countWord;
}

void freenode(node *n)
{
    if (n->next != NULL)
        freenode(n->next);
    free(n);
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    for (int i = 0; i < 26; i++)
    {
        if (table[i] != NULL)
            freenode(table[i]);
    }
    return true;
}
