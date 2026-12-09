#include "apc.h"

int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
	(void)head1;
    (void)head2;
	int result = 0;
	int borrow = 0;
	int d1, d2;

	Dlist *temp1 = *tail1;
	Dlist *temp2 = *tail2;

	while(temp1 != NULL || temp2 != NULL)
	{
		d1=0, d2=0;
		if(temp1 != NULL)
		{
			d1 = temp1->data;
			temp1 = temp1->prev;
		}
		if(temp2 != NULL)
		{
			d2 = temp2->data;
			temp2 = temp2->prev;
		}
		d1 -= borrow;
		if(d1 < d2)
		{
			d1 += 10;
			borrow = 1;
		}
		else
			borrow = 0;
		result = d1 - d2;
		if(dl_insert_first(headR, tailR, result) == FAILURE)
			return FAILURE;
	}
	leading_zeroes(headR, tailR);
	return SUCCESS;
}