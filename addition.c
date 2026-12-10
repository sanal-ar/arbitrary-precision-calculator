#include "apc_header.h"

int apc_addition(char *argv[], Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **res_head, Dlist **res_tail)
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

    // Signed addition of the two operands.
    if(apc_signed_addsub(head1, tail1, head2, tail2, res_head, res_tail, sign1, sign2, 0) == FAILURE)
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


int ll_addition(Dlist **tail1, Dlist **tail2, Dlist **res_head, Dlist **res_tail)
{
    Dlist *temp1 = *tail1;
    Dlist *temp2 = *tail2;

    int sum, carry = 0;

    while(temp1 != NULL || temp2 != NULL || carry != 0)
    {
        sum = carry;

        if(temp1 != NULL)
        {
            sum += temp1->data;
            temp1 = temp1->prev;
        }

        if(temp2 != NULL)
        {
            sum += temp2->data;
            temp2 = temp2->prev;
        }

        carry = sum / 10;

        if(insert_first(res_head, res_tail, sum % 10) == FAILURE)
            return FAILURE;
    }

    return SUCCESS;
}








