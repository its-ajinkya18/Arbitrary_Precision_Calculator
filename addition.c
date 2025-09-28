/*******************************************************************************************************************************************************************
*Title			: Addition
*Description		: This function performs addition of two given large numbers and store the result in the resultant list.
*Prototype		: int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR);
*Input Parameters	: head1: Pointer to the first node of the first double linked list.
			: tail1: Pointer to the last node of the first double linked list.
			: head2: Pointer to the first node of the second double linked list.
			: tail2: Pointer to the last node of the second double linked list.
			: headR: Pointer to the first node of the resultant double linked list.
			: tailR: Pointer to the last node of the resultant double linked list.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "apc.h"

data_t addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
	/* Definition goes here */
	Dlist *temp1 = *tail1, *temp2 = *tail2;
	int carry = 0, result, data, value1, value2;
	while(temp1 != NULL || temp2 != NULL)
	{
		if(temp1 == NULL)
			value1 = 0;
		else
			value1 = temp1->data;
		if(temp2 == NULL)
			value2 = 0;
		else
			value2 = temp2->data;
			
		result = value1 + value2 + carry;
		if(result > 9)
			carry = 1;
		else
			carry = 0;

		data = result % 10;
		insert_first(headR, tailR, data);
		
		if(temp1 != NULL)
			temp1 = temp1->prev;
		if(temp2 != NULL)
			temp2 = temp2->prev;
		
	}
	if(carry == 1)
		insert_first(headR, tailR, carry);
	return SUCCESS;
}