// Area

#include <stdio.h>
#include <stdlib.h>

// Problem definition (Data set 0) 
// see end of file for more problem definitions
// also see https://people.sc.fsu.edu/~jburkardt/datasets/knapsack_01/knapsack_01.html
/*
#define N 5
int capacity = 26;
int weightArr[N] =  { 12,
  7,
 11,
  8,
  9};
int profitArr[N] =  {   24,
  13 ,
  23,
  15,
  16};
// end problem definition
*/

#define N 24
int capacity = 6404180;
int weightArr[N] = {382745,
					799601,
					909247,
					729069,
					467902,
					44328,
					34610,
					698150,
					823460,
					903959,
					853665,
					551830,
					610856,
					670702,
					488960,
					951111,
					323046,
					446298,
					931161,
					31385,
					496951,
					264724,
					224916,
					169684};
int profitArr[N] = {825594,
					1677009,
					1676628,
					1523970,
					943972,
					97426,
					69666,
					1296457,
					1679693,
					1902996,
					1844992,
					1049289,
					1252836,
					1319836,
					953277,
					2067538,
					675367,
					853655,
					1826027,
					65731,
					901489,
					577243,
					466257,
					369261};

int maxFuture[N+1];
int choiceArr[N];   // binary vector that represents the current choice we are examining
double pwRatio[N];
int bestChoice[N];  // holds the best solution we have found so far
int bestProfit;   // the best solution's corresponding profit
int bestWeight;   // "    " weight

int numCalls; // keep track of calls


void copyChoice()
{
	int i;

	for (i = 0; i < N; i++)
	{
		bestChoice[i] = choiceArr[i];
	}
}

double getUPB(int currWeight, int position) {

	double futureProfit = 0;

	while (currWeight + weightArr[position] < capacity && position < N) {

		futureProfit += profitArr[position];
		currWeight += weightArr[position];
		position++;
	}
	if (position < N) {
		futureProfit += (double)(capacity - currWeight) / (double)weightArr[position] *
		(double)profitArr[position];
	}
	return futureProfit;
}

int sortByPWR() {

	for (int i = 0; i < N; i++) 
		pwRatio[i] = (double)profitArr[i] / (double)weightArr[i];

	int i, j, k;
	for (i = 0; i < N-1; i++) {
		k = i;
		for (j = i + 1; j < N; j++) {
			if (pwRatio[j] > pwRatio[k]) {
				k = j;
			}
		}
		if (k > i) {
			double temp = pwRatio[i];
			pwRatio[i] = pwRatio[k];
			pwRatio[k] = temp;

			int temp2 = profitArr[i];
			profitArr[i] = profitArr[k];
			profitArr[k] = temp2;

			temp2 = weightArr[i];
			weightArr[i] = weightArr[k];
			weightArr[k] = temp2;
		}
	}
}

int loadFutureProfits() {

	for (int i = N-1; i >= 0; i--) {
		maxFuture[i] = maxFuture[i+1] + profitArr[i];
	}

}

void genProfits(int position, int currWeight, int currProfit)
{
	numCalls++;

	if (position == N)
	{

		if (currProfit > bestProfit)
		{
			bestProfit = currProfit;
			bestWeight = currWeight;
			copyChoice();
		}
	}
	else
	{

		// Only take this item if it doesn't overweight knapsack
		if (currWeight + weightArr[position] <= capacity) {

			// Do take the item
			choiceArr[position] = 1;
			genProfits(position + 1, currWeight + weightArr[position], currProfit + profitArr[position]);
		}
		

		//Do not take the item
		if (currProfit + getUPB(currWeight, position + 1) > bestProfit) {
			choiceArr[position] = 0;
			genProfits(position + 1, currWeight, currProfit);
		}
		
	}
}


int main()
{
	int i;
	sortByPWR();
	loadFutureProfits();
	genProfits(0, 0, 0);

	printf("Optimal solution is (choice array):\n");
	for(i = 0; i < N; i++)
	{
		printf("%d \n", bestChoice[i]);
	}
	printf("****************\n");
	printf("Solution weight is %d:\n", bestWeight);
	printf("Solution profit is %d:\n", bestProfit);
	printf("****************\n");
	printf("Recursive calss: %d\n", numCalls);
	return 0;
}


/* sample data sets

// data set 1


#define N 10
int capacity = 165;
int weightArr[N] =  {23,
                     31,
                     29,
                     44,
                     53,
                     38,
                     63,
                     85,
                     89,
                     82
                    };
int profitArr[N] =  {92,
                     57,
                     49,
                     68,
                     60,
                     43,
                     67,
                     84,
                     87,
                     72
                    };


// data set 2

#define N 15
int capacity = 750;
int weightArr[N] =  {70,
 73,
 77,
 80,
 82,
 87,
 90,
 94,
 98,
106,
110,
113,
115,
118,
120};
int profitArr[N] =  {135,
139,
149,
150,
156,
163,
173,
184,
192,
201,
210,
214,
221,
229,
240};

// data set 3



#define N 24
int capacity = 6404180;
int weightArr[N] =  {382745,
799601,
909247,
729069,
467902,
 44328,
 34610,
698150,
823460,
903959,
853665,
551830,
610856,
670702,
488960,
951111,
323046,
446298,
931161,
 31385,
496951,
264724,
224916,
169684};
int profitArr[N] =  { 825594,
1677009,
1676628,
1523970,
 943972,
  97426,
  69666,
1296457,
1679693,
1902996,
1844992,
1049289,
1252836,
1319836,
 953277,
2067538,
 675367,
 853655,
1826027,
  65731,
 901489,
 577243,
 466257,
 369261};











*/












