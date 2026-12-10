#include "apc_header.h"

int apc_subtraction(char *argv[], Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **res_head, Dlist **res_tail)
{
    int sign1, sign2;    

    // Operand 1 list
    if(operand_list(argv[1], head1, tail1, &sign1) == FAILURE)
    return FAILURE;

    // Operand 2 list
    if(operand_list(argv[3], head2, tail2, &sign2) == FAILURE)
    {
        // Delete operand 1 list 
        delete_list(head1, tail1);
        return FAILURE;
    }

    // Signed subtraction: the helper accounts for operand signs and magnitudes.
    if(apc_signed_addsub(head1, tail1, head2, tail2, res_head, res_tail, sign1, sign2, 1) == FAILURE)
    {
        delete_list(head1, tail1);
        delete_list(head2, tail2);
        delete_list(res_head, res_tail);
        return FAILURE;
    }

    // Display the resultant value stored in the resultant linked list
    printf("Result = ");
    print_list(*res_head);

    // Delete the lists

    delete_list(head1, tail1);
    delete_list(head2, tail2);
    delete_list(res_head, res_tail);

    return SUCCESS;    
}

int ll_subtraction(Dlist **tail1, Dlist **tail2, Dlist **res_head, Dlist **res_tail)
{

    // Temporary pointers for traversal of operand 1 and operand 2 lists
    Dlist *temp1 = *tail1;
    Dlist *temp2 = *tail2;

    int result, borrow = 0;
    int digit1, digit2;

    while(temp1 != NULL || temp2 != NULL)
    {
        digit1 = (temp1 != NULL) ? temp1->data : 0;
        digit2 = (temp2 != NULL) ? temp2->data : 0;

        // Apply previous borrow
        digit1 = digit1 - borrow;
        borrow = 0;

        // Borrow from the next digit if necessary
        if(digit1 < digit2)
        {
            digit1 = digit1 + 10;
            borrow = 1;
        }

        result = digit1 - digit2;

        if(insert_first(res_head, res_tail, result) == FAILURE)
            return FAILURE;

        if(temp1 != NULL)
            temp1 = temp1->prev;

        if(temp2 != NULL)
            temp2 = temp2->prev;
    }

    return SUCCESS;
}