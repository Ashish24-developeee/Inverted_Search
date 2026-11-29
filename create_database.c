#include "inverted_search.h"

int update_link_table(Wlist **head, char *filename)
{
    Ltable *new = malloc(sizeof(Ltable));
    if (new == NULL)
    {
        return FAILURE;
    }

    new->word_count = 1;
    strcpy(new->file_name, filename);
    new->table_link = NULL;

    (*head)->Tlink = new;
    return SUCCESS;
}

int insert_at_last(Wlist **head, char *data, char *filename)
{
    Wlist *new = malloc(sizeof(Wlist));
    if (new == NULL)
    {
        return FAILURE;
    }

    new->file_count = 1;
    strcpy(new->word, data);
    new->Tlink = NULL;
    new->link = NULL;

    if (update_link_table(&new, filename) == FAILURE)
    {
        free(new);
        return FAILURE;
    }

    if (*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }

    Wlist *temp = *head;
    while (temp->link != NULL)
    {
        temp = temp->link;
    }
    temp->link = new;
    return SUCCESS;
}

int update_word_count(Wlist **head, char *file_name)
{
    Ltable *temp = (*head)->Tlink;
    Ltable *prev = NULL;

    while (temp != NULL)
    {
        if (strcmp(temp->file_name, file_name) == 0)
        {
            temp->word_count++;
            return SUCCESS;
        }
        prev = temp;
        temp = temp->table_link;
    }

    Ltable *new = malloc(sizeof(Ltable));
    if (new == NULL)
    {
        return FAILURE;
    }

    new->word_count = 1;
    strcpy(new->file_name, file_name);
    new->table_link = NULL;

    if (prev == NULL)
    {
        (*head)->Tlink = new;
    }
    else
    {
        prev->table_link = new;
    }

    (*head)->file_count++;
    return SUCCESS;
}

void read_datafile(Wlist *head[], char *filename)
{
    FILE *fp = fopen(filename, "r");
    if (fp == NULL)
    {
        printf("Error: Could not open file %s\n", filename);
        return;
    }

    char word[WORD_SIZE];
    while (fscanf(fp, "%49s", word) != EOF)
    {
        int index = tolower((unsigned char)word[0]) % HASH_SIZE;
        Wlist *temp = head[index];
        int found = 0;

        while (temp != NULL)
        {
            if (strcmp(temp->word, word) == 0)
            {
                update_word_count(&temp, filename);
                found = 1;
                break;
            }
            temp = temp->link;
        }

        if (!found)
        {
            insert_at_last(&head[index], word, filename);
        }
    }

    fclose(fp);
    printf("Successful: Creation of DATABASE for file: %s\n", filename);
}

void create_database(Flist *f_head, Wlist *head[])
{
    while (f_head != NULL)
    {
        read_datafile(head, f_head->file_name);
        f_head = f_head->link;
    }
}