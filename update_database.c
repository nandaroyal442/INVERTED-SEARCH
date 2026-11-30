
#include "inverted_search.h"

// Function definition to update database
int update_database(const char *filename, Slist **file_list)
{
    char line[1000];
    char *token;
    int index = -1, i;

    FILE *file;

    // Open database file in read mode
    if(filename == NULL || filename[0] == '\0')
    {
        printf("Invalid database filename\n");
        return FAILURE;
    }

    file = fopen(filename, "r");

    if(file == NULL)
    {
        printf("File not found\n");
        return FAILURE;
    }

    // Read the database file line by line
    while(fgets(line, sizeof(line), file) != NULL)
    {
        // Extract and validate the hash index
        token = strtok(line, ";");

        if(token == NULL || token[0] != '#' || token[1] == '\0')
        {
            fclose(file);
            return FAILURE;
        }

        // Convert the index string to an integer and validate
        index = atoi(token + 1);
        if(index < 0 || index >= HASH_SIZE)
        {
            fclose(file);
            return FAILURE;
        }

        // Create a new main node
        mainnode_t *new_mainnode = malloc(sizeof(mainnode_t));

        if(new_mainnode == NULL)
        {
            fclose(file);
            return FAILURE;
        }

        // Extract word
        token = strtok(NULL, ";");

        if(token == NULL || strlen(token) >= sizeof(new_mainnode->word))
        {
            free(new_mainnode);
            fclose(file);
            return FAILURE;
        }

        strcpy(new_mainnode->word, token);

        // Extract file count
        token = strtok(NULL, ";");

        if(token == NULL)
        {
            free(new_mainnode);
            fclose(file);
            return FAILURE;
        }

        // Convert file count to integer and validate
        new_mainnode->file_count = atoi(token);
        new_mainnode->sublink = NULL;
        new_mainnode->link = NULL;

        // Check file count
        if(new_mainnode->file_count <= 0)
        {
            free(new_mainnode);
            fclose(file);
            return FAILURE;
        }

        subnode_t *sub_temp = NULL;

        // Create subnodes based on file count
        for(i = 0; i < new_mainnode->file_count; i++)
        {
            // Extract word count
            token = strtok(NULL, ";");

            if(token == NULL)
            {
                free(new_mainnode);
                fclose(file);
                return FAILURE;
            }
            // Convert word count to integer and validate
            int word_count = atoi(token);
            if(word_count <= 0)
            {
                free(new_mainnode);
                fclose(file);
                return FAILURE;
            }

            // Extract filename
            token = strtok(NULL, ";");

            if(token == NULL || strlen(token) >= sizeof(((subnode_t *)0)->filename))
            {
                free(new_mainnode);
                fclose(file);
                return FAILURE;
            }

            // Create a new subnode
            subnode_t *new_subnode = malloc(sizeof(subnode_t));

            if(new_subnode == NULL)
            {
                free(new_mainnode);
                fclose(file);
                return FAILURE;
            }

            // Copy filename and word count into the new subnode
            strcpy(new_subnode->filename, token);

            new_subnode->word_count = word_count;
            new_subnode->link = NULL;

            // Insert first subnode
            if(new_mainnode->sublink == NULL)
            {
                new_mainnode->sublink = new_subnode;
            }
            else
            {
                sub_temp->link = new_subnode;
            }

            sub_temp = new_subnode;
        }

        // Check the record terminator
        token = strtok(NULL, ";\r\n");

        if(token == NULL || strcmp(token, "#") != 0 ||
           strtok(NULL, ";\r\n") != NULL)
        {
            free(new_mainnode);
            fclose(file);
            return FAILURE;
        }

        // Insert main node into hash table
        if(hash_table[index] == NULL)
        {
            hash_table[index] = new_mainnode;
        }
        else
        {
            mainnode_t *main_temp = hash_table[index];

            // Traverse until the last main node
            while(main_temp->link != NULL)
            {
                main_temp = main_temp->link;
            }

            // Insert new main node at the end
            main_temp->link = new_mainnode;
        }
    }

    // Close database file
    fclose(file);

    //printf("Database updated successfully\n");

    return SUCCESS;
}


