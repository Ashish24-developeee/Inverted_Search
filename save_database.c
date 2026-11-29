#include "inverted_search.h"

void save_database(Wlist *head[])
{
    char file_name[FNAME_SIZE];
    printf("Enter the file name to save database: ");
    scanf("%49s", file_name);

    FILE *fp = fopen(file_name, "w");
    if (fp == NULL)
    {
        printf("Error: Unable to open %s for writing\n", file_name);
        return;
    }

    for (int i = 0; i < HASH_SIZE; i++)
    {
        if (head[i] != NULL)
        {
            fprintf(fp, "#:%d\n", i);
            Wlist *temp = head[i];
            while (temp != NULL)
            {
                fprintf(fp, "%s:%d:", temp->word, temp->file_count);
                Ltable *ltemp = temp->Tlink;
                while (ltemp != NULL)
                {
                    fprintf(fp, "%s:%d:", ltemp->file_name, ltemp->word_count);
                    ltemp = ltemp->table_link;
                }
                fprintf(fp, "#\n");
                temp = temp->link;
            }
        }
    }

    fclose(fp);
    printf("Database is saved\n");
}