#include "apc_header.h"

int apc_division(char *argv[], Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **res_head, Dlist **res_tail)
{
    int sign1, sign2;

    // Operand 1 list - Dividend
    if(operand_list(argv[1], head1, tail1, &sign1) == FAILURE)
    return FAILURE;

    // Operand 2 list - Divisor
    if(operand_list(argv[3], head2, tail2, &sign2) == FAILURE)
    {
        // Delete operand 1 list 
        delete_list(head1, tail1);
        return FAILURE;
    }

    // Check if the divisor is 0
    if(check_zero_value(*head2) == 0)
    {
        printf("Cannot do division by zero\n");

        delete_list(head1, tail1);
        delete_list(head2, tail2);

        return FAILURE;
    }

    Dlist *r1_head = NULL, *r1_tail = NULL, *r2_head = NULL , *r2_tail = NULL;

    // Division - Dividend in one linked list and divisor in other linked list and storing result in resultant list
    if(ll_division(head1, head2, tail2, &r1_head, &r1_tail, &r2_head, &r2_tail, res_head, res_tail) == FAILURE)
    return FAILURE;

    // Normalize quotient and its sign.

    // Remove leading 0s
    remove_zeros(res_head, res_tail);

    if(*res_head == NULL)
        insert_first(res_head, res_tail, 0);

    if((*res_head)->data == 0 && *res_head == *res_tail)
        sign1 = sign2;

    if(sign1 != sign2)
    {
        if(insert_first(res_head, res_tail, '-') == FAILURE)
        {
            delete_list(head1, tail1);
            delete_list(head2, tail2);
            delete_list(res_head, res_tail);
            delete_list(&r1_head, &r1_tail);
            delete_list(&r2_head, &r2_tail);
            return FAILURE;
        }
    } 

    // Display the resultant value stored in the resultant linked list
    printf("Result = ");
    print_list(*res_head);

    // Delete the lists

    delete_list(head1, tail1);
    delete_list(head2, tail2);
    delete_list(res_head, res_tail);
    delete_list(&r1_head, &r1_tail);
    delete_list(&r2_head, &r2_tail);        

    return SUCCESS;     
}

int ll_division(Dlist **head1, Dlist **head2, Dlist **tail2, Dlist **r1_head, Dlist **r1_tail, Dlist **r2_head, Dlist **r2_tail, Dlist **res_head, Dlist **res_tail)
{
    // Temporary pointer for traversal of operand 1 (Dividend)
    Dlist *dividend = *head1;

    int count;

    while(dividend != NULL)
    {
        count = 0;

        // Append next digit to partial dividend
        if(insert_last(r1_head, r1_tail, dividend->data) == FAILURE)
        return FAILURE;

        // Remove leading 0s in case partial remainder has 0 and the next digit is 0
        remove_zeros(r1_head, r1_tail);            

        // Number of subtractions would be considered as quotient
        while(operand_check(r1_head, head2) == 1)
        {
            // Subtract and store partial remainder in r2 
            if(ll_subtraction(r1_tail, tail2, r2_head, r2_tail) == FAILURE)
            return FAILURE;

            // Remove leading 0s
            remove_zeros(r2_head, r2_tail);            

            // Delete old partial dividend
            if(delete_list(r1_head, r1_tail) == FAILURE)
            return FAILURE;

            // Result of subtraction is stored back as partial dividend
            *r1_head = *r2_head;
            *r1_tail = *r2_tail;

            // Reset temporary result list
            *r2_head = NULL;
            *r2_tail = NULL;

            count++;
        }

            // Count is stored as quotient
            if(insert_last(res_head, res_tail, count) == FAILURE)
            return FAILURE;
        
            // Advance to next dividend digit
            dividend = dividend->next;                     
    }    

    return SUCCESS;
}