#include "inverted_header.h"

int save_database(hash_t hash[], const char *output_file)
{
    if (hash == NULL || output_file == NULL)
        return FAILURE;

    FILE *fp = fopen(output_file, "w");

    if (fp == NULL)
        return FAILURE;

    for (int i = 0; i < HASH_SIZE; i++)
    {
        mainnode *temp = hash[i].link;

        while (temp != NULL)
        {
            subnode *sub_temp = temp->sub_link;

            while (sub_temp != NULL)
            {
                if (fprintf(fp, "%s %d %s %d\n",
                            temp->word,
                            temp->file_count,
                            sub_temp->file_name,
                            sub_temp->word_count) < 0)
                {
                    fclose(fp);
                    return FAILURE;
                }

                sub_temp = sub_temp->link;
            }

            temp = temp->link;
        }
    }

    if (fclose(fp) != 0)
        return FAILURE;

    return SUCCESS;
}
