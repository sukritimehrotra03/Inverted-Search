/***************************************************************************************************************************************************
* Author         : Sukriti Mehrotra
* Date           : 06/02/2025
* File           : display_database.c
* Title          : To display the database
* Description    : Displays the contents of the database.
****************************************************************************************************************************************************/
#include "inverted_search.h"

void display_database(hash_t *arr, int size)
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
		return;
	}

	// Print the header row 
	printf("\n%-7s %-15s %-12s %-18s %-12s\n", "Index", "Word", "File Count", "File Name", "Word Count");
	printf("--------------------------------------------------------------------------\n");

	// Iterate through each index in the hash table
	for (int i = 0; i < size; i++)
	{
		// Start from the head of the main node list
		m_node *temp_m = arr[i].link_h; 

		// Traverse the main node list at the current index
		while (temp_m != NULL)
		{
			// Print the index, word, and file count for the main node
			printf("%-7d %-15s %-13d", i, temp_m->word, temp_m->file_count);

			// Start from the head of the sub-node list
			s_node *temp_s = temp_m->link_s; 
			if (temp_s == NULL)
			{
				// If no sub-nodes exist, just print a newline
				printf("\n");
			}

			// Flag to handle alignment for multiple files
			int is_first_file = 1;

			// Traverse the sub-node list to print file names and word counts
			while (temp_s != NULL)
			{
				if (!is_first_file)
				{
					// Align subsequent files properly
					printf("%-7s %-15s %-13s", "", "", "");
				}
				// Print the file name and word count
				printf("%-18s %-12d\n", temp_s->file_name, temp_s->word_count);
				// Move to the next sub-node
				temp_s = temp_s->link_s; 
				// Mark that the first file has been printed
				is_first_file = 0;		 
			}
			printf("--------------------------------------------------------------------------\n");
			// Move to the next main node
			temp_m = temp_m->link_m; 
		}
	}
}
