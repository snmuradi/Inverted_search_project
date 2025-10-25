/******************************************************************************
 *  File Name   : save_database.c
 * 
 *  Description :
 *      This file contains the function definition for saving the
 *      inverted index database into a text file.
 ******************************************************************************/


#include "header.h"

int save_database(hash_t arr[], int size)
{
    char filename[50];
    printf("Enter filename to save the database: ");
    scanf("%s", filename);

    // Ensure .txt extension
    if (strstr(filename, ".txt") == NULL)
    {
        strcat(filename, ".txt");
    }

    FILE *fptr = fopen(filename, "w");
    if (fptr == NULL)
    {
        printf("Error: Could not create file '%s'\n", filename);
        return FAILURE;
    }

    fprintf(fptr, "-------------------------------------------------------------------\n");
    fprintf(fptr, "ind_no   word        file_count      filename        word_count\n");
    fprintf(fptr, "-------------------------------------------------------------------\n");

    for (int i = 0; i < size; i++)
    {
        if (arr[i].link != NULL)
        {
            mnode *mtemp = arr[i].link;
            int first_index_printed = 0;

            while (mtemp != NULL)
            {
                if (!first_index_printed)
                {
                    fprintf(fptr, "[%d]    %-15s %-10d", i, mtemp->word, mtemp->filecount);
                    first_index_printed = 1;
                }
                else
                {
                    fprintf(fptr, "        %-15s %-10d", mtemp->word, mtemp->filecount);
                }

                snode *stemp = mtemp->slink;

                if (stemp != NULL)
                {
                    fprintf(fptr, "%-15s %-10d\n", stemp->fname, stemp->wordcount);
                    stemp = stemp->slink;
                }
                else
                {
                    fprintf(fptr, "\n");
                }

                while (stemp != NULL)
                {
                    fprintf(fptr, "                    %-15s %-10d\n", stemp->fname, stemp->wordcount);
                    stemp = stemp->slink;
                }

                mtemp = mtemp->mlink;
            }
        }
    }

    fprintf(fptr, "-------------------------------------------------------------------\n");
    fclose(fptr);

    printf("Database saved successfully to '%s'\n", filename);
    return SUCCESS;
}

