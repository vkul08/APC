#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>


#define SUCCESS		1
#define FAILURE		0

#define SAME		0
#define OPERAND1	1
#define OPERAND2	2

typedef struct node
{
    struct node *prev;
    int data;
    struct node *next;
}node;



int create_list(char *str, node **head, node **tail);
int insert_last(node **head, node **tail, int data);

int addition(node *tail1, node *tail2, node **headR, node **tailR);
int subtraction(node *tail1, node *tail2, node **headR, node **tailR);
int multiplication(node *tail1, node *tail2, node **headR, node **tailR);
int cla_validation(int argc, char *argv[]);
int division(node *tail1, node *tail2, node **headR, node **tailR);
int modulus(node *tail1, node *tail2, node **headR, node **tailR);

int create_list(char *str, node **head, node **tail);

int insert_first(node **head, node **tail, int data);
int insert_last(node **head, node **tail, int data);
int delete_list(node **head, node **tail);
void print_list(node *head);

int compare_list(node *head1, node *head2);
int list_len(node *head);
void remove_pre_zeros(node **head);

void print_list(node *head);

#endif
