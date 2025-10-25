/******************************************************************************
 *  File Name   : read_and_validate.c
 * 
 *  Description :
 *      This file contains the function definition for reading and
 *      validating input files before creating the database.
 ******************************************************************************/


#include "header.h"

int read_and_validate(int argc, char *argv[], flist **head)
{
    for(int i = 1; i < argc; i++)
    {
        if(strstr(argv[i], ".txt") != NULL)
        {
            FILE *fptr = fopen(argv[i], "r");
            if(fptr != NULL)
            {
                fseek(fptr, 0, SEEK_END);
                if(ftell(fptr) != 0)
                {
                    int ret = insert_at_last(head, argv[i]);
                    if(ret == 0)
                    {
                        printf("Error: %s is a duplicate file\n", argv[i]);
                    }
                }
                else
                {
                    printf("Error: %s the file is empty\n",argv[i]);
                }
            }
            else
            {
                printf("Error: %s file is not present\n", argv[i]);
            }
        }
        else
        {
            printf("Error: %s file extension is not .txt\n",argv[i]);
        }
    }
    return SUCCESS;
}

int insert_at_last(flist **head, char *filename)
{
    flist *new = malloc(sizeof(flist));
    if (new == NULL)
        return FAILURE;

    strcpy(new->filename, filename);
    new->link = NULL;

    if (*head == NULL)  // first node
    {
        *head = new;
        return SUCCESS;
    }

    // check for duplicates
    flist *temp = *head;
    while (temp->link != NULL)
    {
        if (strcmp(temp->filename, filename) == 0)
        {
            free(new);
            return FAILURE;  // duplicate found
        }
        temp = temp->link;
    }

    // check last node
    if (strcmp(temp->filename, filename) == 0)
    {
        free(new);
        return FAILURE;  // duplicate
    }

    temp->link = new;
    return SUCCESS;
}
