#include "apc_header.h"

int apc_multiplication(char *argv[], Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **res_head, Dlist **res_tail)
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

    Dlist *r1_head = NULL, *r1_tail = NULL, *r2_head = NULL, *r2_tail = NULL;

    // Multiplication of the two operand list and storing in resultant list res
    if(ll_multiplication(tail1, tail2, res_head, res_tail, &r1_head, &r1_tail, &r2_head, &r2_tail) == FAILURE)
    return FAILURE;

    // Remove leading zeroes from the product.
    remove_zeros(res_head, res_tail);

    // If the result is zero, ensure it contains only one zero node.
    if(*res_head == NULL)
    {
        if(insert_first(res_head, res_tail, 0) == FAILURE)
            return FAILURE;
    }

    // Check whether the multiplication result is zero.
    int is_zero = 0;

    if(*res_head == *res_tail && (*res_head)->data == 0)
        is_zero = 1;

    // Add negative sign only if the result is non-zero.
    if(sign1 != sign2 && is_zero == 0)
    {
        if(insert_first(res_head, res_tail, '-') == FAILURE)
        {
            delete_list(head1, tail1);
            delete_list(head2, tail2);
            delete_list(res_head, res_tail);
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

    return SUCCESS;
}


int ll_multiplication(Dlist **tail1, Dlist **tail2, Dlist **res_head, Dlist **res_tail, Dlist **r1_head, Dlist **r1_tail, Dlist **r2_head, Dlist **r2_tail)
{

    // Temporary pointers for traversal of operand 1 and operand 2 lists
    Dlist *temp1 = *tail1;
    Dlist *temp2 = *tail2;

    int result, carry = 0, count = 0;

    while(temp2 != NULL)
    {
        temp1 = *tail1;
        carry = 0;

        // Multiply each digit of operand 1
        // by the current digit of operand 2
        while(temp1 != NULL || carry != 0)
        {
            if(temp1 != NULL)
                result = (temp1->data * temp2->data) + carry;
            else
                result = carry;

            carry = result / 10;

            if(insert_first(r2_head, r2_tail, result % 10) == FAILURE)
            return FAILURE;

            if(temp1 != NULL)
                temp1 = temp1 -> prev;
        }

        // Shift partial product
        if(add_zeros(r2_head, r2_tail, count) == FAILURE)
        return FAILURE;

        // Add previous accumulated result and current partial product
        if(ll_addition(r1_tail, r2_tail, res_head, res_tail) == FAILURE)
        return FAILURE;

        // Delete old accumulated value, if it exists
        if(*r1_head != NULL)
        {
            if(delete_list(r1_head, r1_tail) == FAILURE)
            return FAILURE;
        }

        // Delete partial product
        if(*r2_head != NULL)
        {
            if(delete_list(r2_head, r2_tail) == FAILURE)
            return FAILURE;
        }

        // Move result into accumulator r1
        *r1_head = *res_head;
        *r1_tail = *res_tail;

        *res_head = NULL;
        *res_tail = NULL;

        temp2 = temp2 -> prev;
        count++;
    }

    // Transfer final accumulated result
    *res_head = *r1_head;
    *res_tail = *r1_tail;

    *r1_head = NULL;
    *r1_tail = NULL;

    return SUCCESS;
}