/***************************************************************************************************************************************************
* Author         : Sukriti Mehrotra
* Date           : 06/02/2025
* File           : operations.c
* Title          : To perform initial operations
* Description    : Functions to perform various operations.
****************************************************************************************************************************************************/
#include "inverted_search.h"

// Function to initialize the hash table
void create_HT(hash_t *HT, int size)
{
	// Initialize all the elements of the hash table
	for (int i = 0; i < size; i++)
	{
		// Set the index
		HT[i].index = i;
		// Initialize the main node pointer to NULL
		HT[i].link_h = NULL;
	}
}

// Function to read and validate command-line arguments
int read_and_validate_args(int argc, char *argv[], Slist **head)
{
	int j, k, flag;
	FILE *fptr;
	// Store the xpected file extension in a string
	char ext_check[] = ".txt";
	for (int i = 1; i < argc; i++)
	{
		j = 0, k = 0, flag = 0;
		char str[50];
		// Extract the file extension from the argument
		while (argv[i][j] != '\0')
		{
			if (argv[i][j] == '.')
			{
				flag = 1;
			}

			if (flag == 1)
			{
				str[k++] = argv[i][j];
			}
			j++;
		}
		// NULL-terminate the string
		str[k] = '\0';

		// Check if the file has the correct extension
		if (strcmp(str, ext_check) != 0)
		{
			printf("ERROR: %s does not have correct file extension.\n", argv[i]);
			continue;
		}

		// Open the file to check if it exists
		fptr = fopen(argv[i], "r");
		// Do Error handling
		if (fptr == NULL)
		{
			fprintf(stderr, "ERROR: Unable to open file %s\n", argv[i]);
            perror("fopen");
			continue;
		}

		// Check if the file is empty or not
		// Move to the end of the file
		fseek(fptr, 0, SEEK_END);	 
		// Get the file size
		long file_size = ftell(fptr); 
		// If file size is 0 file does not exist
		if (file_size == 0)
		{
			printf("ERROR: File %s is empty\n", argv[i]);
			fclose(fptr);
			continue;
		}
		fclose(fptr);

		// Check if the file is already in the list
        Slist *temp = *head;
        while (temp != NULL)
        {
            if (strcmp(temp -> f_name, argv[i]) == 0)
            {
                printf("ERROR: File %s is already present.\n", argv[i]);
                break;
            }
            temp = temp->link;
        }

        // If the file is not already in the list, insert it
        if (temp == NULL)
        {
			printf("SUCCESS: File %s inserted into the list.\n", argv[i]);
			// Insert the file name into the linked list
            if(insert_at_last(head, argv[i]) == FAILURE)
			{
				printf("ERROR: Could not insert file name into the list.");
				return FAILURE;
			}
        }
	}
	return SUCCESS;
}

// Function to print the linked list of file names
void print_list(Slist *head)
{
	// If the list is empty
	if (head == NULL)
	{
		printf("INFO : List is empty\n");
	}
	else
	{
		// Print the elements
		while (head)
		{
			printf("%s ", head->f_name);
			head = head->link;
		}
		printf("\n");
	}
}

// Function to insert a file name at the end of the linked list
int insert_at_last(Slist **head, char *data)
{
	// Allocate the memory
	Slist *new = malloc(sizeof(Slist));

	// Vaidate the memory
	if (new == NULL)
	{
		return FAILURE;
	}

	// Copy the file name into the new node and set its link to NULL
	strcpy(new->f_name, data);
	new->link = NULL;

	// If the list is empty, make the new node the head
	if (*head == NULL)
	{
		*head = new;
		return SUCCESS;
	}

	// Create a temporary variable to traverse the Linked List
	Slist *temp = *head;

	// Traverse till temp finds NULL in the link part of a node
	while (temp->link != NULL)
	{
		temp = temp->link;
	}

	// Insert the new node at the end
	temp->link = new;

	return SUCCESS;
}