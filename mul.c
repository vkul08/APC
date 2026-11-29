#include "apc.h"

int multiplication(node *tail1, node *tail2,
                   node **headR, node **tailR)
{
    if (tail1 == NULL || tail2 == NULL)
        return FAILURE;

    int n1 = 0, n2 = 0;
    node *temp;

    for (temp = tail1; temp != NULL; temp = temp->prev)
        n1++;

    for (temp = tail2; temp != NULL; temp = temp->prev)
        n2++;

    int *a = malloc(n1 * sizeof(int));
    int *b = malloc(n2 * sizeof(int));

    if (a == NULL || b == NULL)
    {
        free(a);
        free(b);
        return FAILURE;
    }

    temp = tail1;
    for (int i = 0; i < n1; i++)
    {
        a[i] = temp->data;
        temp = temp->prev;
    }

    temp = tail2;
    for (int i = 0; i < n2; i++)
    {
        b[i] = temp->data;
        temp = temp->prev;
    }

    int *result = calloc(n1 + n2, sizeof(int));

    if (result == NULL)
    {
        free(a);
        free(b);
        return FAILURE;
    }

    for (int i = 0; i < n1; i++)
    {
        int carry = 0;

        for (int j = 0; j < n2; j++)
        {
            int product = a[i] * b[j] + result[i + j] + carry;

            result[i + j] = product % 10;
            carry = product / 10;
        }

        int k = i + n2;

        while (carry != 0)
        {
            int sum = result[k] + carry;
            result[k] = sum % 10;
            carry = sum / 10;
            k++;
        }
    }

    int size = n1 + n2;

    while (size > 1 && result[size - 1] == 0)
        size--;

    for (int i = size - 1; i >= 0; i--)
    {
        if (insert_last(headR, tailR, result[i]) == FAILURE)
        {
            free(a);
            free(b);
            free(result);
            return FAILURE;
        }
    }

    free(a);
    free(b);
    free(result);

    return SUCCESS;
}
