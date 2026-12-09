#include "apc.h"

int dl_insert_first(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));
    if(new == NULL)
        return FAILURE;

    new->data = data;
    new->prev = NULL;
    new->next = NULL;

    if(*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        new->next = *head;
        (*head)->prev = new;
        *head = new;
    }
    return SUCCESS;
}


int dl_insert_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));
    if(new == NULL)
        return FAILURE;

    new->data = data;
    new->prev = NULL;
    new->next = NULL;
    if(*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        new->prev = *tail;
        (*tail)->next = new;
        *tail = new; 
    }
    return SUCCESS;
}


int digit_to_list(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,char *argv[])
{
    int i = 0;
    // Skip optional sign
    if(argv[1][i] == '+' || argv[1][i] == '-')
        i++;
    while(argv[1][i] != '\0')
    {
        int digit = argv[1][i] - '0';
        if(dl_insert_last(head1, tail1, digit) == FAILURE)
        {
            printf("Memory allocation failed\n");
            return FAILURE;
        }
        i++;
    }
    i = 0;
    // Skip optional sign
    if(argv[3][i] == '+' || argv[3][i] == '-')
        i++;
    while(argv[3][i] != '\0')
    {
        int digit = argv[3][i] - '0';

        if(dl_insert_last(head2, tail2, digit) == FAILURE)
        {
            printf("Memory allocation failed\n");
            return FAILURE;
        }
        i++;
    }
    return SUCCESS;
}


void dl_delete_list(Dlist**head,Dlist**tail)
{
	Dlist *temp = *head;
	while(temp!=NULL)
	{
		Dlist*next=temp->next;
		free(temp);
		temp=next;
	}
	*head=NULL;
	*tail=NULL;
}


void print_list(Dlist *head)
{
    if (head == NULL)
    {
        printf("INFO : List is empty");
    }
    else
    {
        while (head != NULL)
        {
            printf("%d", head->data);
            head = head->next;
        }
    }
}


void leading_zeroes(Dlist **head, Dlist **tail)
{
    (void)tail;
    while (*head != NULL && (*head)->data == 0 && (*head)->next != NULL)
    {
        Dlist *temp = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(temp);
    }
}

int valid_operand(const char *str)
{
    int i=0;
    if(str == NULL || str[0] == '\0')
        return FAILURE;
    if(str[0] == '+' || str[0] == '-')
        i++;
    if(str[i] == '\0')
        return FAILURE;
    while (str[i])    
    {
        if(!isdigit((unsigned char)str[i]))
            return FAILURE;
        i++;
    }
    return SUCCESS;    
}