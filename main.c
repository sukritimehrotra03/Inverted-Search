/***************************************************************************************************************************************************
 * Author		 : Sukriti Mehrotra
 * Date			 : 06/02/2025
 * Project Title : Inverted Search
 * File			 : main.c
 * Description	 : The purpose of this project is to implement the inverted search using Hash Algorithms.
 ****************************************************************************************************************************************************/
#include "inverted_search.h"

// Driver Function
int main(int argc, char *argv[])
{
	if (argc < 2)
	{
		printf("Usage: ./Inverted_Search.exe <file_name1.txt> <file_name2.txt> <...>\n");
		return 1;
	}

	// Variables for user choice and a flag to ensure database creation happens only once
	int choice, once = 1;
	// Hash table array with 28 indices
	hash_t arr[28];
	// Initialize the hash table
	create_HT(arr, 28);
	// Head pointer for the linked list of file names
	Slist *head = NULL;

	// Validate and read command-line arguments (file names)
	if (read_and_validate_args(argc, argv, &head) == SUCCESS)
	{
		// Print the list of valid files
		printf("INFO: Files present in the list are\n");
		print_list(head); 
	}

	// Main menu loop
	while(1)
	{
		printf("\nEnter your choice:\n");
		printf("1. Create Database\n");
		printf("2. Display Database\n");
		printf("3. Search Database\n");
		printf("4. Save Database\n");
		printf("5. Update Database\n");		
		printf("6. Exit\n");

		// Read user choice
		scanf("%d", &choice);

		switch(choice)
		{
			case 1:
				// Create the database only once
				if(once == 1)
				{
					// Create the database
					if(create_database(arr, head) == SUCCESS);
					{
						printf("SUCCESS: Database Created.\n");
					}
					// Set flag to prevent creating the database again
					once = 0;
				}
				// Database already created
				else
				{
					printf("ERROR : Database is upto date.\n");
				}
				break;
			case 2:
				// Display the database
				display_database(arr, 28);
				break;
			case 3: 
				// Search for a word in the database
				if(search_database(arr, 28) == FAILURE)
				{
					printf("INFO: Word Not Found in the database. \n");
				}
				break;
			case 4:
				// Save the database to a file
				if(save_database(arr, 28) == SUCCESS)
				{
					printf("SUCCESS: Database saved.\n");
				}
				else
				{
					printf("ERROR: Database could not be saved.\n");
				}
				break;
			case 5: 
				// Update the database from a backup file
				if(update_database(arr, 28) == SUCCESS)
				{
					printf("SUCCESS: Database updated.\n");
				}
				else
				{
					printf("ERROR: Database could not be updated.\n");
				}
				break;
			case 6:
				// Exit the program
				return 1;
			default:
				// Invalid user input
				printf("Invalid Choice.\n");
		}
	}
	return 0;
}