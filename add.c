#include "apc.h"

//sum = tail1 + tail2  -> data + carry
//insert_first sum's 2nd digit
//traverse t1 , t2 to prev nodes
//repeat till t1 , t2 reach NULL
//if sum > 9, carry = 1 else carry 0
//if carry 
//	insert_first (carry)
//
//	if the length of the operand is not equal then pad zeros 
int addition(node *tail1, node *tail2,
             node **headR, node **tailR)
{
    int carry = 0;

    while (tail1 != NULL || tail2 != NULL || carry != 0)
    {
        int sum = carry;

        if (tail1 != NULL)
        {
            sum += tail1->data;
            tail1 = tail1->prev;
        }

        if (tail2 != NULL)
        {
            sum += tail2->data;
            tail2 = tail2->prev;
        }

        carry = sum / 10;
        sum = sum % 10;

        if (insert_first(headR, tailR, sum) == FAILURE)
        {
            return FAILURE;
        }
    }

    return SUCCESS;
}
