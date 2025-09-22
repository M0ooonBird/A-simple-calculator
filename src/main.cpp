#include"head.h"

int main()
{
	char *middle_formula;// 定义中缀
	char *latter_formula;// 定义后缀
	double *result;// 存计算结果的指针

	latter_formula=(char *)malloc(sizeof(char)*128);//后缀开辟空间
	result=(double *)malloc(sizeof(double));

	middle_formula=(char *)malloc(sizeof(char)*4);
	middle_formula[0]='w';
	middle_formula[1]='\0';
	
	printf("Welcome to use the Calculator. By WZp @2015.5.2   VERSION 3.5\n\n");
	printf("Function supported:    + - * / ^ sin() cos() tan() ln() lg() exp()\n");
	printf("Mathematical constant: e pi\n");
	printf("Example:               3*sin(e^0.5-pi)/ln(5)\n\n");
	printf("Please enter the formula. ");
	printf("Enter \"end\" to exit the program.\n");

	do
	{
		free(middle_formula);
		middle_formula = scanf_mid_formula();//输入中缀表达式

		if(strcmp(middle_formula,"end")!=0)
		{
			if (transfer_mid_to_lat(middle_formula, latter_formula) != FALSE)
			{
				//printf("The latter formula is:\n");
				//printf("%s\n",latter_formula);
				if (calculate(latter_formula, result) != FALSE)
				{
					printf("\nAns=\n");
					printf("%.10f\n\n", *result);
				}
				else
				{
					printf("Calculate error!\n");
				}
			}
			else
			{
				printf("Error!\n");
			}
		}
	}while(strcmp(middle_formula,"end")!=0);

	free(result);
	free(middle_formula);
	free(latter_formula);

	return 0;
}