#ifndef HEAD_H
#define HEAD_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<math.h>

#define TRUE 1
#define FALSE 0

//���ݽṹ
struct Sym_Stack//��������ŵ� ջ
{
	int maxnum;
	int top;//ָʾջ���±꣬��ջtop=-1
	char *symbol;//�����
};
typedef struct Sym_Stack Sym_Stack;
typedef Sym_Stack *PSym_Stack;//ָ��

struct Num_Stack//�����ݵ� ջ
{
	int maxnum;
	int top;//ָʾջ���±꣬��ջtop=-1
	double *number;//������
};
typedef struct Num_Stack Num_Stack;
typedef Num_Stack *PNum_Stack;//ָ��






//��������
char* scanf_mid_formula();

PSym_Stack create_sym_stack(int m);
void push_sym_stack(PSym_Stack sym_stack,char x);
void pop_sym_stack(PSym_Stack sym_stack);
char top_sym_stack(PSym_Stack sym_stack);

PNum_Stack create_num_stack(int m);
void push_num_stack(PNum_Stack num_stack,double x);
void pop_num_stack(PNum_Stack num_stack);
double top_num_stack(PNum_Stack num_stack);

int transfer_mid_to_lat(char *mid,char *lat);
int calculate(char *lat,double *result);



#endif