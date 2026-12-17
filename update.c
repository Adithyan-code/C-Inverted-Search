#include "inverted_header.h"

int update_database(hash_t hash[], Slist **file_head)
{
    if (hash == NULL || file_head == NULL)
        return FAILURE;

    char new_file[100];

    printf("Enter the name of new file:\n");

    if (scanf("%99s", new_file) != 1)
        return FAILURE;

    if (validate_file(new_file, *file_head) == FAILURE)
    {
        printf("VALIDATION FAILED!!!\n");
        return FAILURE;
    }

    Slist *new_node = malloc(sizeof(Slist));

    if (new_node == NULL)
        return FAILURE;

    new_node->data = malloc(strlen(new_file) + 1);

    if (new_node->data == NULL)
    {
        free(new_node);
        return FAILURE;
    }

    strcpy(new_node->data, new_file);
    new_node->link = NULL;

    if (process_file(new_file, hash) == FAILURE)
    {
        printf("DATABASE UPDATE FAILED!!!\n");

        free(new_node->data);
        free(new_node);

        return FAILURE;
    }

    if (*file_head == NULL)
    {
        *file_head = new_node;
    }
    else
    {
        Slist *temp = *file_head;

        while (temp->link != NULL)
            temp = temp->link;

        temp->link = new_node;
    }

    printf("DATABASE UPDATED SUCCESSFULLY!!!\n");

    return SUCCESS;
}
