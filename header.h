/******************************************************************************
 *  File Name   : header.h
 * 
 *  Description :
 *      This header file contains structure definitions, macros, and
 *      function prototypes used in the Inverted Search project.
 ******************************************************************************/


#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SUCCESS 1
#define FAILURE 0

typedef struct node
{
    char filename[20];
    struct node *link;
}flist;

typedef struct subnode
{
    int wordcount;
    char fname[20];
    struct subnode *slink;
}snode;

typedef struct mainode
{
    int filecount;
    char word[20];
    snode *slink;
    struct mainode *mlink;
}mnode;

typedef struct hash
{
    int index;
    struct mainode *link;
}hash_t;

int read_and_validate(int argc, char *argv[], flist **head);
int insert_at_last(flist **head, char *filename);
int create_database(hash_t arr[], int size, flist *head);
void display_database(hash_t arr[], int size);
void search_database(hash_t *arr, int size);
int update_database(hash_t arr[], int size, flist **head);
int save_database(hash_t arr[], int size);
#endif
