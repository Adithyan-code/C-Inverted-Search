#include "inverted_header.h"

int validate_file(const char *name, Slist *head)
{
    if (name == NULL || strlen(name) <= 4)
        return FAILURE;

    if (strcmp(name + strlen(name) - 4, ".txt") != 0)
        return FAILURE;

    Slist *temp = head;

    while (temp != NULL)
    {
        if (strcmp(name, temp->data) == 0)
            return FAILURE;

        temp = temp->link;
    }

    FILE *fp = fopen(name, "r");

    if (fp == NULL)
        return FAILURE;

    if (fseek(fp, 0, SEEK_END) != 0)
    {
        fclose(fp);
        return FAILURE;
    }

    long pos = ftell(fp);

    fclose(fp);

    if (pos <= 0)
    {
        printf("FILE EMPTY OR ERROR\n");
        return FAILURE;
    }

    return SUCCESS;
}

int file_name_list(int argc, char *argv[], Slist **head)
{
    if (head == NULL || argv == NULL || argc <= 1)
        return FAILURE;

    for (int i = 1; i < argc; i++)
    {
        if (validate_file(argv[i], *head) == SUCCESS)
        {
            Slist *new_node = malloc(sizeof(Slist));

            if (new_node == NULL)
                return FAILURE;

            new_node->data = malloc(strlen(argv[i]) + 1);

            if (new_node->data == NULL)
            {
                free(new_node);
                return FAILURE;
            }

            strcpy(new_node->data, argv[i]);
            new_node->link = NULL;

            if (*head == NULL)
                *head = new_node;
            else
            {
                Slist *temp = *head;

                while (temp->link != NULL)
                    temp = temp->link;

                temp->link = new_node;
            }
        }
    }

    if (*head == NULL)
        return FAILURE;

    return SUCCESS;
}

int is_delimiter(int ch)
{
    return isspace((unsigned char)ch) ||
           strchr(",.;:!?\"()[]{}", ch) != NULL;
}

int get_index(const char *word)
{
    if (word == NULL || word[0] == '\0')
        return 26;

    char ch = tolower((unsigned char)word[0]);

    if (ch >= 'a' && ch <= 'z')
        return ch - 'a';

    return 26;
}

void init_hash(hash_t hash[])
{
    for (int i = 0; i < HASH_SIZE; i++)
    {
        hash[i].index = i;
        hash[i].link = NULL;
    }
}

void free_database(hash_t hash[])
{
    if (hash == NULL)
        return;

    for (int i = 0; i < HASH_SIZE; i++)
    {
        mainnode *temp = hash[i].link;

        while (temp != NULL)
        {
            mainnode *main_temp = temp;
            temp = temp->link;

            subnode *sub_temp = main_temp->sub_link;

            while (sub_temp != NULL)
            {
                subnode *sub_del = sub_temp;
                sub_temp = sub_temp->link;

                free(sub_del->file_name);
                free(sub_del);
            }

            free(main_temp->word);
            free(main_temp);
        }

        hash[i].link = NULL;
    }
}

void free_file_list(Slist **head)
{
    if (head == NULL)
        return;

    Slist *temp = *head;

    while (temp != NULL)
    {
        Slist *del = temp;
        temp = temp->link;

        free(del->data);
        free(del);
    }

    *head = NULL;
}
