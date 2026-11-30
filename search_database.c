/***************************************************************************************************************************************************
*File           :search.c
*Title          :To search the words.
*Description    :Each word is now used to search in the linkedlist. The word has to be compared with
		:each word in the linked list. When found, the file details can be retrieved. Since the
		:linkedlist is in sorted order, the complexity of searching the word in the complete list
		:can be avoided. While string comparison, if the word in linkedlist is greater than the
		:word to be search, it shows the word doesnt exists in the list,
****************************************************************************************************************************************************/
#include "inverted_search.h"

void search_database(void)
{
    char word[100];
	int index;
	int found = 0;

	/*Read the word to search*/
	printf("enter the word to search:");
	if (scanf("%99s", word) != 1)
	{   
		printf("Unable to read the search word\n");
		return;
	}

	// Find the hash index
	if(word[0] >= 'a' && word[0] <= 'z')
	{
		index = word[0] - 'a';
	}
	else if(word[0] >= 'A' && word[0] <= 'Z')
	{
		index = word[0] - 'A';
	}
	else
	{
		index = 26;
	}

	/* Traverse the main node list at the calculated index */
	mainnode_t *main_temp = hash_table[index];

	while(main_temp != NULL)
	{
		/* Compare the current word in the main node with the search word */
		if(strcmp(main_temp->word,word) == 0)
		{
			found = 1;

			if(main_temp->file_count == 1)
			{
				printf("word '%s' is present in %d file\n", word, main_temp->file_count);
			}
			else
			{
				printf("word '%s' is present in %d files\n", word, main_temp->file_count);
			}

			/* Traverse the subnode list to display file details */
			subnode_t *sub_temp = main_temp->sublink;

			while(sub_temp != NULL)
			{
				/* Display the filename and word count for each subnode */
				if(sub_temp->word_count == 1)
				{
					printf("In %s = %d time\n", sub_temp->filename,
						sub_temp->word_count);
				}
				else
				{
					printf("In %s = %d times\n", sub_temp->filename,
						sub_temp->word_count);
				}

				sub_temp = sub_temp->link;
			}

			break;
		}

		main_temp = main_temp->link;
	}

	/* If the word was not found in the database, display a message */
	if(!found)
	{
		printf("the word '%s' is not present in the database\n", word);
	}
}
