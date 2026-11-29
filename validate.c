
#include "apc.h"

int cla_validation(int argc, char *argv[])
{
    if (argc != 4)
        return FAILURE;

    char *str;
    int i;

    /* Validate first operand */
    str = argv[1];
    i = 0;

    if (str[i] == '+' || str[i] == '-')
        i++;

    if (str[i] == '\0')
        return FAILURE;

    while (str[i] != '\0')
    {
        if (str[i] < '0' || str[i] > '9')
            return FAILURE;

        i++;
    }

    /* Validate second operand */
    str = argv[3];
    i = 0;

    if (str[i] == '+' || str[i] == '-')
        i++;

    if (str[i] == '\0')
        return FAILURE;

    while (str[i] != '\0')
    {
        if (str[i] < '0' || str[i] > '9')
            return FAILURE;

        i++;
    }

    /* Validate operator */
    str = argv[2];

    if (str[0] == '\0' || str[1] != '\0')
        return FAILURE;

    switch (str[0])
    {
        case '+':
        case '-':
        case '*':
        case 'x':
        case 'X':
        case '/':
        case '%':
        case '^':
            return SUCCESS;

        default:
            return FAILURE;
    }
}
