
#include <stdio.h>
#include "apc.h"

void print_list(node *head)
{
    if (head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    while (head != NULL)
    {
        if (head->data == -1)
            printf(".");
        else
            printf("%d", head->data);

        head = head->next;
    }

    printf("\n");
}
