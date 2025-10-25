/******************************************************************************
 *  File Name   : update_database.c
 * 
 *  Description :
 *      This file contains the function definition for updating the
 *      inverted index database with new files or words.
 ******************************************************************************/


#include "header.h"

int update_database(hash_t arr[], int size, flist **head)
{
    char filename[50];
    printf("Enter filename to add: ");
    scanf("%s", filename);

    // 1. Check extension is .txt
    if (strstr(filename, ".txt") == NULL)
    {
        printf("Error: File extension is not .txt\n");
        return FAILURE;
    }

    // 2. Check file exists
    FILE *fptr = fopen(filename, "r");
    if (fptr == NULL)
    {
        printf("Error: File not present\n");
        return FAILURE;
    }

    // 3. Check file is not empty
    fseek(fptr, 0, SEEK_END);
    if (ftell(fptr) == 0)
    {
        printf("Error: File is empty\n");
        fclose(fptr);
        return FAILURE;
    }
    rewind(fptr);

    fclose(fptr);

    // 4. Check duplicate in linked list
    flist *temp = *head;
    while (temp != NULL)
    {
        if (strcmp(temp->filename, filename) == 0)
        {
            printf("Error: File is duplicate\n");
            return FAILURE;
        }
        temp = temp->link;
    }

    // 5. Insert at last
    int ret = insert_at_last(head, filename);
    if (ret == FAILURE)
    {
        printf("Error: Could not insert file\n");
        return FAILURE;
    }

    printf("File '%s' added successfully to list.\n", filename);
    return SUCCESS;
}

