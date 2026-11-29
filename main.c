#include "inverted_search.h"

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("INFO: Insufficient arguments\n");
        printf("Usage: %s <file1.txt> [file2.txt ...]\n", argv[0]);
        return FAILURE;
    }

    Flist *f_head = NULL;
    Wlist *head[HASH_SIZE] = {NULL};

    file_validation_n_file_list(&f_head, argv);

    if (f_head == NULL)
    {
        printf("INFO: No valid files available. Exiting.\n");
        return FAILURE;
    }

    int choice;
    char cont;
    char word[WORD_SIZE];

    do
    {
        printf("\nSelect your choice among following options:\n");
        printf("1. Create DATABASE\n");
        printf("2. Display Database\n");
        printf("3. Update DATABASE\n");
        printf("4. Search\n");
        printf("5. Save Database\n");
        printf("Enter your choice\n");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                create_database(f_head, head);
                break;

            case 2:
                display_database(head);
                break;

            case 3:
                update_database(head, &f_head);
                break;

            case 4:
                printf("Enter the word you want to search: ");
                scanf("%s", word);
                search(head[tolower((unsigned char)word[0]) % HASH_SIZE], word);
                break;

            case 5:
                save_database(head);
                break;

            default:
                printf("INFO: Invalid choice\n");
        }

        printf("Do you want to continue ?\n");
        printf("Enter y/Y to continue and n/N to discontinue\n");
        scanf(" %c", &cont);

    } while (cont == 'y' || cont == 'Y');

    return SUCCESS;
}