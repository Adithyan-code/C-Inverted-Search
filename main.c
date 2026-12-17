#include "inverted_header.h"

int main(int argc, char *argv[])
{
    if (validate(argc, argv) == FAILURE)
    {
        printf("ERROR: Invalid input files\n");
        return FAILURE;
    }

    Slist *file_head = NULL;
    hash_t main_head[HASH_SIZE];

    init_hash(main_head);

    if (file_name_list(argc, argv, &file_head) == FAILURE)
    {
        printf("ERROR: File list creation failed\n");
        free_file_list(&file_head);
        return FAILURE;
    }

    if (create_database(file_head, main_head) == FAILURE)
    {
        printf("ERROR: Database creation failed\n");
        free_database(main_head);
        free_file_list(&file_head);
        return FAILURE;
    }

    int choice;
    char save_file[100];
    char search_word[256];

    do
    {
        printf("\n------------- MENU ----------\n");
        printf("1. DISPLAY\n");
        printf("2. UPDATE\n");
        printf("3. SEARCH\n");
        printf("4. SAVE\n");
        printf("5. EXIT\n");

        printf("Select the option to choose: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF)
                ;

            choice = 0;
            continue;
        }

        switch (choice)
        {
        case 1:
        {
            if (display_database(main_head) == FAILURE)
            {
                printf("ERROR: Database display failed\n");
            }
            break;
        }

        case 2:
        {
            if (update_database(main_head, &file_head) == FAILURE)
            {
                printf("ERROR: Database update failed\n");
            }
            break;
        }

        case 3:
        {
            printf("Enter the word to search: ");

            if (scanf("%255s", search_word) != 1)
            {
                printf("Invalid input\n");
                break;
            }

            if (search_database(main_head, search_word) == FAILURE)
            {
                printf("ERROR: Word search failed\n");
            }
            break;
        }

        case 4:
        {
            printf("Enter the file name to save: ");

            if (scanf("%99s", save_file) != 1)
            {
                printf("Invalid input\n");
                break;
            }

            if (save_database(main_head, save_file) == FAILURE)
            {
                printf("ERROR: Database save failed\n");
            }
            else
            {
                printf("Database saved successfully\n");
            }
            break;
        }

        case 5:
        {
            printf("Exiting...\n");
            break;
        }

        default:
        {
            printf("Invalid choice\n");
            break;
        }
        }

    } while (choice != 5);

    free_database(main_head);
    free_file_list(&file_head);

    return SUCCESS;
}
