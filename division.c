/*******************************************************************************************************************************************************************
*Title			: Division
*Description		: This function performs division of two given large numbers and store the result in the resultant list.
*Prototype		: int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR);
*Input Parameters	: head1: Pointer to the first node of the first double linked list.
			: tail1: Pointer to the last node of the first double linked list.
			: head2: Pointer to the first node of the second double linked list.
			: tail2: Pointer to the last node of the second double linked list.
			: headR: Pointer to the first node of the resultant double linked list.
			: tailR: Pointer to the last node of the resultant double linked list.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "apc.h"

int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
	/* Definition goes here */
	Dlist * new = malloc(sizeof(Dlist));
	new->data = 0;
	new->next = NULL;
	new->prev = NULL;
	*headR = new;
	*tailR = new;
	
	Dlist *add_res_h = NULL, *add_res_t= NULL;
	Dlist *temp = *head2;
	while(temp != NULL)
	{
		insert_last(&add_res_h, &add_res_t, temp->data);
		temp = temp->next;
	}
	
	Dlist *temp_list_h = NULL, *temp_list_t = NULL;
	Dlist *one_h = NULL, *one_t = NULL;
	Dlist *new1 = malloc(sizeof(Dlist));
	new1->data = 1;
	new1->next = NULL;
	new1->prev = NULL;
	one_h = new1;
	one_t = new1;

	int count = 0;

	while(check_greter(*head1, add_res_h) == OP1_GRETER || check_greter(*head1, add_res_h) == EQUAL)
	{
		addition(&add_res_h, &add_res_t, head2, tail2, &temp_list_h, &temp_list_t);
		add_res_h = temp_list_h;
		add_res_t = temp_list_t;
		temp_list_h = NULL;
		temp_list_t = NULL;
		addition(headR, tailR, &one_h, &one_t, &temp_list_h, &temp_list_t);
		*headR = temp_list_h;
		*tailR = temp_list_t;
		temp_list_h = NULL;
		temp_list_t = NULL;
	}
}
