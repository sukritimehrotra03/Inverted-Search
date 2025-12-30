/***************************************************************************************************************************************************
* Author         : Sukriti Mehrotra
* Date           : 06/02/2025
* File           : update_database.c
* Title          : To update the database
* Description    : Updates the database from a backup file.
****************************************************************************************************************************************************/
#include "inverted_search.h"
#include <stdio_ext.h>

int update_database(hash_t *arr, int size)
{
    // Check if the database is already populated
    for (int i = 0; i < size; i++)
    {
        // If any index has a main node, the database is not empty
        if (arr[i].link_h != NULL)
        {
            printf("ERROR: Database is not empty.\n");
            return FAILURE;
        }
    }

    // File pointer for the backup file
    FILE *fptr;
    // Variable to store the backup file name
    char f_name[50];
    // Variables to check the backup file format
    char ch1, ch2;

    // Ask the user to enter the backup file name
    printf("Enter a backup file name: \n");
    scanf("%s", f_name);
    __fpurge(stdin);

    int j = 0, k = 0, flag = 0;
    // Variable to extract the file extension
    char str[50];
    // Expected file extension
    char ext_check[] = ".txt";

    // Extract the file extension from the entered file name
    while (f_name[j] != '\0')
    {
        // Flag to indicate the start of the file extension
        if (f_name[j] == '.')
        {
            flag = 1;
        }

        // Copy the file extension
        if (flag == 1)
        {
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

    // Open the backup file in read mode
    fptr = fopen(f_name, "r");
    // Do Error handling
    if (fptr == NULL)
    {
        fprintf(stderr, "ERROR: Unable to open file %s\n", f_name);
        perror("fopen");
        return FAILURE;
    }

    // Check if the file is empty
    // Move to the end of the file
    fseek(fptr, 0, SEEK_END);     
    // Get the file size
    long file_size = ftell(fptr); 
    if (file_size == 0)
    {
        printf("ERROR: File %s is empty\n", f_name);
        return FAILURE;
    }

    // Check if the file is a valid backup file by verifying its format
    // Move to the second last character
    fseek(fptr, -2, SEEK_END);
    // Read the second last character
    fread(&ch1, 1, 1, fptr);
    // Move to the beginning of the file
    fseek(fptr, 0, SEEK_SET);
    // Read the first character
    fread(&ch2, 1, 1, fptr);

    // Check if the file starts and ends with '#'
    if (ch1 != '#' || ch2 != '#')
    {
        printf("ERROR: File %s is not a backup file.\n", f_name);
        return FAILURE;
    }

    // Reset file pointer to the beginning
    fseek(fptr, 0, SEEK_SET);

    // Read and traverse the file
    // Buffer to store each line read from the file
    char str_read[256];
    // Read each line from the file
    while (fscanf(fptr, "%s", str_read) != EOF)
    {
        int index, file_count, word_count;
        char word[20], file_name[20];

        // Tokenize the string using ';' and '#'
        char *token = strtok(str_read, ";#");
        // Skip invalid lines
        if (token == NULL)
        {
            continue; 
        }

        // Extract index
        // Convert the token to an integer
        index = atoi(token); 

        // Extract word
        // Extract the next token
        token = strtok(NULL, ";#");
        if (token == NULL)
        {
            continue;
        }
        // Copy the word into the variable
        strcpy(word, token);

        // Extract file_count
        // Extract the next token
        token = strtok(NULL, ";#");
        if (token == NULL)
        {
            continue;
        }
        // Convert the token to an integer
        file_count = atoi(token);

        // Create a new main-node
        // Allocate memory for the main node
        m_node *new_main_node = (m_node *)malloc(sizeof(m_node)); 
        // Validate the allocated memory
        if (new_main_node == NULL)
        {
            fclose(fptr);
            return FAILURE;
        }
        // Copy the word into the main node
        strcpy(new_main_node->word, word);
        // Set the file count
        new_main_node->file_count = file_count;
        // Initialize the sub-node pointer to NULL
        new_main_node->link_s = NULL;
        // Initialize the next main-node pointer to NULL
        new_main_node->link_m = NULL;

        // Extract file_name and word_count for each sub-node
        for (int i = 0; i < file_count; i++)
        {
            // Extract the next token
            token = strtok(NULL, ";#");
            if (token == NULL)
            {
                break;
            }
            // Copy the file name into the variable
            strcpy(file_name, token);

            // Extract the next token
            token = strtok(NULL, ";#");
            if (token == NULL)
            {
                break;
            }
            // Convert the token to an integer
            word_count = atoi(token);

            // Create a new sub-node
            // Allocate memory for the sub-node
            s_node *new_sub_node = (s_node *)malloc(sizeof(s_node)); 
            // Validate the allocated memory 
            if (new_sub_node == NULL)
            {
                fclose(fptr);
                return FAILURE;
            }
            // Copy the file name into the sub-node
            strcpy(new_sub_node->file_name, file_name); 
            // Set the word count
            new_sub_node->word_count = word_count;       
            // Initialize the next sub-node pointer to NULL
            new_sub_node->link_s = NULL;                

            // Add sub-node to the main-node
            // If no sub-nodes exist, set this as the first
            if (new_main_node->link_s == NULL)
            {
                new_main_node->link_s = new_sub_node;
            }
            else
            {
                s_node *temp = new_main_node->link_s;
                // Traverse to the end of the sub-node list
                while (temp->link_s != NULL) 
                {
                    temp = temp->link_s;
                }
                // Add the new sub-node at the end
                temp->link_s = new_sub_node; 
            }
        }

        // Add the main-node to the hash table
        // If no main-node exists at this index
        if (arr[index].link_h == NULL) 
        {
            // Set this as the first main-node
            arr[index].link_h = new_main_node;
        }
        else
        {
            m_node *temp = arr[index].link_h;
            // Traverse to the end of the main-node list
            while (temp->link_m != NULL) 
            {
                temp = temp->link_m;
            }
            // Add the new main-node at the end
            temp->link_m = new_main_node; 
        }
    }

    // Close the backup file
    fclose(fptr);
    // Return SUCCESS after updating the database
    return SUCCESS;
}