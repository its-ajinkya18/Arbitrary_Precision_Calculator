/**************************************************************************************************************************************************************
 *Title		: main function(Driver function)
 *Description	: This function is used as the driver function for the all the functions
 ***************************************************************************************************************************************************************/

 #include "apc.h"

int flag = 0;
int oper = 0;

int main(int argc, char *argv[])
{
    /* Declare the pointers */
    /* Initialize the pointers */
    Dlist *head1 = NULL, *tail1 = NULL, *head2 = NULL, *tail2 = NULL, *headR = NULL, *tailR = NULL;
    char option, operator;

	if(argc != 4)
	{
		printf("Error! Invalide numbers of argument passed\n");
		return FAILURE;
	}
	/* extract the operator */
	operator = argv[2][0];
	if(read_and_validation(argv, &operator) == FAILURE)
	{
		printf("Error! Read and validation failed\n");
		return FAILURE;
	}
    /* function to convert CLA to list */
	digit_to_list(&head1, &tail1, argv[1]);
	digit_to_list(&head2, &tail2, argv[3]);
    switch (operator)
    {
	case '+':
	    /* call the function to perform the addition operation */
		addition(&head1, &tail1, &head2, &tail2, &headR, &tailR);
	    break;
	case '-':
		/* call the function to perform the subtraction operation */
		subtraction(&head1, &tail1, &head2, &tail2, &headR, &tailR);
	    break;
	case '*':	
	    /* call the function to perform the multiplication operation */
		multiplication(&head1, &tail1, &head2, &tail2, &headR, &tailR);
	    break;
	case '/':	
	    /* call the function to perform the division operation */
		division(&head1, &tail1, &head2, &tail2, &headR, &tailR);
	    break;
	case 'x':	
	    /* call the function to perform the multiplication operation */
		multiplication(&head1, &tail1, &head2, &tail2, &headR, &tailR);
	    break;
	default:
	    printf("Invalid Input:-( Try again...\n");
    }
	if(flag == 1 || oper == 1)
	{
		printf("-");
		print_list(headR);
	}
	else
		print_list(headR);
    return 0;
}
data_t read_and_validation(char *argv[], char *operator)
{
	if(strlen(argv[2]) != 1)
		return FAILURE;
	if(argv[2][0] != '+' && argv[2][0] != '-' && argv[2][0] != '*' && argv[2][0] != '/' && argv[2][0] != 'x')
		return FAILURE;
	if(argv[2][0] == '*' || argv[2][0] == 'x' || argv[2][0] == '/')
	{
		if((argv[1][0] == '+' && argv[3][0] == '-') || (argv[1][0] == '-' && argv[3][0] == '+'))
		{
			*operator = argv[2][0];
			oper = 1;
		}
		else if((argv[1][0] == '-' && argv[3][0] == '-') || (argv[1][0] == '+' && argv[3][0] == '+'))
			*operator = argv[2][0];
		else if(argv[1][0] == '-' || argv[3][0] == '-')
		{
			*operator = argv[2][0];
			oper = 1;
		}
		else
			*operator = argv[2][0];
	}
	char op = argv[2][0];
    int res;

    
    int sign1 = (argv[1][0] == '-') ? -1 : 1;
    int sign2 = (argv[3][0] == '-') ? -1 : 1;

    
    char *num1 = (argv[1][0] == '-' || argv[1][0] == '+') ? argv[1] + 1 : argv[1];
    char *num2 = (argv[3][0] == '-' || argv[3][0] == '+') ? argv[3] + 1 : argv[3];

    
    res = greter(num1, num2);

    
    if (op == '+')
    {
        if (sign1 == -1 && sign2 == -1)            // -num1 + -num2
        {
            *operator = '+';
            oper = 1;  
        }
        else if (sign1 == -1 && sign2 == 1)        // -num1 + num2
        {
            *operator = '-';
            if (res == OP1_GRETER) oper = 1;       
        }
        else if (sign1 == 1 && sign2 == -1)        // num1 + -num2
        {
            *operator = '-';
            if (res == OP2_GRETER) oper = 1;       
        }
        else                                       // num1 + num2 
        {
            *operator = '+';
            oper = 0; 
        }
    }
    else if (op == '-') // subtraction
    {
        if (sign1 == -1 && sign2 == -1)            // -num1 - -num2
        {
            *operator = '-';
            if (res == OP1_GRETER) oper = 1;      
        }
        else if (sign1 == -1 && sign2 == 1)        // -num1 - num2
        {
            *operator = '+';
            oper = 1; 
        }
        else if (sign1 == 1 && sign2 == -1)        // num1 - -num2
        {
            *operator = '+';
            oper = 0; 
        }
        else if (sign1 == 1 && sign2 == 1)         // num1 - num2
        {
            *operator = '-';
            if (res == OP2_GRETER) oper = 1;      
        }
    }
	remove_sign(argv[1]);
	if(check_is_digit(argv[1]) == FAILURE)
		return FAILURE;
	remove_sign(argv[3]);
	if(check_is_digit(argv[3]) == FAILURE)
		return FAILURE;
	return SUCCESS;
}
data_t greter(char str1[], char str2[])
{
    int sign1 = 1, sign2 = 1;

    
    if (str1[0] == '-') sign1 = -1, str1++;
    else if (str1[0] == '+') str1++;

    if (str2[0] == '-') sign2 = -1, str2++;
    else if (str2[0] == '+') str2++;

    int len1 = strlen(str1);
    int len2 = strlen(str2);

    
    if (sign1 != sign2)
        return (sign1 > sign2) ? OP1_GRETER : OP2_GRETER;

    
    if (sign1 == 1)
    {
        if (len1 > len2) return OP1_GRETER;
        if (len2 > len1) return OP2_GRETER;

        int cmp = strcmp(str1, str2);
        if (cmp > 0) return OP1_GRETER;
        else if (cmp < 0) return OP2_GRETER;
        else return EQUAL;
    }
    else
    {
        if (len1 > len2) return OP2_GRETER;
        if (len2 > len1) return OP1_GRETER;

        int cmp = strcmp(str1, str2);
        if (cmp > 0) return OP2_GRETER;
        else if (cmp < 0) return OP1_GRETER;
        else return EQUAL;
    }
}

data_t remove_sign(char str[])
{
	int size = strlen(str), i;
	if(str[0] == '+' || str[0] == '-')
	{
		for(i=0;i<size-1;i++)
			str[i] = str[i+1];
		str[i] = '\0';
	}
}
data_t digit_to_list(Dlist **head, Dlist **tail, char *argv)
{
	int data;
	for(int i=0; argv[i] != '\0'; i++)
	{
		data = argv[i] - 48;
		if(insert_last(head, tail, data) == FAILURE)
			return FAILURE;
	}
	return SUCCESS;
}
data_t check_greter(Dlist *head1, Dlist *head2)
{
    int count1 = traverse(head1);
    int count2 = traverse(head2);

    if(count1 < count2)
        return OP2_GRETER;
    if(count1 > count2)
        return OP1_GRETER;

    // If counts equal, compare digit by digit
    while(head1 != NULL && head2 != NULL)
    {
        if(head1->data < head2->data)
            return OP2_GRETER;
        else if(head1->data > head2->data)
            return OP1_GRETER;

        head1 = head1->next;
        head2 = head2->next;
    }
    return EQUAL;
}

data_t check_is_digit(char *argv)
{
	for(int i=0; argv[i] != '\0'; i++)
	{
		if(isdigit(argv[i]) == 0)
			return FAILURE;
	}
	return SUCCESS;
}
data_t insert_last(Dlist ** head, Dlist **tail, int data)
{
	if(*head == NULL)
    {
        Dlist *new = malloc(sizeof(Dlist));
        if(new == NULL)
            return FAILURE;
        new->data = data;
        new->next = NULL;
        new->prev = NULL;
        *head = new;
        *tail = new;
        return SUCCESS;
    }
    Dlist *new = malloc(sizeof(Dlist));
    if(new == NULL)
        return FAILURE;
    new->data = data;
    new->next = NULL;
    new->prev = *tail;
    (*tail)->next = new;
    *tail = new;
    return SUCCESS;
}
data_t insert_first(Dlist **head, Dlist **tail, int data)
{
	if(*head == NULL)
    {
        //create new node
        Dlist *new = malloc(sizeof(Dlist));
        if(new == NULL)
            return FAILURE;
        // update new nodes data nad links
        new->data = data;
        new->next = NULL;
        new->prev = NULL;
        *head = new;
        *tail = new;
        return SUCCESS;
    }
    Dlist *new = malloc(sizeof(Dlist));
    if(new == NULL)
        return FAILURE;
    new->data = data;
    new->prev = NULL;
    (*head)->prev = new;
    new->next = *head;
    *head = new;
    return SUCCESS;
}
data_t delete_first(Dlist **head, Dlist **tail)
{
    if(*head == NULL)
        return FAILURE;
    if(*head == *tail)
    {
        free(*head);
        *head = NULL;
        *tail = NULL;
        return SUCCESS;
    }
    *head = (*head)->next;
    free((*head)->prev);
    (*head)->prev = NULL;
    return SUCCESS;
}
void print_list(Dlist *head)
{
	/* Cheking the list is empty or not */
	if (head == NULL)
		printf("INFO : List is empty\n");
	else
	{
	    while (head)		
	    {
		    printf("%d", head -> data);

		    /* Travering in forward direction */
		    head = head -> next;
	    }
    }
	printf("\n");
}
data_t traverse(Dlist *head)
{
	int count=0;
	while(head != NULL)
	{
		count++;
		head = head->next;
	}
	return count;
}
data_t remove_initial_zeros(Dlist **head, Dlist **tail)
{
	Dlist *temp = *head;
	while(temp != NULL)
	{
		if(*head == * tail)
			break;
		if(temp->data != 0)
			break;
		delete_first(head, tail);
		temp = temp->next;
	}
}
data_t free_list(Dlist **head, Dlist **tail)
{
    Dlist *temp = *head;
    while (temp)
    {
        Dlist *next = temp->next;
        free(temp);
        temp = next;
    }
    *head = NULL;
	*tail = NULL;
}