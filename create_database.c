
/***************************************************************************************************************************************************
*File           :create_database.c
*Title          :To create the database
*Description    :The list of the files can be provided by storing all the file names in another file, FileList the names of the files which
                 are to be documented are provided by this file. When a file is added or removed, FileList is changed accordingly.
                 So read the file names and start indexing.
****************************************************************************************************************************************************/

#include "inverted_search.h"

/* Global hash table declaration */
mainnode_t *hash_table[HASH_SIZE];

/* Function definition to create the database */
int create_database(Slist *file_list)
{
    /* Declare a character array to store the word */
    char word[100];

    /* Create a temporary pointer and assign the head of filename list */
    Slist *temp = file_list;

    /* Traverse the filename linked list until temp reaches NULL */
    while (temp != NULL)
    {
        /* Open the current filename in read mode */
        FILE *file = fopen(temp->filename, "r");

        /* Check whether the file is opened successfully or not */
        if (file == NULL)
        {
            printf("Unable to open file %s\n", temp->filename);
            return FAILURE;
        }

        /* Read each word from the current file until EOF is reached */
        while (fscanf(file, "%99s", word) == 1)
        {
            /* Declare a variable to store the hash index */
            int index;

            /* Check whether the first character is between a and z */
            if (word[0] >= 'a' && word[0] <= 'z')
            {
                /* Calculate the index by subtracting ASCII value of a */
                index = word[0] - 'a';
            }
            /* Check whether the first character is between A and Z */
            else if (word[0] >= 'A' && word[0] <= 'Z')
            {
                /* Calculate the index by subtracting ASCII value of A */
                index = word[0] - 'A';
            }
            else
            {
                /* Assign the last hash index for digits and special characters */
                index = HASH_SIZE - 1;
            }

            /* Get the address of the main node at the calculated index */
            mainnode_t *main_temp = hash_table[index];

            /* Traverse the main node list until the word is found or list ends */
            while (main_temp != NULL)
            {	
				if (strcmp(main_temp->word, word) == 0)
    			{
        			break;
    			}

                /* Move the pointer to the next main node */
                main_temp = main_temp->link;
            }

            /* Check whether the current word is not available in the main node list */
            if (main_temp == NULL)
            {
                /* Allocate memory for a new main node */
                mainnode_t *new_mainnode = malloc(sizeof *new_mainnode);

                /* Declare a pointer to create a new subnode */
                subnode_t *new_subnode;

                /* Check whether main node memory allocation is successful */
                if (new_mainnode == NULL)
                {
                    /* Close the opened file */
                    fclose(file);

                    /* Return failure if memory allocation is unsuccessful */
                    return FAILURE;
                }

                /* Allocate memory for a new subnode */
                new_subnode = malloc(sizeof *new_subnode);

                /* Check whether subnode memory allocation is successful */
                if (new_subnode == NULL)
                {
                    /* Free the already allocated main node memory */
                    free(new_mainnode);

                    /* Close the opened file */
                    fclose(file);

                    /* Return failure */
                    return FAILURE;
                }

                /* Copy the current word into the main node */
                strcpy(new_mainnode->word, word);

                /* Initialize file count to 1 for the first file */
                new_mainnode->file_count = 1;

                /* Connect the main node to its subnode */
                new_mainnode->sublink = new_subnode;

                /* Connect the new main node to the existing hash table list */
                new_mainnode->link = hash_table[index];

                /* Copy the current filename into the subnode */
                strcpy(new_subnode->filename, temp->filename);

                /* Initialize word count to 1 for the first occurrence */
                new_subnode->word_count = 1;

                /* Initialize subnode link to NULL */
                new_subnode->link = NULL;

                /* Store the new main node address in the hash table */
                hash_table[index] = new_mainnode;
            }
            else
            {
                /* Word is already present: get the address of its subnode list */
                subnode_t *sub_temp = main_temp->sublink;

                /* Traverse the subnode list to check the current filename */
                while (sub_temp != NULL )
                {
					if (strcmp(sub_temp->filename, temp->filename) == 0)
					{
						break;
					}
					
                    /* Move to the next subnode */
                    sub_temp = sub_temp->link;
                }

                /* Check whether the current filename is already available */
                if (sub_temp != NULL)
                {
                    /* Same word and same file: increment the occurrence count */
                    sub_temp->word_count++;
                }
                else
                {
                    /* Same word but a different file: create a new subnode */
                    subnode_t *new_subnode = malloc(sizeof *new_subnode);

                    /* Check whether memory allocation is successful */
                    if (new_subnode == NULL)
                    {
                        /* Close the opened file */
                        fclose(file);

                        /* Return failure */
                        return FAILURE;
                    }

                    /* Copy the current filename into the new subnode */
                    strcpy(new_subnode->filename, temp->filename);

                    /* Initialize word count to 1 in the new file */
                    new_subnode->word_count = 1;

                    /* Connect the new subnode to the existing subnode list */
                    new_subnode->link = main_temp->sublink;

                    /* Insert the new subnode at the beginning of the list */
                    main_temp->sublink = new_subnode;

                    /* Increase file count because the word is present in another file */
                    main_temp->file_count++;
                }
            }
        }

        /* Close the current file after reading all words */
        fclose(file);

        /* Move to the next filename node in the linked list */
        temp = temp->link;
    }

    /* Return SUCCESS after processing all filenames and words */
    return SUCCESS;
}

void free_database(void)
{
    for (int i = 0; i < HASH_SIZE; i++)
    {
        mainnode_t *main_temp = hash_table[i];

        while (main_temp != NULL)
        {
            mainnode_t *next_main = main_temp->link;
            subnode_t *sub_temp = main_temp->sublink;

            while (sub_temp != NULL)
            {
                subnode_t *next_sub = sub_temp->link;
                free(sub_temp);
                sub_temp = next_sub;
            }

            free(main_temp);
            main_temp = next_main;
        }

        hash_table[i] = NULL;
    }
}
