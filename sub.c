#include "apc.h"

//sub = tail1-> data - tail2->data 
//insert_first(sub,
//traverse t1 and t2 in prev
//repeat  till t1 & t2 != NULL
//id t1->data =< t2->data ; n1> n2  t1's prev data  -1 ; t1-> data + 10
//if n1 < n2 , res = n2 -n1 , res = - res 
//n1 < n2 ; n1 -n2?
//n1 > n2 ; n1-n2
//

int subtraction(node *tail1, node *tail2,
                node **headR, node **tailR)
{
    int borrow = 0;

    while (tail1 != NULL)
    {
        int digit1 = tail1->data - borrow;
        int digit2 = 0;

        if (tail2 != NULL)
        {
            digit2 = tail2->data;
            tail2 = tail2->prev;
        }

        if (digit1 < digit2)
        {
            digit1 += 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        int diff = digit1 - digit2;

        if (insert_first(headR, tailR, diff) == FAILURE)
        {
            return FAILURE;
        }

        tail1 = tail1->prev;
    }

    while (*headR != *tailR && (*headR)->data == 0)
    {
        node *temp = *headR;
        *headR = (*headR)->next;
        (*headR)->prev = NULL;
        free(temp);
    }

    return SUCCESS;
}
