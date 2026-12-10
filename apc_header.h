#ifndef APC_HEADER_H
#define APC_HEADER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SUCCESS 5
#define FAILURE 10

typedef struct Node
{
    int data;
    struct Node *prev;
    struct Node *next;
} Dlist;


// APC operations
int apc_addition(char **, Dlist **, Dlist **, Dlist **, Dlist **, Dlist **, Dlist **);
int apc_subtraction(char **, Dlist **, Dlist **, Dlist **, Dlist **, Dlist **, Dlist **);
int apc_multiplication(char **, Dlist **, Dlist **, Dlist **, Dlist **, Dlist **, Dlist **);
int apc_division(char **, Dlist **, Dlist **, Dlist **, Dlist **, Dlist **, Dlist **);
int apc_modulo(char **, Dlist **, Dlist **, Dlist **, Dlist **, Dlist **, Dlist **);

int ll_addition(Dlist **, Dlist **, Dlist **, Dlist **);
int ll_subtraction(Dlist **, Dlist **, Dlist **, Dlist **);
int ll_multiplication(Dlist **, Dlist **, Dlist **, Dlist **, Dlist **, Dlist **, Dlist **, Dlist **);
int ll_division(Dlist **, Dlist **, Dlist **, Dlist **, Dlist **, Dlist **, Dlist **, Dlist **, Dlist **);

int validate_CLA(int, char **);
int insert_first(Dlist **, Dlist **, int);
int insert_last(Dlist **, Dlist **, int);
int operand_list(char *, Dlist **, Dlist **, int *);
int apc_signed_addsub(Dlist **, Dlist **, Dlist **, Dlist **, Dlist **, Dlist **, int, int, int);
int print_list(Dlist *);
int delete_first(Dlist **, Dlist **);
int delete_list(Dlist **, Dlist **);
int operand_check(Dlist **, Dlist **);
void remove_zeros(Dlist **, Dlist **);
int add_zeros(Dlist **, Dlist **, int);
int check_zero_value(Dlist *);

#endif