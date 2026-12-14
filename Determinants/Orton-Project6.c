// Area

#include <stdio.h>

#define n 4

double A[n][n] =
{	{1,2,4,5},
	{3,5,2,1},
	{7,8,9,2},
	{2,4,5,6}
};

/*
double A[3][3] =
{	{0,2,1},
	{1,3,4},
	{2,1,5}
};
*/
/*
double C[3][3] =
	{{0, 1, 2},
	 {0, 0, 1},
	 {1, 2, 3}};
*/
/*
double A[3][3] =
	{{1, 2, 3},
	 {2, 4, 6},
	 {3, 6, 9}};
*/

double det()
{
	int num_swaps = 0;
	double determinant = 1;

	for (int pivot = 0; pivot < n - 1; pivot++) {

		if (A[pivot][pivot] == 0.0) {

			// Handling row swaps. I'll update num_swaps as needed and use
			// the modulus operator below to determine if the sign needs changed.
			int swap_row_index = -1;

			// I need to look below for a non-zero entry
			for (int i = pivot + 1; i < n; i++) {
				if (A[i][pivot] != 0.0) {
					swap_row_index = i;
					break;
				}
			}
			// Didn't find a suitable row to swap with.
			if (swap_row_index == -1) {
				return 0.0;
			}
			// If we've reached here, there's a good row to swap with.
			for (int j = 0; j < n; j++) {
				double temp = A[pivot][j];
				A[pivot][j] = A[swap_row_index][j];
				A[swap_row_index][j] = temp;
			}
			num_swaps++;
			
		}

		for (int i = pivot + 1; i < n; i++) {

			double factor = A[i][pivot] / A[pivot][pivot];

			for (int j = pivot; j < n; j++) {

				A[i][j] = A[i][j] - factor * A[pivot][j];

			}
		}
	}

	for (int i = 0; i < n; i++) {
		determinant *= A[i][i];

	}

	if (num_swaps % 2 != 0) {
		determinant = -determinant;
	}
	
	return determinant;
}

int main()
{
	printf("%f \n", det());


	return 0;
}
