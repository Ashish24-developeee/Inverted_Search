#include "inverted_search.h"

int isFileEmpty(char *filename)
{
    FILE *fp = fopen(filename, "r");
    if (fp == NULL)
    {
        return FAILURE;
    }

    fseek(fp, 0, SEEK_END);
    if (ftell(fp) == 0)
    {
        fclose(fp);
        return FILE_EMPTY;
    }

    fclose(fp);
    return SUCCESS;
}

int to_create_list_of_files(Flist **f_head, char *name)
{
    Flist *temp = *f_head;
    while (temp != NULL)
    {
        if (strcmp(temp->file_name, name) == 0)
        {
            return REPEATATION;
        }
        temp = temp->link;
    }

    Flist *new = malloc(sizeof(Flist));
    if (new == NULL)
    {
        return FAILURE;
    }

    strcpy(new->file_name, name);
    new->link = NULL;

    if (*f_head == NULL)
    {
        *f_head = new;
    }
    else
    {
        temp = *f_head;
        while (temp->link != NULL)
        {
            temp = temp->link;
        }
        temp->link = new;
    }

    return SUCCESS;
}

void file_validation_n_file_list(Flist **f_head, char *argv[])
{
    for (int i = 1; argv[i] != NULL; i++)
    {
        int status = isFileEmpty(argv[i]);
        if (status == FAILURE)
        {
            printf("File : %s is not available.\n", argv[i]);
            printf("Hence we are not adding that file into file linked list\n");
            continue;
        }
        else if (status == FILE_EMPTY)
        {
            printf("File : %s is not having any contents in it.\n", argv[i]);
            printf("Hence we are not adding that file into file linked list\n");
            continue;
        }

        int ret = to_create_list_of_files(f_head, argv[i]);
        if (ret == SUCCESS)
        {
            printf("Successful: inserting file name: %s into file linked list\n", argv[i]);
        }
        else if (ret == REPEATATION)
        {
            printf("This file name : %s is repeated. Do not add more than once\n", argv[i]);
        }
        else
        {
            printf("Failure: unable to add file name: %s\n", argv[i]);
        }
    }
}