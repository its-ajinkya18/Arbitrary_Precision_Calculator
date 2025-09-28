/*******************************************************************************************************************************************************************
*Title			: Subtraction
*Description		: This function performs subtraction of two given large numbers and store the result in the resultant list.
*Prototype		: int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR);
*Input Parameters	: head1: Pointer to the first node of the first double linked list.
			: tail1: Pointer to the last node of the first double linked list.
			: head2: Pointer to the first node of the second double linked list.
			: tail2: Pointer to the last node of the second double linked list.
			: headR: Pointer to the first node of the resultant double linked list.
			: tailR: Pointer to the last node of the resultant double linked list.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "apc.h"

data_t subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
	/* Definition goes here */
	Dlist *swap1, *swap2;
	int borrow = 0, value1, value2, result;
	if(check_greter(*head1, *head2) == OP2_GRETER)
	{
		flag = 1;

		swap1 = *head1;
		*head1 = *head2;
		*head2 = swap1;

		swap2 = *tail1;
		*tail1 = *tail2;
		*tail2 = swap2;
	}
	Dlist *temp1 = *tail1, *temp2 = *tail2;

	while(temp1 != NULL || temp2 != NULL)
	{
		if(temp1 != NULL)
			value1 = temp1->data;
		if(temp2 == NULL)
			value2 = 0;
		else
			value2 = temp2->data;

		if(borrow == 1)
		{
			value1--;
			borrow = !borrow;
		}
		if(value1 < value2)
		{
			borrow = !borrow;
			value1 = value1 + 10;
		}
		result = value1 - value2;
		insert_first(headR, tailR, result);

		if(temp1 != NULL)
			temp1 = temp1->prev;
		if(temp2 != NULL)
			temp2 = temp2->prev;
	}
	remove_initial_zeros(headR, tailR);
	return SUCCESS;	
}