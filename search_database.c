/***************************************************************************************************************************************************
* Author         : Sukriti Mehrotra
* Date           : 06/02/2025
* File           : search_database.c
* Title          : To search in the database
* Description    : Searches for a word in the database.
****************************************************************************************************************************************************/
#include "inverted_search.h"

int search_database(hash_t *arr, int size)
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
		return 1;
	}

    // Variable to store the word to search
    char word_s[20];
	// Read the word from the user
    printf("Enter the word to search.\n");
    scanf("%s", word_s);
	// Variable to store the calculated hash index
    int index;

	// Calculate the hash index based on the first character of the word
    if (word_s[0] >= 'a' && word_s[0] <= 'z')
    {
        index = word_s[0] % 97;
    }
    else if (word_s[0] >= 'A' && word_s[0] <= 'Z')
    {
        index = word_s[0] % 65;
    }
	// Digits : Index 26
    else if (word_s[0] >= '0' && word_s[0] <= '9')
    {
        index = 26;
    }
	// Special Characters : Index 27
    else
    {
        index = 27;
    }

	// Traverse the main node linked list at the calculated index
    m_node *temp = arr[index].link_h;
    
    while (temp != NULL)
    {
		// Check if the current main node contains the word we are searching for
        if (strcmp(word_s, temp->word) == 0)
        {
			// Print the header for the search results
            printf("\n%-7s %-15s %-12s %-20s %-12s\n", "Index", "Word", "File Count", "File Name", "Word Count");
			printf("--------------------------------------------------------------------------\n");
            
			// Traverse the sub-node linked list to print file details
			s_node *temp_s = temp->link_s;
			// Print main node details
            printf("%-7d %-15s %-13d", index, temp->word, temp->file_count);

			// Flag to handle alignment for the first file
            int is_first_file = 1;

            while(temp_s != NULL)
            {
                if (!is_first_file)
                {
                    // Align subsequent files properly
                    printf("%-7s %-15s %-13s", "", "", "");
                }
				// Print file name and word count
                printf("%-20s %-13d\n", temp_s->file_name, temp_s->word_count);
				// Move to the next sub-node
                temp_s = temp_s->link_s;
				// Update flag after the first file
                is_first_file = 0;
            }
			printf("--------------------------------------------------------------------------\n");
            
			// Word found, return SUCCESS
			return SUCCESS;
        }
		// Move to the next main node
        temp = temp->link_m;
    }
	// Word not found, return FAILURE
    return FAILURE;
}