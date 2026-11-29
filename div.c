
#include "apc.h"

int division(node *head1, node *head2,
             node **headR, node **tailR)
{
    if (head1 == NULL || head2 == NULL)
        return FAILURE;

    unsigned long long num1 = 0, num2 = 0;
    node *temp;

    for (temp = head1; temp != NULL; temp = temp->next)
        num1 = num1 * 10 + temp->data;

    for (temp = head2; temp != NULL; temp = temp->next)
        num2 = num2 * 10 + temp->data;

    if (num2 == 0)
        return FAILURE;

    unsigned long long quotient = num1 / num2;
    unsigned long long remainder = num1 % num2;

    /* Store integer part */
    if (quotient == 0)
    {
        if (insert_last(headR, tailR, 0) == FAILURE)
            return FAILURE;
    }
    else
    {
        int digits[32], count = 0;

        while (quotient > 0)
        {
            digits[count++] = quotient % 10;
            quotient /= 10;
        }

        while (count > 0)
        {
            if (insert_last(headR, tailR,
                            digits[--count]) == FAILURE)
                return FAILURE;
        }
    }

    /*
     * Fractional digits cannot be stored in the same
     * digit-only list without tracking the decimal point.
     * Print the decimal point and fractional digits here.
     */
   
if (remainder != 0)
{
    if (insert_last(headR, tailR, -1) == FAILURE)
        return FAILURE;

    int precision = 6;

    while (precision-- > 0 && remainder != 0)
    {
        remainder *= 10;

        int digit = remainder / num2;
        remainder %= num2;

        if (insert_last(headR, tailR, digit) == FAILURE)
            return FAILURE;
    }
}
return SUCCESS;

}
