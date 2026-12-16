#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int main() {
	int n = 5;

	// выделяю память под массив и получаем указатель на начало массива 
	double* arr = (double*)calloc(n, sizeof(double));
	if (arr == NULL) {
		return -1; 
	}

	// заполняю его числами типа double 
	for (int i = 0; i < n; i++) {
		arr[i] = (i + 1) * 0.5;
	}

	printf("начало массива: %p\n\n", (void*)arr);
	for (int i = 0; i < n; i++) {
		long dst = (char*)&arr[i] - (char*)arr;

		printf("элемент %d: %.2f, адрес: %p (%d), смещение: %ld\n", i, arr[i], (void*)&arr[i], (uint *)&arr[i], dst);
	}

	// очищаю память 
	free(arr);
	return 0;
}