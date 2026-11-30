
#include "inverted_search.h"

/* Function to insert a new file name into the linked list */
int insert_file(Slist **head, const char *filename)
{
	Slist *new_node = malloc(sizeof(Slist));

	if (new_node == NULL)
	{
		return FAILURE;
	}

	/* Copy the filename into the new node, ensuring it is null-terminated */
	strcpy(new_node->filename, filename);
	
	new_node->filename[sizeof(new_node->filename) - 1] = '\0';

	new_node->link = NULL;

	if (*head == NULL)
	{
		*head = new_node;
	}
	else
	{
		Slist *temp = *head;

		while (temp->link != NULL)
		{
			temp = temp->link;
		}

		temp->link = new_node;
	}

	return SUCCESS;
}

/* Function to print the list of stored file names */
void print_file_list(Slist *head)
{
	printf("\nStored file names:\n");

	while (head != NULL)
	{
		printf("%s\n", head->filename);

		head = head->link;
	}
}

/* Function to free the memory allocated for the linked list */
void free_file_list(Slist *head)
{
	while (head != NULL)
	{
		Slist *temp = head;

		head = head->link; //move to the next node

		free(temp);
	}
}