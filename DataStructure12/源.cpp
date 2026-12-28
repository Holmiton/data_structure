#include <stdio.h>
#include <stdlib.h>
#define EMPTYKEY -1
#define p 13

typedef struct {
	int* data;
	int size;
} hashTable;

void InitHT(hashTable* ht, int size) {
	ht->data = (int*)malloc(size * sizeof(int));
	ht->size = size;
	for (int i = 0; i < size; i++) {
		ht->data[i] = -1;
	}
	return;
}

void InsertHT(hashTable* ht, int k) {
	int h = k % p;
	int i = h;			// judge if return to the original position
	int counter = 0;	// detect times
	while (ht->data[i] != EMPTYKEY) {
		i = (i + 1) % p;
		if (i == h) {
			printf("full!\n");
			return;
		}
	}
	ht->data[i] = k;
	return;
}

void printHT(hashTable* ht) {
	for (int i = 0; i < ht->size; i++) {
		printf("%d ", ht->data[i]);
	}
	printf("\n");
}

int hash(int k) {
	return k % p;
}

int search(hashTable* ht, int k) {
	int i = hash(k);
	while (ht->data[i] != k) {
		i = (i + 1) % p;
		if (i == hash(k)) {
			printf("no result!\n");
			return -1;
		}
	}
	return i;
}

void deleteHT(hashTable* ht, int k) {
	int i;
	do {
		i = search(ht, k);
		if (i != -1) {
			ht->data[i] = -1;
		}
	} while (i != -1);
	
	return;
}

//zip
typedef struct hashNode{
	int data;
	struct hashNode* next;
} hashNode;

//hashNode hashChain[13];
void InitHC(hashNode* hashChain) {
	for (int i = 0; i < p; i++) {
		hashChain[i].data = -1;//-1 is EMPTY
		hashChain[i].next = NULL;
	}

}

void InsertHC(hashNode* hc, int k) {
	int i = hash(k);
	hashNode* pr = hc;
	if (pr[i].data = -1) {
		pr[i].data = k;
		return;
	}
	else {
		while (pr->next != NULL) {
			pr = pr->next;
		}
		hashNode* newNode = (hashNode*)malloc(1 * sizeof(hashNode));
		pr->next = newNode;
		newNode->data = k;
		newNode->next = NULL;
	}
}

void printHC(hashNode* hc) {
	for (int i = 0; i < p; i++) {
		hashNode* pr = &hc[i];
		while (pr) {//pr != NULL
			printf("%d ", pr->data);
			pr = pr->next;
		}
		printf("\n");
	}
	printf("\n");
	return;
}

//hashNode hc[13];
void cleanHC(hashNode* hc) {
	for (int i = 0; i < p; i++) {
		hashNode* pr = &hc[i];
		do {
			free(pr);
			pr = pr->next;
		} while (pr);
	}
}

//return comparsion times
int searchHC(hashNode* hc, int k) {
	int ctr = 0;
	if (hc[hash(k)].data == -1) {
		printf("no result\n");
		return -1;
	}
	else {
		hashNode* pr = &hc[hash(k)];
		while (pr && pr->data != k) {
			ctr++;
			pr = pr->next;
		}
		if (!pr) {
			printf("no result!\n");
			return -1;
		}
		else if (pr->data == k) {
			ctr++;
			return ctr;
		}
	}
}

void deleteHC(hashNode* hc, int k) {
	int t = searchHC(hc, k);
	hashNode* pr = &hc[hash(k)];
	if (t == -1) {
		printf("no data to delete!\n");
		return;
	}
	else {
		if (t == 1) {
			hc[hash(k)].data = -1;
		}
		else {
			for (int i = 0; i < t - 2; i++) {//step t-2, to t - 1(pre of t)
				pr = pr->next;
			}
			hashNode* fpr = pr->next;
			pr->next = fpr->next;
			free(fpr);
		}
	}
}

int main(void) {
	hashTable ht;
	InitHT(&ht, p);
	int key[11] = { 16, 74, 60, 43, 54, 90, 46, 31, 29, 88, 77 };
	for (int i = 0; i < 11; i++) {
		InsertHT(&ht, key[i]);
	}
	printHT(&ht);
	int index = search(&ht, 29);
	printf("%d: %d\n", index, ht.data[index]);

	deleteHT(&ht, 77);
	printHT(&ht);
	InsertHT(&ht, 77);
	printHT(&ht);


	//zip
	hashNode hc[13];
	InitHC(hc);
	for (int i = 0; i < 11; i++) {
		InsertHC(hc, key[i]);
	}
	printHC(hc);
	int ctr = searchHC(hc, 29);
	hashNode* pr = &hc[hash(29)];
	if (ctr == -1) {
		printf("no such number!\n");
	}
	else {
		for (int i = 0; i < ctr - 1; i++) {
			pr = pr->next;
		}
		printf("hash is %d, search %d times: %d\n", hash(29), ctr, pr->data);
	}

	deleteHC(hc, 77);
	printHC(hc);
	InsertHC(hc, 77);
	printHC(hc);
	
	cleanHC(hc);
	return 0;
}