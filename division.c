#include "apc.h"

int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
    Dlist *temp1 = *head1;

    Dlist *head_rem = NULL;
    Dlist *tail_rem = NULL;

    Dlist *temp_head = NULL;
    Dlist *temp_tail = NULL;

    int zero = 1;
    int count;

    (void)tail1;

    /* Check whether divisor is zero */
    if (*head2 == NULL)
        return FAILURE;

    Dlist *temp2 = *head2;

    while (temp2 != NULL)
    {
        if (temp2->data != 0)
        {
            zero = 0;
            break;
        }
        temp2 = temp2->next;
    }

    if (zero)
        return FAILURE;
    while (temp1 != NULL)
    {
        if (dl_insert_last(&head_rem, &tail_rem,
                           temp1->data) == FAILURE)
            return FAILURE;
        leading_zeroes(&head_rem, &tail_rem);

        count = 0;

        while (compare_list(head_rem, *head2) >= 0)
        {
            if (subtraction(&head_rem, &tail_rem, head2, tail2, &temp_head, &temp_tail) == FAILURE)
                return FAILURE;
            dl_delete_list(&head_rem, &tail_rem);
            head_rem = temp_head;
            tail_rem = temp_tail;
            temp_head = NULL;
            temp_tail = NULL;
            count++;
        }

        if (dl_insert_last(headR, tailR, count) == FAILURE)
            return FAILURE;

        temp1 = temp1->next;
    }
	leading_zeroes(headR, tailR);
    dl_delete_list(&head_rem, &tail_rem);
    return SUCCESS;
}