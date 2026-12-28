#include <stdio.h>
#include <stdlib.h>
#define row 4
#define column 4
#define Maxsize 6

typedef struct {
	int i;
	int j;
	int d;
}trint;

int getElet(trint* A, int i, int j) {
	for (int k = 0; k < Maxsize; k++) {
		if (A[k].i == i && A[k].j == j) {
			return A[k].d;
		}
	}
	return 0;
}


void printtrint(trint* A) {
	for (int k = 0; k < Maxsize; k++) {
		printf("(%d, %d, %d) ", A[k].i, A[k].j, A[k].d);
	}
	printf("\n\n");
}

void printtrint_(trint* A) {
	int a[row][column] = { 0 };
	for (int k = 0; k < Maxsize; k++) {
		if (A[k].i && A[k].j) {
			a[A[k].i - 1][A[k].j - 1] = A[k].d;
		}
	}
	for (int i = 0; i < row; i++) {
		for (int j = 0; j < column; j++) {
			printf("%d ", a[i][j]);
		}
		printf("\n");
	}
	printf("\n");
	return;
}

trint* reverse(trint* A) {
	for (int k = 0; k < Maxsize; k++) {
		if (A[k].i && A[k].j) {
			int temp = A[k].i;
			A[k].i = A[k].j;
			A[k].j = temp;
		}
	}
	return A;
}

trint* trintPlus(trint* A, trint* B) {
	for (int k = 0; k < 6; k++) {
		A[k].d += getElet(B, A[k].i, A[k].j);
	}
	return A;
}

trint* trintmul(trint* A, trint* B) {
	trint* res = (trint*)malloc(Maxsize * sizeof(trint));
	int ir = 0;

	for (int i = 1; i < row + 1; i++) {
		for (int j = 1; j < column + 1; j++) {
			int temp = 0;
			for (int l = 1; l < row + 1; l++) {
				temp += getElet(A, i, l) * getElet(B, l, j);
			}
			if (temp) {
				res[ir++] = { i, j, temp };
			}
		}
		
	}
	return res;
}

int main1(void) {
	trint A[Maxsize] = {
		{1, 1, 1},
		{1, 3, 3},
		{2, 2, 1},
		{3, 3, 1},
		{4, 3, 1},
		{4, 4, 1}
	};
	trint B[Maxsize] = {
		{1, 1, 3},
		{2, 2, 4},
		{3, 3, 1},
		{4, 4, 2}
	};

	printf("A:\n");
	printtrint(A);
	printf("B:\n");
	printtrint(B);
	printf("AT:\n");
	printtrint(reverse(A));

	reverse(A);
	printf("A * B\n");
	printtrint(trintmul(A, B));

	printf("A + B:\n");
	printtrint(trintPlus(A, B));
	//free(trintPlus(A, B))
	//free(trintmul(A, B))
	return 0;
	
}