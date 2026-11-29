#ifndef INVERTED_SEARCH_H
#define INVERTED_SEARCH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SUCCESS        0
#define FAILURE       -1
#define FILE_EMPTY    -2
#define REPEATATION   -3

#define HASH_SIZE     97
#define FNAME_SIZE    50
#define WORD_SIZE     50

/* Linked list of valid input filenames */
typedef struct file_node
{
    char file_name[FNAME_SIZE];
    struct file_node *link;
} Flist;

/* Sub-node (Link Table): stores file name & word frequency */
typedef struct linkTable_node
{
    int word_count;
    char file_name[FNAME_SIZE];
    struct linkTable_node *table_link;
} Ltable;

/* Main-node (Word List): stores unique word & pointer to its Ltable list */
typedef struct word_node
{
    int file_count;
    char word[WORD_SIZE];
    Ltable *Tlink;
    struct word_node *link;
} Wlist;

/* File validation & list creation */
void file_validation_n_file_list(Flist **f_head, char *argv[]);
int isFileEmpty(char *filename);
int to_create_list_of_files(Flist **f_head, char *name);

/* Database creation */
void create_database(Flist *f_head, Wlist *head[]);
void read_datafile(Wlist *head[], char *filename);
int insert_at_last(Wlist **head, char *data, char *filename);
int update_link_table(Wlist **head, char *filename);
int update_word_count(Wlist **head, char *file_name);

/* Display, Update, Search, Save */
void display_database(Wlist *head[]);
void update_database(Wlist *head[], Flist **f_head);
void search(Wlist *head, char *word);
void save_database(Wlist *head[]);

#endif