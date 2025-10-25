/******************************************************************************
 *  File Name: main.c
 * 
 *  Project   : Inverted Search
 *  Author    : Sharookh Muradi
 *  Description: 
 *      This file contains the main function for the Inverted Search project.
 *      It provides a menu-driven interface to perform operations such as:
 *          1. Create Database
 *          2. Display Database
 *          3. Search Database
 *          4. Update Database
 *          5. Save Database
 *          6. Exit
 * 
 *  Input     : User menu choice and Y/N confirmation to continue.
 *  Output    : Displays database information and operation results.
 * 
 *  Date Created  : 6-Oct-2025
 *  Last Modified : 14-Oct-2025
 * 
 ******************************************************************************/


#include "header.h"

int main(int argc, char *argv[])
{
    if(argc < 2)
    {
	 printf("Usage: ./a.out file1.txt file2.txt ....\n");
	 return 0;
    }

    flist *head = NULL;
    read_and_validate(argc, argv, &head);

    // Print the list
    flist *temp = head;
    while (temp != NULL)
    {
        printf("File: %s Successfully added to List\n", temp->filename);
        temp = temp->link;
    }

    hash_t arr[27];
    for(int i = 0; i < 27; i++)
    {
          arr[i].index = i;
	  arr[i].link = NULL;
    }

    int option;
    char cont;

    while (1)  // keep showing menu until exit
    {
	printf("\n-------------------------------\n");
        printf(" Inverted Index Search Project\n");
        printf("-------------------------------\n");
        printf("\n----- MENU -----\n");
        printf("1. Create Database\n");
        printf("2. Display Database\n");
	printf("3. Search Database\n");
	printf("4. Update Database\n");
	printf("5. Save Database\n");
        printf("6. Exit\n");
	printf("--------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &option);

        switch (option)
        {
            case 1:
		printf("\n--------------------------------\n");
		printf("Database created successfully..\n");
                printf("--------------------------------\n");
		create_database(arr, 27, head);
                break;

            case 2:
		printf("\n-----------------------------\n");
                printf("Displaying Database...\n");
                printf("-------------------------------\n");
                display_database(arr, 27);
                break;
		
	    case 3:
		printf("\n-----------------------------\n");
                printf("Searching Database...\n");
                printf("-------------------------------\n");
                search_database(arr, 27);
                break;

	    case 4:
	       	printf("\n-------------------------------\n");
                printf("Updating Database...\n");
                printf("-------------------------------\n");
                update_database(arr, 27, &head);
                break;

	    case 5:
		printf("\n-------------------------------\n");
                printf("Saving Database...\n");
                printf("-------------------------------\n");
                save_database(arr, 27);
                break;

            case 6:
                printf("\nExiting Program...\n");
                return 0;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }
	       char cont;
        while (1)
        {
            printf("\nDo you want to continue? (Y/N): ");
            scanf(" %c", &cont);

            if (cont == 'Y' || cont == 'y')
            {
                break;  // continue main loop
            }
            else if (cont == 'N' || cont == 'n')
            {
                printf("\nExiting Program...\n");
                return 0; // exit program
            }
            else
            {
                printf("Invalid input! Please enter only Y or N.\n");
            }
        }
    }
}
 
