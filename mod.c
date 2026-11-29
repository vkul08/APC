#include "apc.h"

int modulus(node *head1, node *head2,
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

    unsigned long long rem = num1 % num2;

    if (rem == 0)
        return insert_last(headR, tailR, 0);

    int digits[32];
    int count = 0;

    while (rem > 0)
    {
        digits[count++] = rem % 10;
        rem /= 10;
    }

    while (count > 0)
    {
        if (insert_last(headR, tailR, digits[--count]) == FAILURE)
            return FAILURE;
    }

    return SUCCESS;
}
