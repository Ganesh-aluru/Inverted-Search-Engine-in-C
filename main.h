#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define SUCCESS 1
#define FAILURE 0

#define RESET   "\033[0m"
#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define BLUE    "\033[1;34m"
#define CYAN    "\033[1;36m"

// Structure for the filenames linked list
typedef struct file_node
{
    char str[100];
    struct file_node *f_link;
}Slist;

// Structure for the subnode
typedef struct sub_node
{
    char file_name[100];  // To store the filename
    int word_count;       // To store the word count
    struct sub_node *sub_link;  // To store the address of next subnode
}sub_t;

// Structure for the mainnode
typedef struct main_node
{
    char word[100];           // To store the word
    struct main_node *m_link; // To store the address of next main node
    int file_count;           // To store the file_count of the word
    sub_t *s_link;            // To to store the address of subnode
}main_t;


// structure for the hash_table
typedef struct hashtable
{
    int index;  
    main_t *link;
}hash_t;

// To validate the file
int validate_files(char *file_name, Slist *head);

// To create the database of the validated files
int create_database(hash_t *hash, Slist *head);

// To insert the validated filename into the file linked list
int insert_filename(Slist **head, char *str);

// To display the hsh table
void display(hash_t *hash_table);

// To Search the word in the hash table
void search(hash_t *hash_table);

// To save the hash table data to the backup file
void save(hash_t *hash_table);

// To update the hash table with text file contents
void update(hash_t *hash_table, Slist **head);

#endif