/***************************************************************************************************************************************************
* Author         : Sukriti Mehrotra
* Date           : 06/02/2025
* File           : save_database.c
* Title          : To save the database
* Description    : Saves the database to a backup file.
****************************************************************************************************************************************************/
#include "inverted_search.h"
#include <stdio_ext.h>

int save_database(hash_t *arr, int size)
{
	// Flag to check if the database is empty
	int is_empty = 0;
	
	// Check if the database is empty by iterating through the hash table
	for(int i = 0; i < size; i++)
	{
		// If any index has a main node, the database is not empty
		if(arr[i].link_h != NULL)
		{
			is_empty = 1;
			break;
		}
	}
    
	// If the database is empty, print an error message and return failure
	if(!is_empty)
	{
		printf("ERROR: Database is empty.\n");
		return FAILURE;
	}

	// Variable to store the backup file name
	char f_name[50];
	// Variable to handle user input for overwriting files
	char ch;
	// File pointer for the backup file
	FILE *fptr;

	// Loop to get a valid backup file name from the user
	do
	{
		// Reset the overwrite flag
		ch = '\0';
		// Read the file name from the user
		printf("Enter a backup file name: \n");
		scanf("%s", f_name);
		// Clear the input buffer
		__fpurge(stdin);

		int j = 0, k = 0, flag = 0;
		// Variable to extract the file extension
		char str[50];
		// Expected file extension
		char ext_check[] = ".txt";

		// Extract the file extension from the entered file name
		while (f_name[j] != '\0')
		{
			if (f_name[j] == '.')
			{
				 // Flag to indicate the start of the file extension
				flag = 1;
			}

			if (flag == 1)
			{
				// Copy the file extension
				str[k++] = f_name[j];
			}
			j++;
		}
		// Null-terminate the extracted extension
		str[k] = '\0';

		// Check if the file extension is correct
		if (strcmp(str, ext_check) != 0)
		{
			printf("ERROR: %s does not have correct file extension.\n", f_name);
			return FAILURE;
		}

		// Open the file in append mode to check if it exists and is not empty
		fptr = fopen(f_name, "a+");
		// Do Error handling
		if (fptr == NULL)
		{
			fprintf(stderr, "ERROR: Unable to open file %s\n", f_name);
			return FAILURE;
		}

		// Move to the end of the file
		fseek(fptr, 0, SEEK_END);	 
		// Get the file size
		long file_size = ftell(fptr); 
		// If the file is not empty
		if (file_size != 0)
		{
			printf("ERROR: File %s is not empty\n", f_name);
			// Ask the user if they want to overwrite the file
			printf("Do you want to overwrite the present data? (Y/N)\n");
			scanf("%c", &ch);
			__fpurge(stdin);
		}
		// Close the file
		fclose(fptr);
	} while (ch == 'N' || ch == 'n'); // Repeat if the user chooses not to overwrite

	// Open the file in write mode to save the database
	fptr = fopen(f_name, "w");
	// Do Error handling
	if (fptr == NULL)
	{
		fprintf(stderr, "ERROR: Unable to open file %s\n", f_name);
		return FAILURE;
	}

	// Iterate through each index in the hash table
	for (int i = 0; i < size; i++)
	{
		// Start from the head of the main node list
		m_node *temp_m = arr[i].link_h; 

		// Traverse the main node list at the current index
		while (temp_m != NULL)
		{
			// Print the index, word, and file count for the main node in the file
			fprintf(fptr, "#%d;%s;%d;", i, temp_m->word, temp_m->file_count);
			
			// Start from the head of the sub-node list
			s_node *temp_s = temp_m->link_s; 

			if (temp_s == NULL)
			{
				// If no sub-nodes exist, just print a newline
				printf("\n");
			}

			// Traverse the sub-node list to print file names and word counts in the file
			while (temp_s != NULL)
			{
				fprintf(fptr, "%s;%d;", temp_s->file_name, temp_s->word_count);
				temp_s = temp_s->link_s; // Move to the next sub-node
			}
			// End the line for the current main node
			fprintf(fptr, "#\n");
			// Move to the next main node
			temp_m = temp_m->link_m; 
		}
	}
	// Close the backup file
	fclose(fptr);
	// Return SUCCESS after saving the database
	return SUCCESS;
}