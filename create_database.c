/******************************************************************************
 *  File Name   : create_database.c
 * 
 *  Description :
 *      This file contains the function definition for creating the
 *      inverted index database from text files.
 ******************************************************************************/


#include "header.h"
#include <ctype.h>

int create_database(hash_t arr[], int size, flist *head)
{
    //take file one by one
    flist *temp = head;
    char str[50];
    int index;

    while(temp != NULL)
    {
       //open the file in read mode
       FILE *fptr = fopen(temp -> filename, "r");
       if(fptr == NULL)
       {
	    printf("Error opening file: %s\n", temp->filename);
            return FAILURE;
       }
       //read the words form the file
       while(fscanf(fptr, "%s", str) != EOF)
       {
	   //find the index
	   if(isalpha(str[0]))
	   {
               index = (tolower(str[0])) - 97;
	   }
	   else
	   {
               index = 26;
	   }
	   //check the index is NULL or not
	   if(arr[index].link == NULL)
	   {
	       //create main node & sub node
	       mnode *mnew = malloc(sizeof(mnode));
	       if(mnew == NULL)
		       return FAILURE;
	       snode *snew = malloc(sizeof(snode));
	       if(snew == NULL)
		       return FAILURE;
	       
	       //update all the details
	       mnew -> filecount = 1;
	       strcpy(mnew -> word, str);
	       mnew -> slink = snew;
	       mnew -> mlink = NULL;

	       snew -> wordcount = 1;
	       strcpy(snew -> fname, temp -> filename);
	       snew -> slink = NULL;

	       //update mainnode address in hash tale
	       arr[index].link = mnew;
	   }
	   else
	   {
               mnode *mtemp = arr[index].link;
	       mnode *mprev = NULL;
	       int mflag = 0;
	       int sflag = 0;

	       while(mtemp != NULL)
	       {
		  if(strcmp(mtemp -> word, str) == 0)
		  {
		      //word is same
		      mflag = 1;
		      snode *stemp = mtemp -> slink;
		      snode *sprev = NULL;
		      while(stemp != NULL)
		      {
			 if(strcmp(stemp -> fname, temp -> filename) == 0)
			 {
		             sflag = 1;
	                     (stemp -> wordcount)++;
			     break;
			 }
			 else
			 {
		             sprev = stemp;
			     stemp = stemp -> slink;
			 }
		      }
		      if(sflag == 0)
		      {
			  //file is diffrent
			  snode *snew = malloc(sizeof(snode));
                          snew -> wordcount = 1;
                          strcpy(snew -> fname, temp -> filename);
                          snew -> slink = NULL;

			  sprev -> slink = snew;
			  (mtemp -> filecount)++;
		      }
		      break;
		  }
		  else
		  {
		     mprev = mtemp;
		     mtemp = mtemp -> mlink;
		  }
	       }
	       if(mflag == 0)
	       {
	       //create main node & sub node
               mnode *mnew = malloc(sizeof(mnode));
               if(mnew == NULL)
                       return FAILURE;
               snode *snew = malloc(sizeof(snode));
               if(snew == NULL)
                       return FAILURE;

               //update all the details
               mnew -> filecount = 1;
               strcpy(mnew -> word, str);
               mnew -> slink = snew;
               mnew -> mlink = NULL;

               snew -> wordcount = 1;
               strcpy(snew -> fname, temp -> filename);
               snew -> slink = NULL;

               //update mainnode address in prev node
               mprev -> mlink = mnew;
	       }
	   }
       }
       fclose(fptr);
       temp = temp -> link;
    }
    return SUCCESS;
}
