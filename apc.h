#ifndef APC_H
#define APC_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

extern int flag;
extern int oper;

#define SUCCESS 0
#define FAILURE -1
#define OP2_GRETER 1
#define OP1_GRETER 2
#define EQUAL 3

typedef int data_t;
typedef struct node
{
	struct node *prev;
	data_t data;
	struct node *next;
}Dlist;

/* Include the prototypes here */
data_t read_and_validation(char * argv[], char *operator);
data_t digit_to_list(Dlist **head, Dlist **tail, char *argv);
data_t check_greter(Dlist *head1, Dlist *head2);
data_t check_is_digit(char *argv);
data_t insert_last(Dlist **head, Dlist **tail, int data);
data_t insert_first(Dlist **head, Dlist **tail, int data);
data_t delete_first(Dlist **head, Dlist **tail);
void print_list(Dlist *head);
data_t free_list(Dlist **head, Dlist **tail);
data_t traverse(Dlist *head);
data_t remove_sign(char *str);
data_t greter(char str1[], char str2[]);
data_t remove_initial_zeros(Dlist **head, Dlist **tail);
data_t addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR);
data_t subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR);
data_t multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR);
data_t division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR);

#endif