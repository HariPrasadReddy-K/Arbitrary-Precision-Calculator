#include "apc.h"

int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
    (void)head1;
    (void)head2;
	int count = 0;
    int carry = 0;
    int result = 0;

    Dlist *temp1;
    Dlist *temp2 = *tail2;

    Dlist *headR1 = NULL;
    Dlist *tailR1 = NULL;
  
    Dlist *headR2 = NULL;
    Dlist *tailR2 = NULL;

    while(temp2 != NULL)
    {
        carry=0;
        temp1 = *tail1;
        while (temp1 != NULL)
        {
            result = temp1->data * temp2->data + carry;
            carry = result / 10;
            result = result % 10; 
            if(dl_insert_first(&headR1, &tailR1, result) == FAILURE)
                return FAILURE;
            temp1 = temp1->prev;
        }
        if(carry != 0)
        {
            if(dl_insert_first(&headR1, &tailR1, carry) == FAILURE)
            {
                return FAILURE;
            }
        }
        for(int i=0; i<count; i++)
        {
            if(dl_insert_last(&headR1, &tailR1, 0) == FAILURE)
            {
                return FAILURE;
            }
        }
        if(*headR == NULL)
        {
            *headR = headR1;
            *tailR = tailR1;

            headR1 = NULL;
            tailR1 = NULL;
        }       
        else
        {
            if(addition(headR, tailR, &headR1, &tailR1, &headR2, &tailR2) == FAILURE)
                return FAILURE;
            dl_delete_list(headR, tailR);
            dl_delete_list(&headR1, &tailR1);

            *headR = headR2;
            *tailR = tailR2;

            headR1 = NULL;
            tailR1 = NULL;
            headR2 = NULL;
            tailR2 = NULL;
        }
        count++;
        temp2 = temp2->prev;
    }
    leading_zeroes(headR, tailR);
    return SUCCESS;
}
