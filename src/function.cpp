#include"head.h"
char *scanf_mid_formula()//输入中缀表达式
{
	char * buffer;
	buffer =(char *)malloc(sizeof(char)*128);
	printf("\n");

	fgets(buffer, 128, stdin);
	
	return buffer;
}


PSym_Stack create_sym_stack(int m)//创建空的 存运算符的 栈，最大长度m
{
	PSym_Stack sym_stack=(PSym_Stack)malloc(sizeof(Sym_Stack));
	if(sym_stack!=NULL)
	{
		sym_stack->symbol=(char *)malloc(sizeof(char)*m);//给他开辟m个节点
		if(sym_stack->symbol!=NULL)
		{
			sym_stack->maxnum=m;
			sym_stack->top=-1;//-1表示空栈
			return sym_stack;
		}
		else
			free(sym_stack);
	}
	printf("Out of space!\n");
}
void push_sym_stack(PSym_Stack sym_stack,char x)//在符号栈中 加入元素x
{
	if(sym_stack->top>=sym_stack->maxnum-1)//如果满了
	{
		printf("The symbol stack is full!\n");
	}
	else
	{
		sym_stack->top++;
		sym_stack->symbol[sym_stack->top]=x;
	}
}
void pop_sym_stack(PSym_Stack sym_stack)//弹出栈顶
{
	if(sym_stack->top==-1)//如果空了
	{
		printf("The symbol stack is empty!\n");
	}
	else
	{
		sym_stack->top--;
	}

}
char top_sym_stack(PSym_Stack sym_stack)//取 符号栈 的top元素
{
	if(sym_stack->top==-1)
	{
		printf("The symbol stack is empty!\n");//无返回值?
	}
	else
	{
		return(sym_stack->symbol[sym_stack->top]);
	}

}

PNum_Stack create_num_stack(int m)//创建空的 存num的 栈，最大长度m
{
	PNum_Stack num_stack=(PNum_Stack)malloc(sizeof(Num_Stack));
	if(num_stack!=NULL)
	{
		num_stack->number=(double *)malloc(sizeof(double)*m);//开辟m个节点
		if(num_stack->number!=NULL)
		{
			num_stack->maxnum=m;
			num_stack->top = -1; //-1表示空栈
			return num_stack;
		}
		else
			free(num_stack);
	}
	printf("Out of space!\n");
}
void push_num_stack(PNum_Stack num_stack,double x)//加入元素x
{
	if(num_stack->top>=num_stack->maxnum-1)// 如果满了
	{
		printf("The num stack is full!\n");
	}
	else
	{
		num_stack->top++;
		num_stack->number[num_stack->top]=x;
	}
}
void pop_num_stack(PNum_Stack num_stack)//弹出栈顶
{
	if(num_stack->top==-1)//如果空了
	{
		printf("The num stack is empty!\n");
	}
	else
	{
		num_stack->top--;
	}

}
double top_num_stack(PNum_Stack num_stack)//取栈顶
{
	if(num_stack->top==-1)
	{
		printf("The num stack is empty!\n");//
	}
	else
	{
		return(num_stack->number[num_stack->top]);
	}

}

int transfer_mid_to_lat(char *mid,char *lat)//中缀转后缀// 成功返回TRUE
{
	int i;
	int j=0;
	int f=0;//写入fun_formula的计数
	int r;//把函数值写入lat的计数
	int k;//提取函数内部表达式的计数
	int brack;//括号状态
	int state=FALSE;//FALSE: 刚读入的不是数字；TRUE:刚读入的是数字0~9; 2表示进入数学函数状态
	char c,c2;
	
	char *fun_formula;//函数内部表达式
	char *lat2;
	double *result;
	double fresult;
	char *res;
	
	
	PSym_Stack sym_stack;//运算符栈
	sym_stack=create_sym_stack(64);//建立一个最大长度64的空栈
	
	if(mid[0]=='\0')//空表达式
	{
		free(sym_stack);
		lat[j++]='\0';
		return FALSE;
	}
	
	for(i=0;mid[i]!='\0';i++)
	{
		c=mid[i];
		switch(c)
		{
		     case ' ':case '\t':case '\n':
				 if(state==TRUE)
					 lat[j++]=' ';//输出空格
				 state=FALSE;
				 break;
			 
			 case '0':case '1':case '2':case '3':case '4':case '5':case '6':case '7':case '8':case '9':case '.':
				 if(state==FALSE)
				 {
					 lat[j++]=' ';
				 }
				 state=TRUE;
				 lat[j++]=c;
				 break;
				 
			 case '(':
				 if(state==TRUE)
					 lat[j++]=' ';
				 state=FALSE;
				 push_sym_stack(sym_stack,c);
				 break;

			 case ')':
				 if(state==TRUE)
					 lat[j++]=' ';
				 state=FALSE;
				 c2=')';
				 while(sym_stack->top!=-1)//当栈非空
				 {
					 c2=top_sym_stack(sym_stack);
					 pop_sym_stack(sym_stack);//取栈顶，出栈
					 if(c2=='(')
					 {
						 break;
					 }
					 lat[j++]=c2;
				 }
				 if(c2!='(')
				 {
					 free(sym_stack);
					 lat[j++]='\0';
					 return FALSE;
				 }
				 break;

			 case '+'://case '-'://负号和减号有所区别
				 if(state==TRUE)
					 lat[j++]=' ';
				 state=FALSE;
				 while(sym_stack->top!=-1)
				 {
					 c2=top_sym_stack(sym_stack);
					 if(c2=='+'||c2=='-'||c2=='*'||c2=='/'||c2=='^')//添加^
					 {
						 pop_sym_stack(sym_stack);
						 lat[j++]=c2;
					 }
					 else
						 break;
				 }
				 push_sym_stack(sym_stack,c);
				 break;

			 case '-':
				 if(state==TRUE&&mid[i-1]!='-')//如果-号跟在数后面，作为减号（双目运算符），下面和+号一样处理
				 {
					 lat[j++]=' ';
					 state=FALSE;
					 while(sym_stack->top!=-1)
					 {
						 c2=top_sym_stack(sym_stack);
						 if(c2=='+'||c2=='-'||c2=='*'||c2=='/'||c2=='^')//
						 {
							 pop_sym_stack(sym_stack);
							 lat[j++]=c2;
						 }
						 else
							 break;
					 }
					 push_sym_stack(sym_stack,c);
					 break;
				 }
				 if(state==TRUE&&mid[i-1]=='-')//如果-号前面还有-号，这一个是负号
				 {
					 state=TRUE;
					 lat[j++]=c;
					 break;
				 }
				 if(state==FALSE)//如果-号不是跟在数或-号后面，这是作为负号，与后面的数连在一起作为整体写入后缀lat
				 {
					 lat[j++]=' ';
					 state=TRUE;
					 lat[j++]=c;
					 break;
				 }

			 case '*':case '/':
				 if(state==TRUE)
					 lat[j++]=' ';
				 state=FALSE;
				 if(sym_stack->top!=-1)
				 {
					 c2=top_sym_stack(sym_stack);
					 if(c2=='*'||c2=='/'||c2=='^')//
					 {
						 pop_sym_stack(sym_stack);
						 lat[j++]=c2;
					 }
				 }
				 push_sym_stack(sym_stack,c);
				 break;

			 case '^'://乘方
				 if(state==TRUE)
					 lat[j++]=' ';
				 state=FALSE;
				 if(sym_stack->top!=-1)
				 {
					 c2=top_sym_stack(sym_stack);
					 if(c2=='^')
					 {
						 pop_sym_stack(sym_stack);
						 lat[j++]=c2;
					 }
				 }
				 push_sym_stack(sym_stack,c);
				 break;

			 case 's'://可能是sin
				 if(state==TRUE&&mid[i-1]!='-')//不允许省略*号
				 {
					 free(sym_stack);
					 lat[j++]='\0';
					 return FALSE;
				 }
				 if(mid[i+1]=='i'&&mid[i+2]=='n'&&mid[i+3]=='(')//sin
				 {
					 f=0;
					 k=i+4;
					 brack=1;//有左括号+1，有有括号-1， brack = 0时括号完整
					 fun_formula=(char *)malloc(sizeof(char)*64);//记得释放
					 for(;brack!=0&&mid[k]!='\0';k++)
					 {
						 if(mid[k]=='(')
							 brack++;
						 if(mid[k]==')')
							 brack--;
						 if(brack!=0)
						 {
							 fun_formula[f++]=mid[k];
						 }
					 }
					 if(brack!=0)//括号不匹配，有错误
					 {
						 free(sym_stack);
						 lat[j++]='\0';
						 return FALSE;
					 }
					 fun_formula[f++]='\0';//获取 函数内部表达式 完毕
					 i=k-1;
					 //printf("%s",fun_formula);

					 lat2=(char *)malloc(sizeof(char)*64);
					 if(transfer_mid_to_lat(fun_formula,lat2)==0)//递归调用
					 {
						 free(fun_formula);
						free(lat2);
						free(sym_stack);
						lat[j++]='\0';
						return FALSE;
					 }

					 result=(double *)malloc(sizeof(double));
					 calculate(lat2,result);//计算函数内部
					 fresult=sin(*result);//计算函数值

					 res=(char *)malloc(sizeof(char)*20);
					 sprintf(res,"%.10f",fresult);//把函数值写到res中

					 for(r=0;res[r]!='\0';r++)
					 {
						 lat[j++]=res[r];
					 }
					 state=TRUE;//函数值整体相当于读入的数

					 free(fun_formula);//
					 free(lat2);
					 free(res);
					 free(result);
					 
					 break;
				 }
				 else
				 {
					 free(sym_stack);
					 lat[j++]='\0';
					 return FALSE;
				 }

			 case 'c'://可能cos
				 if(state==TRUE&&mid[i-1]!='-')
				 {
					 free(sym_stack);
					 lat[j++]='\0';
					 return FALSE;
				 }
				 if(mid[i+1]=='o'&&mid[i+2]=='s'&&mid[i+3]=='(')//cos
				 {
					 f=0;
					 k=i+4;
					 brack=1;//
					 fun_formula=(char *)malloc(sizeof(char)*64);//
					 for(;brack!=0&&mid[k]!='\0';k++)
					 {
						 if(mid[k]=='(')
							 brack++;
						 if(mid[k]==')')
							 brack--;
						 if(brack!=0)
						 {
							 fun_formula[f++]=mid[k];
						 }
					 }
					 if(brack!=0)//括号不匹配
					 {
						 free(sym_stack);
						 lat[j++]='\0';
						 return FALSE;
					 }
					 fun_formula[f++]='\0';//
					 i=k-1;
					 //printf("%s",fun_formula);

					 lat2=(char *)malloc(sizeof(char)*64);
					 if(transfer_mid_to_lat(fun_formula,lat2)==0)//递归
					 {
						 free(fun_formula);
						free(lat2);
						free(sym_stack);
						lat[j++]='\0';
						return FALSE;
					 }
					 
						 result=(double *)malloc(sizeof(double));
					     calculate(lat2,result);//
					     fresult=cos(*result);//

					     res=(char *)malloc(sizeof(char)*20);
					     sprintf(res,"%.10f",fresult);//

					     for(r=0;res[r]!='\0';r++)
					     {
						     lat[j++]=res[r];
					     }
					     state=TRUE;//
					 
					 

					 free(fun_formula);//
					 free(lat2);
					 free(res);
					 free(result);
					 
					 break;
				 }
				 else
				 {
					 free(sym_stack);
					 lat[j++]='\0';
					 return FALSE;
				 }
			 
			 case 't'://可能是tan
				 if(state==TRUE&&mid[i-1]!='-')//���ǰ�������֣����ش��󣬲�����ʡ�Գ˺�
				 {
					 free(sym_stack);
					 lat[j++]='\0';
					 return FALSE;
				 }
				 if(mid[i+1]=='a'&&mid[i+2]=='n'&&mid[i+3]=='(')//tan����
				 {
					 f=0;
					 k=i+4;
					 brack=1;//��������+1����������-1��brack=0ʱ����������ȷ
					 fun_formula=(char *)malloc(sizeof(char)*64);//�ǵ�Ҫ�ͷ�
					 for(;brack!=0&&mid[k]!='\0';k++)
					 {
						 if(mid[k]=='(')
							 brack++;
						 if(mid[k]==')')
							 brack--;
						 if(brack!=0)
						 {
							 fun_formula[f++]=mid[k];
						 }
					 }
					 if(brack!=0)//������Ų�ƥ�䣬���ʽ�д���
					 {
						 free(sym_stack);
						 lat[j++]='\0';
						 return FALSE;
					 }
					 fun_formula[f++]='\0';//��ȡ �����ڲ����ʽ ���
					 i=k-1;
					 //printf("%s",fun_formula);

					 lat2=(char *)malloc(sizeof(char)*64);
					 if(transfer_mid_to_lat(fun_formula,lat2)==0)//�ݹ����,�Ѻ����ڲ����ʽ��ת���ɺ�׺ʽ
					 {
						 free(fun_formula);
						free(lat2);
						free(sym_stack);
						lat[j++]='\0';
						return FALSE;
					 }
					 
						 result=(double *)malloc(sizeof(double));
					     calculate(lat2,result);//����������ڲ����ʽ
					     fresult=tan(*result);//���㺯��ֵ

					     res=(char *)malloc(sizeof(char)*20);
					     sprintf(res,"%.10f",fresult);//�Ѻ���ֵд��res�ַ�����

					     for(r=0;res[r]!='\0';r++)
					     {
						     lat[j++]=res[r];
					     }
					     state=TRUE;//����ֵ�����൱�ڶ������
					 
					 free(fun_formula);//�Ѹ��ͷŵĿռ䶼�ͷŵ�
					 free(lat2);
					 free(res);
					 free(result);
					 
					 break;
				 }
				 else
				 {
					 free(sym_stack);
					 lat[j++]='\0';
					 return FALSE;
				 }

			case 'l'://������ln��lg����
				 if(state==TRUE&&mid[i-1]!='-')//������ʡ�Գ˺�//������Ƿ����������
				 {
					 free(sym_stack);
					 lat[j++]='\0';
					 return FALSE;
				 }
				 if(mid[i+1]=='n'&&mid[i+2]=='(')//ln����
				 {
					 f=0;
					 k=i+3;
					 brack=1;//��������+1����������-1��brack=0ʱ����������ȷ
					 fun_formula=(char *)malloc(sizeof(char)*64);//�ǵ�Ҫ�ͷ�
					 for(;brack!=0&&mid[k]!='\0';k++)
					 {
						 if(mid[k]=='(')
							 brack++;
						 if(mid[k]==')')
							 brack--;
						 if(brack!=0)
						 {
							 fun_formula[f++]=mid[k];
						 }
					 }
					 if(brack!=0)//������Ų�ƥ�䣬���ʽ�д���
					 {
						 free(sym_stack);
						 lat[j++]='\0';
						 return FALSE;
					 }
					 fun_formula[f++]='\0';//��ȡ �����ڲ����ʽ ���
					 i=k-1;
					 //printf("%s",fun_formula);

					 lat2=(char *)malloc(sizeof(char)*64);
					 if(transfer_mid_to_lat(fun_formula,lat2)==0)//�ݹ����,�Ѻ����ڲ����ʽ��ת���ɺ�׺ʽ
					 {
						 free(fun_formula);
						free(lat2);
						free(sym_stack);
						lat[j++]='\0';
						return FALSE;
					 }

					 result=(double *)malloc(sizeof(double));
					 calculate(lat2,result);//����������ڲ����ʽ
					 fresult=log(*result);//���㺯��ֵ

					 res=(char *)malloc(sizeof(char)*20);
					 sprintf(res,"%.10f",fresult);//�Ѻ���ֵд��res�ַ�����

					 for(r=0;res[r]!='\0';r++)
					 {
						 lat[j++]=res[r];
					 }
					 state=TRUE;//����ֵ�����൱�ڶ������

					 free(fun_formula);//�Ѹ��ͷŵĿռ䶼�ͷŵ�
					 free(lat2);
					 free(res);
					 free(result);
					 
					 break;
				 }
				 if(mid[i+1]=='g'&&mid[i+2]=='(')//lg����
				 {
					 f=0;
					 k=i+3;
					 brack=1;//��������+1����������-1��brack=0ʱ����������ȷ
					 fun_formula=(char *)malloc(sizeof(char)*64);//�ǵ�Ҫ�ͷ�
					 for(;brack!=0&&mid[k]!='\0';k++)
					 {
						 if(mid[k]=='(')
							 brack++;
						 if(mid[k]==')')
							 brack--;
						 if(brack!=0)
						 {
							 fun_formula[f++]=mid[k];
						 }
					 }
					 if(brack!=0)//������Ų�ƥ�䣬���ʽ�д���
					 {
						 free(sym_stack);
						 lat[j++]='\0';
						 return FALSE;
					 }
					 fun_formula[f++]='\0';//��ȡ �����ڲ����ʽ ���
					 i=k-1;
					 //printf("%s",fun_formula);

					 lat2=(char *)malloc(sizeof(char)*64);
					 if(transfer_mid_to_lat(fun_formula,lat2)==0)//�ݹ����,�Ѻ����ڲ����ʽ��ת���ɺ�׺ʽ
					 {
						 free(fun_formula);
						free(lat2);
						free(sym_stack);
						lat[j++]='\0';
						return FALSE;
					 }

					 result=(double *)malloc(sizeof(double));
					 calculate(lat2,result);//����������ڲ����ʽ
					 fresult=log10(*result);//���㺯��ֵ

					 res=(char *)malloc(sizeof(char)*20);
					 sprintf(res,"%.10f",fresult);//�Ѻ���ֵд��res�ַ�����

					 for(r=0;res[r]!='\0';r++)
					 {
						 lat[j++]=res[r];
					 }
					 state=TRUE;//����ֵ�����൱�ڶ������

					 free(fun_formula);//�Ѹ��ͷŵĿռ䶼�ͷŵ�
					 free(lat2);
					 free(res);
					 free(result);
					 
					 break;
				 }
				 else
				 {
					 free(sym_stack);
					 lat[j++]='\0';
					 return FALSE;
				 }

			case 'e'://������exp����//Ҳ��������Ȼ��������e
				if(state==TRUE&&mid[i-1]!='-')//������ʡ�Գ˺�//�����ǰ���Ƿ��� �ǿ��Ե�
				 {
					 free(sym_stack);
					 lat[j++]='\0';
					 return FALSE;
				 }
				 if(mid[i+1]=='x'&&mid[i+2]=='p'&&mid[i+3]=='(')//exp����
				 {
					 f=0;
					 k=i+4;
					 brack=1;//��������+1����������-1��brack=0ʱ����������ȷ
					 fun_formula=(char *)malloc(sizeof(char)*64);//�ǵ�Ҫ�ͷ�
					 for(;brack!=0&&mid[k]!='\0';k++)
					 {
						 if(mid[k]=='(')
							 brack++;
						 if(mid[k]==')')
							 brack--;
						 if(brack!=0)
						 {
							 fun_formula[f++]=mid[k];
						 }
					 }
					 if(brack!=0)//������Ų�ƥ�䣬���ʽ�д���
					 {
						 free(sym_stack);
						 lat[j++]='\0';
						 return FALSE;
					 }
					 fun_formula[f++]='\0';//��ȡ �����ڲ����ʽ ���
					 i=k-1;
					 //printf("%s",fun_formula);

					 lat2=(char *)malloc(sizeof(char)*64);
					if(transfer_mid_to_lat(fun_formula,lat2)==0)//�ݹ����,�Ѻ����ڲ����ʽ��ת���ɺ�׺ʽ//���ת��ʧ��
					{
						free(fun_formula);
						free(lat2);
						free(sym_stack);
						lat[j++]='\0';
						return FALSE;
					}

					 result=(double *)malloc(sizeof(double));
					 calculate(lat2,result);//����������ڲ����ʽ
					 fresult=exp(*result);//���㺯��ֵ

					 res=(char *)malloc(sizeof(char)*20);
					 sprintf(res,"%.10f",fresult);//�Ѻ���ֵд��res�ַ�����

					 for(r=0;res[r]!='\0';r++)
					 {
						 lat[j++]=res[r];
					 }
					 state=TRUE;//����ֵ�����൱�ڶ������

					 free(fun_formula);//�Ѹ��ͷŵĿռ䶼�ͷŵ�
					 free(lat2);
					 free(res);
					 free(result);
					 
					 break;
				 }
				 if(mid[i+1]=='+'||mid[i+1]=='-'||mid[i+1]=='*'||mid[i+1]=='/'||mid[i+1]=='^'||mid[i+1]=='\0')//���e������+-*/^ \0��Ϊ�ǳ���e
				 {
					 fresult=2.718281828459;
					 res=(char *)malloc(sizeof(char)*20);
					 sprintf(res,"%.10f",fresult);//�Ѻ���ֵд��res�ַ�����

					 for(r=0;res[r]!='\0';r++)
					 {
						 lat[j++]=res[r];
					 }
					 state=TRUE;//����ֵ�����൱�ڶ������

					 free(res);
					 break;
				 }
				 else
				 {
					 free(sym_stack);
					 lat[j++]='\0';
					 return FALSE;
				 }

			case 'p'://������pi����
				if(state==TRUE&&mid[i-1]!='-')//������ʡ�Գ˺�//�����ǰ���Ƿ��� �ǿ��Ե�
				 {
					 free(sym_stack);
					 lat[j++]='\0';
					 return FALSE;
				 }
				if(mid[i+1]=='i'&&(mid[i+2]=='+'||mid[i+2]=='-'||mid[i+2]=='*'||mid[i+2]=='/'||mid[i+2]=='^'||mid[i+2]=='\0'))//���pi������+-*/^ \0��Ϊ�ǳ���e
				 {
					 fresult=3.1415926535898;
					 res=(char *)malloc(sizeof(char)*20);
					 sprintf(res,"%.10f",fresult);//�Ѻ���ֵд��res�ַ�����

					 for(r=0;res[r]!='\0';r++)
					 {
						 lat[j++]=res[r];
					 }
					 state=TRUE;//����ֵ�����൱�ڶ������
					 i=i+1;//��i���濪ʼɨ��
					 free(res);
					 break;
				 }
				 else
				 {
					 free(sym_stack);
					 lat[j++]='\0';
					 return FALSE;
				 }

			 
			 default:
				 free(sym_stack);
				 lat[j++]='\0';
				 return FALSE;
		}
	}//forѭ������

	if(state==TRUE)
		lat[j++]=' ';
	while(sym_stack->top!=-1)
	{
		c2=top_sym_stack(sym_stack);
		pop_sym_stack(sym_stack);
		if(c2=='(')
		{
			free(sym_stack);
			lat[j++]='\0';
			return FALSE;
		}
		lat[j++]=c2;
	}
	free(sym_stack);
	lat[j++]='\0';
	return TRUE;
}

int calculate(char *lat,double *result)//result�������//����TRUE��ʾ����ɹ���FALSE��ʾʧ��
{
	int i;//��;��forѭ��ɨ���׺���ʽ
	int k=1;//��;������С��ʱ��10��ָ��
	int state=0;//��¼״̬��///////////////state=1��ʾ�ղŶ������������,10��ʾ����С����0��ʾ��������2��ʾ��������20��ʾ��С��
	int inum=0;//��������
	double fnum=0,num;//С������ ����+С��
	
	double num1,num2;//��ջ��ȡ�������������������
	char c;
	PNum_Stack num_stack;//����ջ
	num_stack=create_num_stack(64);//����һ����󳤶�Ϊ64�Ŀ�ջ��һ���������ȫ�㹻�ˣ�

	for(i=0;lat[i]!='\0';i++)//��ʼɨ���׺���ʽ
	{
		c=lat[i];
		switch(c)
		{
		     case '0':case '1':case '2':case '3':case '4':case '5':case '6':case '7':case '8':case '9':case '.':
				 if(c!='.')//��������������
				 {
					 if(state==1)//�������������״̬
					 {
						 inum=inum*10+c-'0';
					 }
					 else if(state==0)//����ղŶ���Ĳ�������С�����-�ţ���ôһ���Ǵ���������״̬���ĵ�һ������
					 {
						 inum=c-'0';
						 state=1;
					 }
					 else if(state==10)//�������С��״̬
					 {
						 fnum=fnum+(double)(c-'0')/pow(10.0,k++);
					 }
					 else if(state==2)//����Ǹ�����״̬
					 {
						 inum=inum*10+c-'0';
					 }
					 else//����Ǹ�С��״̬
					 {
						 fnum=fnum+(double)(c-'0')/pow(10.0,k++);
					 }
					 break;
				 }
				 else//���������С����
				 {
					 if(state==1)//�����������״̬
					 {
						 state=10;//��Ϊ��С��״̬
					 }
					 else if(state==2)//����Ǹ�����״̬
					 {
						 state=20;//��Ϊ��С��״̬
					 }
					 else//�����û�������ͳ�����С���㣬�ǷǷ���
					 {
						 free(num_stack);
						 return FALSE;
					 }
					 break;
				 }

			 case '-':
				 if(lat[i+1]=='0'||lat[i+1]=='1'||lat[i+1]=='2'||lat[i+1]=='3'||lat[i+1]=='4'||lat[i+1]=='5'||lat[i+1]=='6'||lat[i+1]=='7'||lat[i+1]=='8'||lat[i+1]=='9'||lat[i+1]=='-')//���-�ź����������ֻ�-�ţ�˵���Ǹ���
				 {
					 
					 if(state==2)//����Ѿ��Ǹ�����״̬���򸺸����� ��Ϊ������״̬
					 {
						 state=1;
						 break;
					 }

					 state=2;//��Ϊ������״̬
					 break;
				 }
				 
				 else//�����Ǽ��ţ���ӺŴ����ʽ��ͬ
				 {
					 if(state==1)//���������������
				     {
						 push_num_stack(num_stack,(double)(inum));//����������ջ//ǿ������ת��
					     state=0;
						 inum=0;
				     }
				     if(state==10)//�����С������
				     {
						 num=(double)(inum)+fnum;
						 push_num_stack(num_stack,num);
						 state=0;
						 k=1;
					     fnum=0;
						 inum=0;
				     }
					 if(state==2)//����Ǹ���������
					 {
						 push_num_stack(num_stack,-(double)(inum));//����������ջ//ǿ������ת��
						 state=0;
						 inum=0;
				     }
					 if(state==20)//����Ǹ�С������
				     {
						 num=-(double)(inum)-fnum;
					     push_num_stack(num_stack,num);
					     state=0;
					     k=1;
					     fnum=0;
						 inum=0;
					 }
				 //��ջ��ȡ��������num1��num2
					 if(num_stack->top==-1)//��׺���ʽ�Ƿ�
					 {
						 free(num_stack);
					     return FALSE;
				     }
					 num2=top_num_stack(num_stack);
				     pop_num_stack(num_stack);
				     if(num_stack->top==-1)//��׺���ʽ�Ƿ�
				     {
					     free(num_stack);
					     return FALSE;
				     }
					 num1=top_num_stack(num_stack);
				     pop_num_stack(num_stack);

				     if(c=='+')
					     push_num_stack(num_stack,num1+num2);
				     if(c=='-')
					     push_num_stack(num_stack,num1-num2);
				     if(c=='*')
					     push_num_stack(num_stack,num1*num2);
				     if(c=='/')
				     {
					     if(num2!=0)
					     {
						     push_num_stack(num_stack,num1/num2);
					     }
					     else
					     {
						     free(num_stack);
						     return FALSE;
					     }
				     }
				     if(c=='^')
				     {
					     push_num_stack(num_stack,pow(num1,num2));
				     }
				     break;
				 }

				 

			 case ' ':case '\t':case '\n':
				 if(state==1)//���������������
				 {
					 push_num_stack(num_stack,(double)(inum));//����������ջ//ǿ������ת��
					 state=0;//״̬�ı�ΪFALSE
					 inum=0;
				 }
				 if(state==10)//�������С������
				 {
					 num=(double)(inum)+fnum;
					 push_num_stack(num_stack,num);
					 state=0;
					 k=1;//k��ԭΪ1
					 fnum=0;
					 inum=0;
				 }
				 if(state==2)//����Ǹ���������
				 {
					 push_num_stack(num_stack,-(double)(inum));//����������ջ//ǿ������ת��
					 state=0;//״̬�ı�ΪFALSE
					 inum=0;
				 }
				 if(state==20)//����Ǹ�С������
				 {
					 num=-(double)(inum)-fnum;
					 push_num_stack(num_stack,num);
					 state=0;
					 k=1;//k��ԭΪ1
					 fnum=0;
					 inum=0;
				 }
				 break;

			 case '+':case '*':case '/':case '^'://case '-'://-�ŵ�������
				 if(state==1)//���������������
				 {
					 push_num_stack(num_stack,(double)(inum));//����������ջ//ǿ������ת��
					 state=0;
					 inum=0;
				 }
				 if(state==10)//�����С������
				 {
					 num=(double)(inum)+fnum;
					 push_num_stack(num_stack,num);
					 state=0;
					 k=1;
					 fnum=0;
					 inum=0;
				 }
				 if(state==2)//����Ǹ���������
				 {
					 push_num_stack(num_stack,-(double)(inum));//����������ջ//ǿ������ת��
					 state=0;
					 inum=0;
				 }
				 if(state==20)//����Ǹ�С������
				 {
					 num=-(double)(inum)-fnum;
					 push_num_stack(num_stack,num);
					 state=0;
					 k=1;
					 fnum=0;
					 inum=0;
				 }
				 //��ջ��ȡ��������num1��num2
				 if(num_stack->top==-1)//��׺���ʽ�Ƿ�
				 {
					 free(num_stack);
					 return FALSE;
				 }
				 num2=top_num_stack(num_stack);
				 pop_num_stack(num_stack);
				 if(num_stack->top==-1)//��׺���ʽ�Ƿ�
				 {
					 free(num_stack);
					 return FALSE;
				 }
				 num1=top_num_stack(num_stack);
				 pop_num_stack(num_stack);

				 if(c=='+')
					 push_num_stack(num_stack,num1+num2);
				 if(c=='-')
					 push_num_stack(num_stack,num1-num2);
				 if(c=='*')
					 push_num_stack(num_stack,num1*num2);
				 if(c=='/')
				 {
					 if(num2!=0)
					 {
						 push_num_stack(num_stack,num1/num2);
					 }
					 else
					 {
						 free(num_stack);
						 return FALSE;
					 }
				 }
				 if(c=='^')
				 {
					 push_num_stack(num_stack,pow(num1,num2));
				 }
				 break;


			 default:
				 free(num_stack);
				 return FALSE;
		}
	}//forѭ������

	*result=top_num_stack(num_stack);
	pop_num_stack(num_stack);
	if(num_stack->top!=-1)//�����ʱջ���ǿգ�˵���Ƿ�
	{
		free(num_stack);
		return FALSE;
	}
	free(num_stack);
	return TRUE;
}