/******************************************************************************
 *  File Name   : display_database.c
 * 
 *  Description :
 *      This file contains the function definition for displaying the
 *      inverted index database.
 ******************************************************************************/


#include "header.h"

void display_database(hash_t arr[], int size)
{
    printf("-------------------------------------------------------------------\n");
    printf("ind_no   word         file_count      filename        word_count\n");
    printf("-------------------------------------------------------------------\n");

    for (int i = 0; i < size; i++)
    {
        if (arr[i].link != NULL)  // if index has data
        {
            mnode *mtemp = arr[i].link;
            int first_index_printed = 0; // flag to print index only once per group

            while (mtemp != NULL)
            {
                // Print index only once
                if (!first_index_printed)
                {
                    printf("[%d]    %-15s %-10d", i, mtemp->word, mtemp->filecount);
                    first_index_printed = 1;
                }
                else
                {
                    printf("        %-15s %-10d", mtemp->word, mtemp->filecount);
                }

                snode *stemp = mtemp->slink;

                if (stemp != NULL)
                {
                    // First file info in same line
                    printf("%-15s %-10d\n", stemp->fname, stemp->wordcount);
                    stemp = stemp->slink;
                }
                else
                {
                    printf("\n");
                }

                // Print remaining file info indented
                while (stemp != NULL)
                {
                    printf("                    %-15s %-10d\n", stemp->fname, stemp->wordcount);
                    stemp = stemp->slink;
                }

                mtemp = mtemp->mlink;
            }
        }
    }

    printf("-------------------------------------------------------------------\n");
}

