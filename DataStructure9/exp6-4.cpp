#include <stdio.h>
#include <stdlib.h>

typedef struct {
	int a;
	int aj;
} grp;

typedef struct {
	grp data[10];
	int top;
} pointStack;

void push(pointStack* ps, grp a) {
	ps->data[++ps->top] = a;
 }

grp pop(pointStack* ps) {
	return ps->data[ps->top--];
}

bool isEmpty(pointStack* ps) {
	if (ps->top == -1) {
		return true;
	}
	else return false;
}

void emptify(pointStack* ps) {
	if (ps->top != -1) {
		pop(ps);
	}
	return;
}

void saddlePoint(int** A, int row, int col) {
	pointStack ps;
	ps.top = -1;

	for (int i = 0; i < row; i++) {

		int p = A[i][0];
		int pj = 0;
		grp groupa = { p, pj };
		push(&ps, groupa);
		for (int j = 1; j < col; j++) {
			if (A[i][j] < p) {
				p = A[i][j];
				pj = j;
				emptify(&ps);
				groupa = { p, pj };
 				push(&ps, groupa);
				
			}
			if (A[i][j] == p) {
				groupa = { A[i][j], j };
				push(&ps, groupa);
				
			}
		}

		while (!isEmpty(&ps)) {
			grp groupb = pop(&ps);
			int k;
			for (k = 0; k < row; k++) {
				if (A[k][groupb.aj] > groupb.a) {
					break;
				}
			}
			if (k == row) printf("(%d, %d): %d\n", i, groupb.aj, groupb.a);
		}
	}


		
}

void printm(int** A, int row, int col) {
	for (int i = 0; i < row; i++) {
		for (int j = 0; j < col; j++) {
			printf("%d\t", A[i][j]);
		}
		printf("\n");
	}
	printf("\n");
	return;
}

int main(void) {
	int n = 4;
	int m = 5;
	int** A = (int**)malloc(n * sizeof(int*));
	if (!A) {
		printf("memory allocation failed\n");
	}

	for (int i = 0; i < n; i++) {
		A[i] = (int*)malloc(m * sizeof(int));
		for (int j = 0; j < m; j++) {
            A[i][j] = i * m + j + 1; // ³õÊ¼»¯Öµ
        }
	}

	A[3][0] = 1;
	A[2][4] = 11;
	A[3][4] = 10;

	printf("A:\n");
	printm(A, n, m);
	printf("saddle points:\n");
	saddlePoint(A, n, m);
	return 0;
}