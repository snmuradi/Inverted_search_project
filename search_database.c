/******************************************************************************
 *  File Name   : search_database.c
 * 
 *  Description :
 *      This file contains the function definition for searching words
 *      in the inverted index database.
 ******************************************************************************/


#include "header.h"

void search_database(hash_t *arr, int size)
{
    char str[50];
    printf("Enter word to search: ");
    scanf("%s", str);

    // find index
    int index;
    if (str[0] >= 'A' && str[0] <= 'Z')
        index = str[0] - 'A';
    else if (str[0] >= 'a' && str[0] <= 'z')
        index = str[0] - 'a';
    else
        index = 26;   // for special characters

    if (arr[index].link != NULL)
    {
        mnode *mtemp = arr[index].link;

        while (mtemp != NULL)
        {
            if (strcmp(mtemp->word, str) == 0)
            {
                // Word found
                printf("\n---------------------------------\n");
                printf("Word Found: %s\n", mtemp->word);
                printf("Appears in %d file(s)\n", mtemp->filecount);
                printf("---------------------------------\n");

                snode *stemp = mtemp->slink;
                while (stemp != NULL)
                {
                    printf("File: %-15s Count: %d\n", stemp->fname, stemp->wordcount);
                    stemp = stemp->slink;
                }

                printf("---------------------------------\n");
                return;
            }
            mtemp = mtemp->mlink;
        }
        // Word not found in that index
        printf("Word '%s' not found in database!\n", str);
    }
    else
    {
        printf("Word '%s' not found in database!\n", str);
    }
}

