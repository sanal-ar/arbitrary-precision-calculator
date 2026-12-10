#include "apc_header.h"

int validate_CLA(int argc, char *argv[])
{

    // validate the number of arguments
    if(argc != 4)
    {
        printf("Invalid Arguments!\n");
        printf("[executable file name] [operand 1] [operator] [operand 2]\n");
        
        return FAILURE;
    }

    // Validate the operator
    if (strcmp(argv[2], "+") != 0 &&
        strcmp(argv[2], "-") != 0 &&
        strcmp(argv[2], "x") != 0 &&
        strcmp(argv[2], "X") != 0 &&
        strcmp(argv[2], "/") != 0 &&
        strcmp(argv[2], "%") != 0)
        {
            printf("Invalid Operator!\n");
            printf("Addtion -> '+'\n");
            printf("Subtraction -> '-'\n");
            printf("Multiplication -> 'x' or 'X'\n");
            printf("Division -> '/'\n");
            printf("Remainder/Modulo -> '%%'\n");

            return FAILURE;
        }

    return SUCCESS;
}

int insert_first(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));

    if(new == NULL)
    {
        printf("Failed memory allocation\n");
        return FAILURE;
    }    

    new -> data = data;
    new -> prev = NULL;

    // If list empty
    if(*head == NULL)
    {
        new -> next = NULL;    
        *head = *tail = new;

        return SUCCESS;
    }

    // If nodes present
    new -> next = *head;
    (*head) -> prev = new;
    *head = new;

    return SUCCESS;
}

int insert_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));

    if(new == NULL)
    {
        printf("Failed memory allocation\n");
        return FAILURE;
    }    

    new -> data = data;
    new -> next = NULL;

    // If list empty
    if(*head == NULL)
    {
        new -> prev = NULL;    
        *head = *tail = new;

        return SUCCESS;
    }

    // If nodes present
    new -> prev = *tail;
    (*tail) -> next = new;
    *tail = new;

    return SUCCESS;
}

int operand_list(char *str, Dlist **head, Dlist **tail, int *sign)
{
    int data, i = 0;

    // Assume positive unless a leading minus sign is present.
    *sign = 1;

    // Read an optional sign character.
    if(str[i] == '-')
    {
        *sign = -1;
        i++;
    }
    else if(str[i] == '+')
    {
        i++;
    }

    // An operand must contain at least one digit after the sign.
    if(str[i] == '\0')
    {
        printf("Invalid operand\n");
        return FAILURE;
    }
    
    // Validating and extracting digits
    while(str[i] != '\0')
    {

        data = str[i] - '0';

        if(data > 9 || data < 0)
        {
            printf("Enter digits only\n");

            // Delete the partially created operand list
            delete_list(head, tail);

            return FAILURE;
        }

        if(insert_last(head, tail, data) == FAILURE)
        {
            printf("Failed to create operand list\n");
            return FAILURE;
        }

        i++;
    }

    // Remove leading zeroes. A zero operand is stored as a single zero node.
    remove_zeros(head, tail);

    // Negative zero is normalized to positive zero.
    if(*head != NULL && (*head)->data == 0 && *head == *tail)
        *sign = 1;

    return SUCCESS;
}

int print_list(Dlist *head)
{
    if(head == NULL)
    {
        printf("List is empty\n");
        return FAILURE;
    }

    while(head)
    {
        if(head -> data == '-')
        printf("%c", head -> data);

        else
        printf("%d", head -> data);

        head = head -> next;
    }

    printf("\n");

    return SUCCESS;
}

int delete_first(Dlist **head, Dlist **tail)
{
    if(*head == NULL)
    {
        return FAILURE;
    }

    if(*head == *tail)
    {
        free(*head);
        *head = *tail = NULL;

        return SUCCESS;
    }

    Dlist *temp = *head;
    *head = temp -> next;
    (*head) -> prev = NULL;

    free(temp);

    return SUCCESS;
}

int delete_list(Dlist **head, Dlist **tail)
{
    while(*head)
    {
        delete_first(head, tail);
    }

    return SUCCESS;
}

int operand_check(Dlist **head1, Dlist **head2)
{
    int count1 = 0, count2 = 0;
    Dlist *temp1 = *head1;
    Dlist *temp2 = *head2;

    // Count digits in operand 1
    while(temp1)
    {
        count1++;
        temp1 = temp1->next;
    }

    // Count digits in operand 2
    while(temp2)
    {
        count2++;
        temp2 = temp2->next;
    }

    // Compare number of digits
    if(count1 < count2)
    {
        return -1;
    }
    else if(count1 > count2)
    {
        return 1;
    }

    // Same number of digits: compare digit by digit
    temp1 = *head1;
    temp2 = *head2;

    while(temp1 && temp2)
    {
        if(temp1->data < temp2->data)
        {
            return -1;
        }
        else if(temp1->data > temp2->data)
        {
            return 1;
        }

        temp1 = temp1->next;
        temp2 = temp2->next;
    }

    return 1;
}

void remove_zeros(Dlist **head, Dlist **tail)
{
    while(*head != NULL && (*head) -> data == 0 && *head != *tail)
    delete_first(head, tail);

}

int add_zeros(Dlist **head, Dlist **tail, int num)
{
    for(int i = 0; i < num; i++)
    {
        if(insert_last(head, tail, 0) == FAILURE)
        return FAILURE;
    }
    return SUCCESS;
}

int check_zero_value(Dlist *head)
{
    while(head)
    {
        if(head->data != 0)
            return 1;

        head = head->next;
    }

    return 0;
}

// Handles addition and subtraction of signed operands using magnitude lists.
// subtract = 0 performs addition; subtract = 1 performs subtraction.
int apc_signed_addsub(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **res_head, Dlist **res_tail, int sign1, int sign2, int subtract)
{
    int result_sign;
    int comparison;

    // For subtraction, change the second operand's sign instead of changing
    // the magnitude arithmetic itself.
    if(subtract == 1)
        sign2 = -sign2;

    if(sign1 == sign2)
    {
        if(ll_addition(tail1, tail2, res_head, res_tail) == FAILURE)
            return FAILURE;

        result_sign = sign1;
    }
    else
    {
        // Different signs require subtracting the smaller magnitude from larger.
        comparison = operand_check(head1, head2);

        if(comparison >= 0)
        {
            if(ll_subtraction(tail1, tail2, res_head, res_tail) == FAILURE)
                return FAILURE;
            result_sign = sign1;
        }
        else
        {
            if(ll_subtraction(tail2, tail1, res_head, res_tail) == FAILURE)
                return FAILURE;
            result_sign = sign2;
        }
    }

    // Normalize result and suppress a negative sign on zero.
    remove_zeros(res_head, res_tail);
    if(*res_head == NULL)
        insert_first(res_head, res_tail, 0);

    if((*res_head)->data == 0 && *res_head == *res_tail)
        result_sign = 1;

    if(result_sign < 0)
    {
        if(insert_first(res_head, res_tail, '-') == FAILURE)
            return FAILURE;
    }

    return SUCCESS;
}
