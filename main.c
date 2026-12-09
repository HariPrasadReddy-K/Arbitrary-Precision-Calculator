
#include "apc.h"

int main(int argc, char *argv[])
{
    Dlist *head1 = NULL, *tail1 = NULL;
    Dlist *head2 = NULL, *tail2 = NULL;
    Dlist *headR = NULL, *tailR = NULL;

    int neg1 = 0, pos1 = 0;
    int neg2 = 0, pos2 = 0;
    int neg_result = 0;

    if(argc != 4)
    {
        printf("Usage: ./apc operand1 operator operand2\n");
        return FAILURE;
    }

    if(valid_operand(argv[1]) == FAILURE || valid_operand(argv[3]) == FAILURE)
	{
		printf("Invalid Operand\n");
		return FAILURE;
	}

    if(strlen(argv[2]) != 1)
    {
        printf("Invalid Operator\n");
        return FAILURE;
    }

    char operator = argv[2][0];

    if(operator != '+' && operator != '-' && operator != '*' && operator != '/' && operator != 'x' && operator != 'X')
    {
        printf("Invalid Operator\n");
        return FAILURE;
    }

    if(argv[1][0] == '-')
        neg1 = 1;
    else
        pos1 = 1;

    if(argv[3][0] == '-')
        neg2 = 1;
    else
        pos2 = 1;

    if(digit_to_list(&head1, &tail1, &head2, &tail2, argv) == FAILURE)
    {
        printf("Invalid operand format.\n");
        
        return FAILURE;
    }
    leading_zeroes(&head1, &tail1);
    leading_zeroes(&head2, &tail2);

    switch(operator)
    {
        case '+':

            if(pos1 && pos2)
            {
                addition(&head1, &tail1, &head2, &tail2,
                         &headR, &tailR);
                neg_result = 0;
            }
            else if(pos1 && neg2)
            {
                if(compare_list(head1, head2) >= 0)
                {
                    subtraction(&head1, &tail1, &head2, &tail2,
                                &headR, &tailR);
                    neg_result = 0;
                }
                else
                {
                    subtraction(&head2, &tail2, &head1, &tail1,
                                &headR, &tailR);
                    neg_result = 1;
                }
            }
            else if(neg1 && neg2)
            {
                addition(&head1, &tail1, &head2, &tail2,
                         &headR, &tailR);
                neg_result = 1;
            }
            else
            {
                if(compare_list(head1, head2) >= 0)
                {
                    subtraction(&head1, &tail1, &head2, &tail2,
                                &headR, &tailR);
                    neg_result = 1;
                }
                else
                {
                    subtraction(&head2, &tail2, &head1, &tail1,
                                &headR, &tailR);
                    neg_result = 0;
                }
            }
            break;

        case '-':

            if(pos1 && pos2)
            {
                if(compare_list(head1, head2) >= 0)
                {
                    subtraction(&head1, &tail1, &head2, &tail2,
                                &headR, &tailR);
                    neg_result = 0;
                }
                else
                {
                    subtraction(&head2, &tail2, &head1, &tail1,
                                &headR, &tailR);
                    neg_result = 1;
                }
            }
            else if(pos1 && neg2)
            {
                addition(&head1, &tail1, &head2, &tail2,
                         &headR, &tailR);
                neg_result = 0;
            }
            else if(neg1 && pos2)
            {
                addition(&head1, &tail1, &head2, &tail2,
                         &headR, &tailR);
                neg_result = 1;
            }
            else
            {
                if(compare_list(head1, head2) >= 0)
                {
                    subtraction(&head1, &tail1, &head2, &tail2,
                                &headR, &tailR);
                    neg_result = 1;
                }
                else
                {
                    subtraction(&head2, &tail2, &head1, &tail1,
                                &headR, &tailR);
                    neg_result = 0;
                }
            }
            break;

        case '*':
        case 'x':
        case 'X':

            multiplication(&head1, &tail1, &head2, &tail2,
                           &headR, &tailR);

            neg_result = neg1 ^ neg2;
            break;

        case '/':

            if(division(&head1, &tail1, &head2, &tail2,
                        &headR, &tailR) == FAILURE)
            {
                printf("Error: Division by zero\n");

                dl_delete_list(&head1, &tail1);
                dl_delete_list(&head2, &tail2);
                dl_delete_list(&headR, &tailR);

                return FAILURE;
            }

            neg_result = neg1 ^ neg2;
            break;
    }

    // Check whether the result is zero
    if (headR != NULL && headR->data == 0 &&
        headR->next == NULL)
    {
        neg_result = 0;
    }

    printf("Result: ");

    if (neg_result)
        printf("-");

    print_list(headR);
    printf("\n");

    dl_delete_list(&head1, &tail1);
    dl_delete_list(&head2, &tail2);
    dl_delete_list(&headR, &tailR);
    return SUCCESS;
}
