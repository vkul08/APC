#include "apc.h"

int create_list(char *str, node **head, node **tail)
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        if (str[i] < '0' || str[i] > '9')
        {
            return FAILURE;
        }

        int digit = str[i] - '0';

        if (insert_last(head, tail, digit) == FAILURE)
        {
            return FAILURE;
        }
    }

    return SUCCESS;
}
