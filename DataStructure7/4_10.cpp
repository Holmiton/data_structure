#include <stdio.h>
#include <stdlib.h>
#define Maxsize 100
#define N 4

int mg[N + 2][N + 2] = {
		{-1, -1, -1, -1, -1, -1},
		{-1, 0, 0, 0, -1, -1},
		{-1, 0, -1, 0, 0, -1},
		{-1, 0, 0, 0, -1, -1},
		{-1, -1, 0, 0, 0, -1,},
		{-1, -1, -1, -1, -1, -1}
};

typedef struct Box {
	int i;
	int j;
	int di;
} Box;

typedef struct {
	Box data[Maxsize];
	int top;
} stack;

void push(stack* s, Box b) {
	s->top++;
	s->data[s->top] = b;
}

Box pop(stack* s) {
	return s->data[s->top--];
}

Box next(stack* s) {
	int i = s->data[s->top].i;
	int j = s->data[s->top].j;
	int di = s->data[s->top].di;
	Box res = { 0, 0, 0 };
	switch (di) {
	case 0:
		res.i = i - 1;
		res.j = j;
		res.di = (++di) % 4;
		break;
	case 1:
		res.i = i;
		res.j = j + 1;
		res.di = (++di) % 4;
		break;
	case 2:
		res.i = i + 1;
		res.j = j;
		res.di = (++di) % 4;
		break;
	case 3:
		res.i = i;
		res.j = j - 1;
		res.di = (++di) % 4;
		break;
	}
	return res;
}

int canMove(Box* nextbox) {
	if (mg[nextbox->i][nextbox->j] == -1 || mg[nextbox->i][nextbox->j] == 1) {
		return 0;
	}
	else if (!mg[nextbox->i][nextbox->j]) {
		return 1;
	}
}

int direction(stack* s) {//if do have workable direction, reuturn di, if not, return -1
	for (int i = 0; i < 4; i++) {
		if (canMove(&(s->data[s->top]))) {
			return s->data[s->top].di;
		}
		else {
			s->data[s->top].di = (s->data[s->top].di + 1) % 4;
		}
	}
	return -1;
}

stack* Move(stack* s) {
	s->top = 0;
	s->data[s->top].i = 1;
	s->data[s->top].j = 1;

	if (direction(s) != -1) {
		Box nextbox = next(s);
		push(s, nextbox);
		mg[nextbox.i][nextbox.j] = 1;
		if (nextbox.j == N && nextbox.i == N) {
			return s;
		}
	}
	else {
		//can't move, step back
		while (direction(s) == -1) {
			pop(s);
		}
		Move(s);
	}
}

void printstack(stack* s) {
	for (int i = s->top; i > -1; i--) {
		printf("%d, %d\n", s->data[s->top].i, s->data[s->top].j);
		s->top--;
	}
}

int main(void) {
	stack* s = (stack*)malloc(1 * sizeof(stack));
	s = Move(s);
	printstack(s);
	free(s);

}