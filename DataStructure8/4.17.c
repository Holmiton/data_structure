#include <stdio.h>
#include <stdlib.h>

//0 is (i, j) down to (i - 1, j), 1 is (i, j) right to  (i, j - 1)
void robotgo(int m, int n) {

	if (m == 1 && n == 1) {
		printf("(%d, %d) \n", m, n);
	}
	else {
		
		if (m - 1 > 0) {
			printf("(%d, %d) -> ", m, n);
			robotgo(m - 1, n);
		}
		if (n - 1 > 0) {
			printf("(%d, %d) -> ", m, n);
			robotgo(m, n - 1);
		}
		
	}
}

int main(void) {
	robotgo(2, 5);
	return 0;
}