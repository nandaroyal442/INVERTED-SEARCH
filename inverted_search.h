#ifndef INVERTED_SEARCH_H
#define INVERTED_SEARCH_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define SUCCESS 0
#define FAILURE -1

typedef struct node
{
    char filename[100];
    struct node *link;
} Slist;

int check_txt_file(const char *filename);
int check_file_exists(const char *filename);
int check_file_empty(const char *filename);
int check_duplicate(Slist *head, const char *filename);
int insert_file(Slist **head, const char *filename);
void print_file_list(Slist *head);
void free_file_list(Slist *head);


int create_database(Slist *file_list);
void display_database(void);
void search_database(void);
void free_database(void);
int save_database(const char *filename);
int update_database(const char *filename, Slist **file_list);

typedef struct subnode
{
    int word_count;
    char filename[100];
    struct subnode *link;
} subnode_t;

typedef struct mainnode
{
    char word[100];
    int file_count;
    subnode_t *sublink;
    struct mainnode *link;
} mainnode_t;

#define HASH_SIZE 27

extern mainnode_t *hash_table[HASH_SIZE];




#endif