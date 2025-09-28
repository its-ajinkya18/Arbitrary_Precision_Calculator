/*******************************************************************************************************************************************************************
*Title			: Multiplication
*Description		: This function performs multiplication of two given large numbers and store the result in the resultant list.
*Prototype		: int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR);
*Input Parameters	: head1: Pointer to the first node of the first double linked list.
			: tail1: Pointer to the last node of the first double linked list.
			: head2: Pointer to the first node of the second double linked list.
			: tail2: Pointer to the last node of the second double linked list.
			: headR: Pointer to the first node of the resultant double linked list.
			: tailR: Pointer to the last node of the resultant double linked list.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "apc.h"

int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
	/* Definition goes here */
	if (*head1 == NULL || *head2 == NULL)
    	return FAILURE;
	Dlist *head_r1 = NULL, *tail_r1 = NULL, *head_r2 = NULL, *tail_r2 = NULL, *temp1, *temp2 = *tail2;
	int carry, count = 0, result, data;
	
	while(temp2 != NULL)
	{
		carry = 0;
		temp1 = *tail1;
		while(temp1 != NULL)
		{
			result = (temp1->data * temp2->data) + carry;
			carry = result / 10;
			data = result % 10;
			insert_first(&head_r1, &tail_r1, data);
			temp1 = temp1->prev;
		}
		if(carry > 0)
			insert_first(&head_r1, &tail_r1, carry);
		for(int i=0;i<count;i++)
			insert_last(&head_r1, &tail_r1, 0);
		if(*headR == NULL)
        {
            *headR = head_r1;
            *tailR = tail_r1;
			head_r1 = NULL;
			tail_r1 = NULL;
        }
        else
        { 
            addition(headR, tailR, &head_r1, &tail_r1, &head_r2, &tail_r2);
            free_list(headR, tailR);
            *headR = head_r2;
            *tailR = tail_r2;
			free_list(&head_r1, &tail_r1);
			head_r2 = NULL;
			tail_r2 = NULL;
        }
		count++;
		temp2 = temp2->prev;
	}	
}