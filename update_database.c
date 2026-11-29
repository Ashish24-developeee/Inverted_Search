#include "inverted_search.h"

void update_database(Wlist *head[], Flist **f_head)
{
    char file_name[FNAME_SIZE];
    printf("Enter the file name to update data: ");
    scanf("%49s", file_name);

    int status = isFileEmpty(file_name);
    if (status == FAILURE)
    {
        printf("File : %s is not available.\n", file_name);
        return;
    }
    else if (status == FILE_EMPTY)
    {
        printf("File : %s is empty.\n", file_name);
        return;
    }

    int ret = to_create_list_of_files(f_head, file_name);
    if (ret == REPEATATION)
    {
        printf("This file name : %s is already in the database.\n", file_name);
        return;
    }
    else if (ret == FAILURE)
    {
        printf("Failure: unable to add file name: %s\n", file_name);
        return;
    }

    printf("Successful: inserting file name: %s into file linked list\n", file_name);
    read_datafile(head, file_name);
}