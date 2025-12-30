#ifndef INVERTED_SEARCH
#define INVERTED_SEARCH

#include<stdio.h>
#include<stdlib.h>
#include<string.h>

// Macro Definitions
#define SUCCESS 0
#define FAILURE -1

// Structure definition for sub-node
typedef struct subnode
{
    char file_name[50];      // Name of the file where the word is found
    int word_count;          // Number of times the word appears in the file
    struct subnode *link_s;  // Pointer to the next sub-node
}s_node;

// Structure definition for main-node 
typedef struct mainnode
{
    char word[50];           // The string for word 
    int file_count;          // Number of files where the word appears
    struct mainnode *link_m; // Pointer to the next main-node
    s_node *link_s;          // Pointer to the list of sub-nodes 
} m_node;

// Structure definition for hash table node
typedef struct node
{
    int index;             // Index in the hash table
    m_node *link_h;        // Pointer to the the main node
} hash_t;

// Structure definition for single linked list
typedef struct node_sll
{
    char f_name[100];      // Name of the file
    struct node_sll *link; // Pointer to the next node in the list
} Slist;


// Function Prototypes
void create_HT(hash_t *HT, int size);
int read_and_validate_args(int argc, char *argv[], Slist **head);
int insert_at_last(Slist **head, char*);
void print_list(Slist *head);
int create_database(hash_t *arr, Slist *head);
void display_database(hash_t *arr, int size);
int search_database(hash_t *arr, int size);
int save_database(hash_t *arr, int size);
int update_database(hash_t *arr, int size);

#endif