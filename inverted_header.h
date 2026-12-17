#ifndef INVERTED_H
#define INVERTED_H

#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <strings.h>

#define FAILURE -1
#define SUCCESS 0

#define HASH_SIZE 27
#define MAX_WORD 256

typedef struct slist
{
    char *data;
    struct slist *link;
} Slist;

typedef struct sub
{
    int word_count;
    char *file_name;
    struct sub *link;
} subnode;

typedef struct main_node
{
    int file_count;
    char *word;
    subnode *sub_link;
    struct main_node *link;
} mainnode;

typedef struct hash
{
    int index;
    mainnode *link;
} hash_t;

int get_index(const char *word);
void init_hash(hash_t hash[]);
int is_delimiter(int ch);

int validate(int argc, char *argv[]);
int validate_file(const char *name, Slist *head);
int file_name_list(int argc, char *argv[], Slist **head);

int add_word(const char *word, const char *fname, hash_t hash[]);
int process_file(const char *fname, hash_t hash[]);
int create_database(Slist *file_head, hash_t hash[]);

int display_database(hash_t hash[]);
int search_database(hash_t hash[], const char *word);
int save_database(hash_t hash[], const char *output_file);
int update_database(hash_t hash[], Slist **file_head);

void free_database(hash_t hash[]);
void free_file_list(Slist **head);

#endif
