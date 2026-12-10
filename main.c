#include "apc_header.h"

int main(int argc, char *argv[])
{
    if(validate_CLA(argc, argv) == FAILURE)
    return FAILURE;

    Dlist *head1 = NULL;
    Dlist *tail1 = NULL;
    Dlist *head2 = NULL;
    Dlist *tail2 = NULL;
    Dlist *res_head = NULL;
    Dlist *res_tail = NULL;        

    if(strcmp(argv[2], "+") == 0)
    {
        if(apc_addition(argv, &head1, &tail1, &head2, &tail2, &res_head, &res_tail) == FAILURE)
        {
            printf("Failed to perform addition\n");
            return FAILURE;
        }
    }
    else if(strcmp(argv[2], "-") == 0)
    {
        if(apc_subtraction(argv, &head1, &tail1, &head2, &tail2, &res_head, &res_tail) == FAILURE)
        {
            printf("Failed to perform subtraction\n");
            return FAILURE;
        }
    }
    else if(strcmp(argv[2], "x") == 0 || 
            strcmp(argv[2], "X") == 0)
    {
        if(apc_multiplication(argv, &head1, &tail1, &head2, &tail2, &res_head, &res_tail) == FAILURE)
        {
            printf("Failed to perform multiplication\n");
            return FAILURE;
        }
    }
    else if(strcmp(argv[2], "/") == 0)
    {
        if(apc_division(argv, &head1, &tail1, &head2, &tail2, &res_head, &res_tail) == FAILURE)
        {
            printf("Failed to perform division\n");
            return FAILURE;
        }
    }
    else if(strcmp(argv[2], "%") == 0)
    {
        if(apc_modulo(argv, &head1, &tail1, &head2, &tail2, &res_head, &res_tail) == FAILURE)
        {
            printf("Failed to find remainder\n");
            return FAILURE;
        }
    }

    return 0;
}