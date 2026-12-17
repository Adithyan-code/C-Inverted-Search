#include "inverted_header.h"

int create_database(Slist *file_head, hash_t hash[])
{
    Slist *temp = file_head;

    while (temp != NULL)
    {
        if (process_file(temp->data, hash) == FAILURE)
            return FAILURE;

        temp = temp->link;
    }

    return SUCCESS;
}

int add_word(const char *word, const char *fname, hash_t hash[])
{
    if (word == NULL || fname == NULL || word[0] == '\0')
        return FAILURE;

    int ind = get_index(word);

    if (hash[ind].link == NULL)
    {
        mainnode *new_node = malloc(sizeof(mainnode));

        if (new_node == NULL)
            return FAILURE;

        new_node->word = malloc(strlen(word) + 1);

        if (new_node->word == NULL)
        {
            free(new_node);
            return FAILURE;
        }

        strcpy(new_node->word, word);

        new_node->file_count = 1;
        new_node->sub_link = NULL;
        new_node->link = NULL;

        subnode *new_subnode = malloc(sizeof(subnode));

        if (new_subnode == NULL)
        {
            free(new_node->word);
            free(new_node);
            return FAILURE;
        }

        new_subnode->file_name = malloc(strlen(fname) + 1);

        if (new_subnode->file_name == NULL)
        {
            free(new_subnode);
            free(new_node->word);
            free(new_node);
            return FAILURE;
        }

        strcpy(new_subnode->file_name, fname);

        new_subnode->word_count = 1;
        new_subnode->link = NULL;

        new_node->sub_link = new_subnode;

        hash[ind].link = new_node;
    }
    else
    {
        mainnode *temp = hash[ind].link;

        while (temp != NULL)
        {
            if (strcmp(temp->word, word) == 0)
                break;

            temp = temp->link;
        }

        if (temp != NULL)
        {
            subnode *sub_temp = temp->sub_link;

            int found = 0;

            while (sub_temp != NULL)
            {
                if (strcmp(sub_temp->file_name, fname) == 0)
                {
                    found = 1;
                    sub_temp->word_count++;
                    break;
                }

                sub_temp = sub_temp->link;
            }

            if (found == 0)
            {
                char *file_name = malloc(strlen(fname) + 1);

                if (file_name == NULL)
                    return FAILURE;

                strcpy(file_name, fname);

                subnode *new_sub = malloc(sizeof(subnode));

                if (new_sub == NULL)
                {
                    free(file_name);
                    return FAILURE;
                }

                new_sub->file_name = file_name;
                new_sub->word_count = 1;
                new_sub->link = NULL;

                if (temp->sub_link == NULL)
                {
                    temp->sub_link = new_sub;
                }
                else
                {
                    subnode *sub_temp = temp->sub_link;

                    while (sub_temp->link != NULL)
                    {
                        sub_temp = sub_temp->link;
                    }

                    sub_temp->link = new_sub;
                }

                temp->file_count++;
            }
        }
        else
        {
            mainnode *new_node = malloc(sizeof(mainnode));

            if (new_node == NULL)
                return FAILURE;

            new_node->word = malloc(strlen(word) + 1);

            if (new_node->word == NULL)
            {
                free(new_node);
                return FAILURE;
            }

            strcpy(new_node->word, word);

            new_node->file_count = 1;
            new_node->sub_link = NULL;
            new_node->link = NULL;

            subnode *new_sub = malloc(sizeof(subnode));

            if (new_sub == NULL)
            {
                free(new_node->word);
                free(new_node);
                return FAILURE;
            }

            new_sub->file_name = malloc(strlen(fname) + 1);

            if (new_sub->file_name == NULL)
            {
                free(new_sub);
                free(new_node->word);
                free(new_node);
                return FAILURE;
            }

            strcpy(new_sub->file_name, fname);

            new_sub->word_count = 1;
            new_sub->link = NULL;

            new_node->sub_link = new_sub;

            mainnode *temp = hash[ind].link;

            while (temp->link != NULL)
            {
                temp = temp->link;
            }

            temp->link = new_node;
        }
    }

    return SUCCESS;
}

int process_file(const char *fname, hash_t hash[])
{
    FILE *fp = fopen(fname, "r");

    if (fp == NULL)
        return FAILURE;

    char str[256];
    int ch, index = 0;

    while ((ch = getc(fp)) != EOF)
    {
        int word_found = 0;

        if (is_delimiter(ch) == 0)
        {
            if (index >= 255)
            {
                fclose(fp);
                return FAILURE;
            }

            str[index++] = tolower((unsigned char)ch);
        }
        else
        {
            if (index > 0)
            {
                str[index] = '\0';
                word_found = 1;
            }
        }

        if (word_found)
        {
            if (add_word(str, fname, hash) == FAILURE)
            {
                fclose(fp);
                return FAILURE;
            }

            index = 0;
        }
    }

    if (index > 0)
    {
        str[index] = '\0';

        if (add_word(str, fname, hash) == FAILURE)
        {
            fclose(fp);
            return FAILURE;
        }
    }

    fclose(fp);

    return SUCCESS;
}
