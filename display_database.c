/***************************************************************************************************************************************************
*File           :display_output.c
*Title          :To display  the results.
*Description    :When all the words are searched the ouput list is formed. In this the file with max count
		:(representing maximum word match ) can be selected and displayed. For advanced searched,
		:(weightage of words stored in database linkedlist) can also be used. So the results will be more
		:accurate.
****************************************************************************************************************************************************/

#include "inverted_search.h"

// Function definition to display database
void display_database(void)
{
    int i;

    printf("--------------------------------------------------------------------------------\n");
    printf("%-20s  %12s       %-15s  %10s\n",
           "Word", "File Count", "Filename", "Word Count");
    printf("--------------------------------------------------------------------------------\n");

    // Run for loop to traverse all 27 indexes in hash table
    for(i = 0; i < HASH_SIZE; i++)
    {
        // Check whether current hash table index is NULL or not
        if(hash_table[i] != NULL)
        {
            // Create main node temporary pointer
            mainnode_t *main_temp = hash_table[i];

            // Run while loop until main node pointer reaches NULL
            while(main_temp != NULL)
            {
                // Create subnode temporary pointer
                subnode_t *sub_temp = main_temp->sublink;

                // Run while loop until subnode pointer reaches NULL
                while(sub_temp != NULL)
                {
                    printf("%-20s  %12d      %-15s  %10d\n",
                           main_temp->word, main_temp->file_count,
                           sub_temp->filename, sub_temp->word_count);

                    // Update subnode temporary pointer
                    sub_temp = sub_temp->link;
                }

                // Update main node temporary pointer
                main_temp = main_temp->link;
            }
        }
    }
}
