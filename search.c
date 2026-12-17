#include "inverted_header.h"

int search_database(hash_t hash[], const char *word)
{
    if (hash == NULL || word == NULL || word[0] == '\0')
        return FAILURE;

    int index = get_index(word);

    if (index < 0 || index >= HASH_SIZE)
        return FAILURE;

    mainnode *temp = hash[index].link;

    while (temp != NULL)
    {
        if (strcasecmp(temp->word, word) == 0)
        {
            printf("%20s %20s %20s %20s %20s\n\n",
                   "INDEX", "WORD", "FILE_COUNT",
                   "FILE_NAME", "WORD_COUNT");

            subnode *sub_temp = temp->sub_link;

            while (sub_temp != NULL)
            {
                printf("%20d %20s %20d %20s %20d\n",
                       index,
                       temp->word,
                       temp->file_count,
                       sub_temp->file_name,
                       sub_temp->word_count);

                sub_temp = sub_temp->link;
            }

            return SUCCESS;
        }

        temp = temp->link;
    }

    printf("NO SIMILAR WORD FOUND!!!\n");

    return FAILURE;
}
