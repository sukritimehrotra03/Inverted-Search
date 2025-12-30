/***************************************************************************************************************************************************
* Author         : Sukriti Mehrotra
* Date           : 06/02/2025
* File           : create_database.c
* Title          : To create the database
* Description    : Creates the database by processing files and inserting the data into the hash table.
****************************************************************************************************************************************************/
#include "inverted_search.h"

// Function to create a database (hash table) from words in files
int create_database(hash_t *arr, Slist *head)
{
	// File pointer to read files
	FILE *fptr;
	// Index in the hash table	   
	int index;	    
	// Buffer to store words read from files
	char word[50];

	// Traverse the list of files
	while (head != NULL)
	{
		// Check if the file is already in the database
		int file_exists = 0;
		// Loop to traverse through the hash table
		for (int i = 0; i < 28; i++) 
		{
			// Initialize temporary mainnode with mainnode in the hash table
			m_node *temp_m = arr[i].link_h; 
			// Loop to traverse through the main nodes
			while (temp_m != NULL)
			{
				// Initialize temporary subnode with subnode in the mainnode
				s_node *temp_s = temp_m->link_s;
				// Loop to traverse through the sub nodes 
				while (temp_s != NULL)
				{
					// Check if the file exists in the database
					if (strcmp(temp_s->file_name, head->f_name) == 0) 
					{
						// File already exists in the database
						file_exists = 1; 
						break;
					}
					// Update to the next node
					temp_s = temp_s->link_s; 
				}
				if (file_exists)
				{
					break;
				}
				// Update to the next node
				temp_m = temp_m->link_m; 
			}
			if (file_exists)
			{
				break;
			}
		}

		// If the file is already in the database, skip it
		if (file_exists)
		{
			printf("INFO: File %s is already in the database.\n", head->f_name);
			head = head->link;
			continue;
		}

		// Open the current file
		fptr = fopen(head->f_name, "r");
		if (fptr == NULL)
		{
			fprintf(stderr, "ERROR: Unable to open file %s\n", head->f_name);
			// Return failure if the file cannot be opened
			return FAILURE; 
		}

		// Read words from the file one by one
		while (fscanf(fptr, "%s", word) != EOF)
		{
			// Calculate the hash table index based on the first character of the word
			if (word[0] >= 'a' && word[0] <= 'z')
			{
				index = word[0] % 97; 
			}
			else if (word[0] >= 'A' && word[0] <= 'Z')
			{
				index = word[0] % 65; 
			}
			// Numbers: index 26
			else if (word[0] >= '0' && word[0] <= '9')
			{
				index = 26; 
			}
			// Special characters: index 27
			else
			{
				index = 27; 
			}

			// Traverse the main node list at the calculated index
			m_node *temp_m = arr[index].link_h; 
			// Keep track of the previous main node
			m_node *prev_m = NULL;				

			// Loop to traverse through the main nodes
			while (temp_m != NULL)
			{
				// Check if the word already exists in the hash table
				if (strcmp(temp_m->word, word) == 0)
				{
					// Check if the current file is already linked
					s_node *temp_s = temp_m->link_s; 
					// Keep track of the previous sub-node
					s_node *prev_s = NULL;			 
					// Loop to traverse through the sub nodes
					while (temp_s != NULL)
					{
						// If the file is already linked, increment the word count
						if (strcmp(head->f_name, temp_s->file_name) == 0)
						{
							temp_s->word_count++;
							break;
						}
						// Move to the next sub-node
						prev_s = temp_s;
						temp_s = temp_s->link_s; 
					}

					// If the file is not linked, create a new sub-node for it
					if (temp_s == NULL)
					{
						// Allocate memory
						s_node *new_sub = malloc(sizeof(s_node));
						// Validated the allocated memory
						if (new_sub == NULL)
						{
							// Close the file 
							fclose(fptr);	
							// Return FAILURE if memory allocation fails
							return FAILURE; 
						}
						// Set the file name
						strcpy(new_sub->file_name, head->f_name); 
						// Initialize word count
						new_sub->word_count = 1;
						// Set link part of sub-node to NULL				  
						new_sub->link_s = NULL;
						// Link the new sub-node					  
						prev_s->link_s = new_sub;
						// Increment file count				  
						temp_m->file_count++;					  
					}
					// Exit the main node loop since the word was found
					break; 
				}
				// Move to the next main node
				prev_m = temp_m;
				temp_m = temp_m->link_m; 
			}

			// If the word was not found in the hash table, create a new main node and sub-node
			if (temp_m == NULL)
			{
				// Create a new sub-node for the current file
				s_node *new_sub = malloc(sizeof(s_node));
				if (new_sub == NULL)
				{
					// Close the file
					fclose(fptr);	
					// Return FAILURE if memory allocation fails
					return FAILURE; 
				}
				// Set the file name
				strcpy(new_sub->file_name, head->f_name);  
				// Initialize word count
				new_sub->word_count = 1;
				// Set the link part of sub-node to NULL				 
				new_sub->link_s = NULL;					  

				// Create a new main node for the word
				m_node *new_main = malloc(sizeof(m_node));
				if (new_main == NULL)
				{
					// Free the sub-node
					free(new_sub);	 
					// Close the file
					fclose(fptr);	  
					// Return FAILURE if memory allocation fails
					return FAILURE;
				}
				// Set the word
				strcpy(new_main->word, word); 
				// Initialize file count
				new_main->file_count = 1;	  
				// Link the sub-node
				new_main->link_s = new_sub;	  
				// Set next main node to NULL
				new_main->link_m = NULL;	  

				// Insert the new main node into the hash table
				if (prev_m == NULL)
				{
					// If no previous node, set as head
					arr[index].link_h = new_main; 
				}
				else
				{
					// Otherwise, link to the previous node
					prev_m->link_m = new_main; 
				}
			}
		}
		// Close the file after processing
		fclose(fptr);	   
		// Move to the next file in the list
		head = head->link; 
	}
	// Return SUCCESS after processing all files
	return SUCCESS; 
}