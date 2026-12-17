#include "inverted_header.h"

int display_database(hash_t hash[])
{
    if (hash == NULL)
        return FAILURE;

    printf("%20s %20s %20s %20s %20s\n\n",
           "INDEX", "WORD", "FILE_COUNT", "FILE_NAME", "WORD_COUNT");

    printf("________________________________________________________________________________\n");

    int found = 0;

    for (int i = 0; i < HASH_SIZE; i++)
    {
        mainnode *temp = hash[i].link;

        while (temp != NULL)
        {
            subnode *sub_temp = temp->sub_link;

            while (sub_temp != NULL)
            {
                printf("%20d %20s %20d %20s %20d\n",
                       hash[i].index,
                       temp->word,
                       temp->file_count,
                       sub_temp->file_name,
                       sub_temp->word_count);

                found = 1;
                sub_temp = sub_temp->link;
            }

            temp = temp->link;
        }
    }

    if (found == 0)
    {
        printf("Database is empty\n");
        return FAILURE;
    }

    return SUCCESS;
}
