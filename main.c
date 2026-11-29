
#include "apc.h"

/* Returns 1 if a > b, -1 if a < b, 0 if equal */
int compare_lists(node *head1, node *head2)
{
    int len1 = 0, len2 = 0;
    node *temp;

    for (temp = head1; temp != NULL; temp = temp->next)
        len1++;

    for (temp = head2; temp != NULL; temp = temp->next)
        len2++;

    if (len1 > len2)
        return 1;

    if (len1 < len2)
        return -1;

    while (head1 != NULL && head2 != NULL)
    {
        if (head1->data > head2->data)
            return 1;

        if (head1->data < head2->data)
            return -1;

        head1 = head1->next;
        head2 = head2->next;
    }

    return 0;
}

int main(int argc, char *argv[])
{
    node *head1 = NULL, *tail1 = NULL;
    node *head2 = NULL, *tail2 = NULL;
    node *headR = NULL, *tailR = NULL;

    int sign1 = 1, sign2 = 1;
    int result_sign = 1;
    int cmp;

    char *num1;
    char *num2;

    /* Validate command-line arguments */
    if (cla_validation(argc, argv) == FAILURE)
    {
        printf("Invalid arguments\n");
        return FAILURE;
    }

    /* Extract signs from operands */
    num1 = argv[1];
    num2 = argv[3];

    if (*num1 == '-')
    {
        sign1 = -1;
        num1++;
    }
    else if (*num1 == '+')
    {
        num1++;
    }

    if (*num2 == '-')
    {
        sign2 = -1;
        num2++;
    }
    else if (*num2 == '+')
    {
        num2++;
    }

    /* Create operand linked lists */
    if (create_list(num1, &head1, &tail1) == FAILURE)
        return FAILURE;

    if (create_list(num2, &head2, &tail2) == FAILURE)
        return FAILURE;

    /* Display operands */
    printf("First operand: ");
    print_list(head1);

    printf("Second operand: ");
    print_list(head2);

    /* Perform the selected operation */
    switch (argv[2][0])
    {
        case '+':
            if (sign1 == sign2)
            {
                /* Same signs: add magnitudes */
                if (addition(tail1, tail2,
                             &headR, &tailR) == FAILURE)
                    return FAILURE;

                result_sign = sign1;
            }
            else
            {
                /* Different signs: subtract magnitudes */
                cmp = compare_lists(head1, head2);

                if (cmp == 0)
                {
                    if (insert_last(&headR, &tailR, 0) == FAILURE)
                        return FAILURE;

                    result_sign = 1;
                }
                else if (cmp > 0)
                {
                    if (subtraction(tail1, tail2,
                                    &headR, &tailR) == FAILURE)
                        return FAILURE;

                    result_sign = sign1;
                }
                else
                {
                    if (subtraction(tail2, tail1,
                                    &headR, &tailR) == FAILURE)
                        return FAILURE;

                    result_sign = sign2;
                }
            }
            break;

        case '-':
            /* a - b is equivalent to a + (-b) */
            if (sign1 != sign2)
            {
                if (addition(tail1, tail2,
                             &headR, &tailR) == FAILURE)
                    return FAILURE;

                result_sign = sign1;
            }
            else
            {
                cmp = compare_lists(head1, head2);

                if (cmp == 0)
                {
                    if (insert_last(&headR, &tailR, 0) == FAILURE)
                        return FAILURE;

                    result_sign = 1;
                }
                else if (cmp > 0)
                {
                    if (subtraction(tail1, tail2,
                                    &headR, &tailR) == FAILURE)
                        return FAILURE;

                    result_sign = sign1;
                }
                else
                {
                    if (subtraction(tail2, tail1,
                                    &headR, &tailR) == FAILURE)
                        return FAILURE;

                    result_sign = -sign1;
                }
            }
            break;

        case '*':
        case 'x':
        case 'X':
            if (multiplication(tail1, tail2,
                               &headR, &tailR) == FAILURE)
                return FAILURE;

            result_sign = sign1 * sign2;
            break;

        case '/':
            if (division(head1, head2,
                         &headR, &tailR) == FAILURE)
            {
                printf("Division failed or division by zero\n");
                return FAILURE;
            }

            result_sign = sign1 * sign2;
            break;

        case '%':
            if (modulus(head1, head2,
                        &headR, &tailR) == FAILURE)
            {
                printf("Modulus failed or division by zero\n");
                return FAILURE;
            }

            result_sign = sign1;
            break;

        default:
            printf("Unsupported operator\n");
            return FAILURE;
    }

    /* Print the result once, including its sign */
    printf("Result: ");

    if (result_sign == -1 &&
        !(headR != NULL &&
          headR->data == 0 &&
          headR->next == NULL))
    {
        printf("-");
    }

    print_list(headR);

    return SUCCESS;
}
