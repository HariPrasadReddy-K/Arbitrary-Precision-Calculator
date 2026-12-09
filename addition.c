#include "apc.h"

int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
    (void)head1;
    (void)head2;

    int carry = 0;
    int result;

    Dlist *temp1 = *tail1;
    Dlist *temp2 = *tail2;
    while (temp1 != NULL || temp2 != NULL)
    {
        result = carry;
        if (temp1 != NULL)
        {
            result += temp1->data;
            temp1 = temp1->prev;
        }
        if (temp2 != NULL)
        {
            result += temp2->data;
            temp2 = temp2->prev;
        }
        carry = result / 10;
        result = result % 10;
        if (dl_insert_first(headR, tailR, result) == FAILURE)
            return FAILURE;
    }
    if (carry)
    {
        if (dl_insert_first(headR, tailR, carry) == FAILURE)
            return FAILURE;
    }
    leading_zeroes(headR, tailR);
    return SUCCESS;
}