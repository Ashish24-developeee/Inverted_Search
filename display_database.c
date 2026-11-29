#include "inverted_search.h"

void display_database(Wlist *head[])
{
    printf("[index] [word]          file_count file/s  File: File_name      word_count\n");

    for (int i = 0; i < HASH_SIZE; i++)
    {
        Wlist *temp = head[i];
        while (temp != NULL)
        {
            printf("[%d]\t[%-12s]\t%d file/s:", i, temp->word, temp->file_count);

            Ltable *ltemp = temp->Tlink;
            while (ltemp != NULL)
            {
                printf(" File: %s %d", ltemp->file_name, ltemp->word_count);
                ltemp = ltemp->table_link;
            }
            printf("\n");

            temp = temp->link;
        }
    }
}