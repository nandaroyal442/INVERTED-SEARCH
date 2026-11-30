#include "inverted_search.h"

// Function definition to save database
int save_database(const char *filename)
{
    int i;
    int status = SUCCESS;
    FILE *file;

    // Check whether filename is NULL or empty
    if(filename == NULL || filename[0] == '\0')
    {
        printf("Invalid database filename\n");
        return FAILURE;
    }

    // Check whether file already exists
    file = fopen(filename, "r");

    if(file != NULL)
    {
        fclose(file);
        printf("Database file already exists: %s\n", filename);
        return FAILURE;
    }

    // Open file in write mode
    file = fopen(filename, "w");

    if(file == NULL)
    {
        printf("Unable to create database file\n");
        return FAILURE;
    }

    // Traverse all 27 indexes of hash table
    for(i = 0; i < HASH_SIZE; i++)
    {
        // Check whether current index is NULL or not
        if(hash_table[i] != NULL)
        {
            // Create main node temporary pointer
            mainnode_t *main_temp = hash_table[i];

            // Traverse main node linked list
            while(main_temp != NULL)
            {
                // Write hash index, word, and file count
                if(fprintf(file, "#%d;%s;%d;", i, main_temp->word,
                           main_temp->file_count) < 0)
                {
                    status = FAILURE;
                    break;
                }

                // Create subnode temporary pointer
                subnode_t *sub_temp = main_temp->sublink;

                // Traverse subnode linked list
                while(sub_temp != NULL)
                {
                    // Write word count and filename
                    if(fprintf(file, "%d;%s;", sub_temp->word_count,
                               sub_temp->filename) < 0)
                    {
                        status = FAILURE;
                        break;
                    }

                    // Update subnode pointer
                    sub_temp = sub_temp->link;
                }

                if(status == FAILURE)
                {
                    break;
                }

                // Write the record terminator
                if(fprintf(file, "#\n") < 0)
                {
                    status = FAILURE;
                    break;
                }

                // Update main node pointer
                main_temp = main_temp->link;
            }

            if(status == FAILURE)
            {
                break;
            }
        }
    }

    // Close the file and check for errors
    if(fclose(file) != 0)
    {
        status = FAILURE;
    }

    // Check whether saving was successful
    if(status == FAILURE)
    {
        printf("Error!. while saving database\n");
        return FAILURE;
    }

    return SUCCESS;
}
