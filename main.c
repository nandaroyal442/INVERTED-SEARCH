/*

NAME : P.NANDA KISHORE
ID : 26012B_063
DESCRIPTION : This project implements an inverted search engine that allows users to search for words across multiple text files. 
				The program validates input files, creates a database of words and their occurrences, and provides options to display, search, save, and update the database.

SAMPLE INPUT :
./a.out file1.txt file2.txt file3.txt
menu choices : 1.create database 2.display database 3.search database 4.save database 5.update database 6.exit

SAMPLE OUTPUT :

Valid file added: file1.txt
Valid file added: file2.txt
Valid file added: file3.txt

Stored file names:
file1.txt
file2.txt
file3.txt

Select your choice among the following options:
1. Create DataBase
2. Display DataBase
3. Search DataBase
4. Save DataBase
5. Update DataBase
6. Exit
Enter your choice : 1
DataBase created successfully

Select your choice among the following options:
1. Create DataBase
2. Display DataBase
3. Search DataBase
4. Save DataBase
5. Update DataBase
6. Exit
Enter your choice : 3
enter the word to search:are
word 'are' is present in 2 files
In file3.txt = 1 time
In file1.txt = 1 time

Select your choice among the following options:
1. Create DataBase
2. Display DataBase
3. Search DataBase
4. Save DataBase
5. Update DataBase
6. Exit
Enter your choice : 6
Exiting program

*/
/***************************************************************************************************************************************************
*File		:main.c
*Title		:Driver function
*Description	:This function acts like the driver function for the project inverted search
****************************************************************************************************************************************************/

#include "inverted_search.h"


/* Function to check if the file has a .txt extension */
int check_txt_file(const char *filename)
{
	const char *extension = strrchr(filename, '.');

	if (extension != NULL && strcmp(extension, ".txt") == 0)
	{
		return SUCCESS;
	}

	return FAILURE;
}

/* Function to check if the file exists */
int check_file_exists(const char *filename)
{
	FILE *file = fopen(filename, "r");

	if (file == NULL)
	{
		return FAILURE;
	}

	if (file != NULL)
	{
		fclose(file);
	}
	
	return SUCCESS;
}

/* Function to check if the file is empty */
int check_file_empty(const char *filename)
{
	FILE *file = fopen(filename, "r");
	
	int ch;

	if (file == NULL)
	{
		return FAILURE;
	}

	while ((ch = fgetc(file)) != EOF)
	{
		if (!isspace((unsigned char)ch))
		{
			fclose(file);
			return FAILURE;
		}
	}

	fclose(file);
	
	return SUCCESS;
}

/* Function to check for duplicate file names in the linked list */
int check_duplicate(Slist *head, const char *filename)
{
	while (head != NULL)
	{
		if (strcmp(head->filename, filename) == 0)
		{
			return SUCCESS;
		}

		head = head->link;
	}

	return FAILURE;
}


int main(int argc, char *argv[])
{
	Slist *file_list = NULL;

	/* Define the main function here */
	/*
	 * Validate the command line arguments
	 * If valid, call the validate_files function to validate the files
	 * If invalid, print the usage message and exit
	 */

	 /* Validate the command line arguments */
	if(argc < 2)
	{
		printf("Usage: %s <file1> <file2> ... <fileN>\n", argv[0]);	
		return 1;
	}
	

	for(int i = 1; i < argc; i++)
	{
		if (check_txt_file(argv[i]) == SUCCESS)
		{
			if (check_file_exists(argv[i]) == SUCCESS)
			{
				if (check_file_empty(argv[i]) == SUCCESS)
				{
					printf("Error: file is empty: %s\n", argv[i]);
				}
				else
				{
					if (check_duplicate(file_list, argv[i]) == SUCCESS)
					{
						printf("Error: duplicate file: %s\n", argv[i]);
					}
					else
					{
						if (insert_file(&file_list, argv[i]) == SUCCESS)
						{
							printf("Valid file added: %s\n", argv[i]);
						}
						else
						{
							printf("Error: memory allocation failed\n");
						}
					}
				}
			}
			else
			{
				printf("Error: file does not exist: %s\n", argv[i]);
			}
		}
		
		else
		{
			printf("Error: %s is not a .txt file\n", argv[i]);
			break;
		}
		
	}

	print_file_list(file_list);

	int choice;

	do
	{
		printf("\nSelect your choice among the following options:\n");

		printf("1. Create DataBase\n");
		printf("2. Display DataBase\n");
		printf("3. Search DataBase\n");
		printf("4. Save DataBase\n");
		printf("5. Update DataBase\n");
		printf("6. Exit\n");
		printf("Enter your choice : ");

		if (scanf("%d", &choice) != 1)
		{
			printf("Invalid choice\n");

			while (getchar() != '\n');
			continue;
		} 

		switch (choice)
		{
			case 1:

				if (create_database(file_list) == SUCCESS)
				{
				printf("DataBase created successfully\n");
				}
				else
				{
					printf("Database creation failed\n");
				}
				break;

			case 2:
				display_database();
				break;
			case 3:
				search_database();
				break;

			case 4:
				{
					char filename[100];

					printf("Enter file name to save : ");
					scanf("%99s", filename);

					if (save_database(filename) == SUCCESS)
					{
						printf("DataBase saved successfully\n");
					}
					else
					{
						printf("Database save failed\n");
					}
				}
				break;

			case 5:
				{
					char filename[100];

					printf("Enter saved database file name : ");
					scanf("%99s", filename);

					if (update_database(filename, &file_list) == SUCCESS)
					{
						printf("DataBase updated successfully\n");
					}
					else
					{
						printf("Database update failed\n");
					}
				}
				break;

			case 6:
				printf("Exiting program\n");
				break;

			default:
				printf("Invalid choice!. Please select 1 to 6\n");
				
		}
	} while (choice != 6);

	free_database();
	free_file_list(file_list);

	return 0;
	
}







  