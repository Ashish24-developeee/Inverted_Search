#include "inverted_search.h"

void search(Wlist *head, char *word)
{
    if (head == NULL)
    {
        printf("Search is not possible, list is empty\n");
        return;
    }

    while (head != NULL)
    {
        if (strcmp(head->word, word) == 0)
        {
            printf("Word %s is present in %d file/s\n", word, head->file_count);
            Ltable *ltemp = head->Tlink;
            while (ltemp != NULL)
            {
                printf("In file: %s %d time/s\n", ltemp->file_name, ltemp->word_count);
                ltemp = ltemp->table_link;
            }
            return;
        }
        head = head->link;
    }

    printf("Search word %s is not found\n", word);
}