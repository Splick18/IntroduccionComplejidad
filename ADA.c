#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// ---------- ORDENAMIENTO ----------
void bubbleSort(int arr[], int n) {
    for(int i=0; i<n-1; i++) {
        for(int j=0; j<n-i-1; j++) {
            if(arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

void merge(int arr[], int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;
    int *L = (int*) malloc(n1 * sizeof(int));
    int *R = (int*) malloc(n2 * sizeof(int));
    for(int i=0; i<n1; i++) L[i] = arr[l+i];
    for(int j=0; j<n2; j++) R[j] = arr[m+1+j];
    int i=0, j=0, k=l;
    while(i<n1 && j<n2) {
        if(L[i] <= R[j]) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }
    while(i<n1) arr[k++] = L[i++];
    while(j<n2) arr[k++] = R[j++];
    free(L); free(R);
}

void mergeSort(int arr[], int l, int r) {
    if(l < r) {
        int m = l + (r-l)/2;
        mergeSort(arr, l, m);
        mergeSort(arr, m+1, r);
        merge(arr, l, m, r);
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    for(int j=low; j<high; j++) {
        if(arr[j] < pivot) {
            i++;
            int temp = arr[i]; arr[i] = arr[j]; arr[j] = temp;
        }
    }
    int temp = arr[i+1]; arr[i+1] = arr[high]; arr[high] = temp;
    return (i+1);
}

void quickSort(int arr[], int low, int high) {
    if(low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi-1);
        quickSort(arr, pi+1, high);
    }
}

// ---------- BÚSQUEDA ----------
int linearSearch(int arr[], int n, int x) {
    for(int i=0; i<n; i++) {
        if(arr[i] == x) return i;
    }
    return -1;
}

int binarySearch(int arr[], int l, int r, int x) {
    while(l <= r) {
        int m = l + (r-l)/2;
        if(arr[m] == x) return m;
        if(arr[m] < x) l = m+1;
        else r = m-1;
    }
    return -1;
}

// Hashing simple con módulo
int hashSearch(int arr[], int n, int x) {
    int tableSize = n*2; // tabla más grande para reducir colisiones
    int *hashTable = (int*) malloc(tableSize * sizeof(int));
    for(int i=0; i<tableSize; i++) hashTable[i] = -1;
    for(int i=0; i<n; i++) {
        int idx = arr[i] % tableSize;
        while(hashTable[idx] != -1) idx = (idx+1) % tableSize;
        hashTable[idx] = arr[i];
    }
    int idx = x % tableSize;
    int found = -1;
    while(hashTable[idx] != -1) {
        if(hashTable[idx] == x) { found = idx; break; }
        idx = (idx+1) % tableSize;
    }
    free(hashTable);
    return found;
}

// ---------- MAIN ----------
int main() {
    int sizes[] = {10, 100, 1000, 10000, 100000};
    int numSizes = sizeof(sizes)/sizeof(sizes[0]);

    srand(time(NULL));

    for(int s=0; s<numSizes; s++) {
        int n = sizes[s];
        int *arr = (int*) malloc(n * sizeof(int));
        for(int i=0; i<n; i++) arr[i] = rand() % (n*10);

        printf("\n===== Arreglo de %d elementos =====\n", n);
        printf("Memoria usada: %lu bytes\n", n * sizeof(int));

        // Bubble Sort
        int *copy1 = (int*) malloc(n * sizeof(int));
        for(int i=0; i<n; i++) copy1[i] = arr[i];
        clock_t start = clock();
        bubbleSort(copy1, n);
        clock_t end = clock();
        printf("BubbleSort: %.5f seg\n", (double)(end-start)/CLOCKS_PER_SEC);
        free(copy1);

        // Merge Sort
        int *copy2 = (int*) malloc(n * sizeof(int));
        for(int i=0; i<n; i++) copy2[i] = arr[i];
        start = clock();
        mergeSort(copy2, 0, n-1);
        end = clock();
        printf("MergeSort: %.5f seg\n", (double)(end-start)/CLOCKS_PER_SEC);
        free(copy2);

        // Quick Sort
        int *copy3 = (int*) malloc(n * sizeof(int));
        for(int i=0; i<n; i++) copy3[i] = arr[i];
        start = clock();
        quickSort(copy3, 0, n-1);
        end = clock();
        printf("QuickSort: %.5f seg\n", (double)(end-start)/CLOCKS_PER_SEC);

        // Búsquedas
        int target = arr[rand()%n];
        start = clock();
        int pos1 = linearSearch(copy3, n, target);
        end = clock();
        printf("LinearSearch: %.5f seg\n", (double)(end-start)/CLOCKS_PER_SEC);

        start = clock();
        int pos2 = binarySearch(copy3, 0, n-1, target);
        end = clock();
        printf("BinarySearch: %.5f seg\n", (double)(end-start)/CLOCKS_PER_SEC);

        start = clock();
        int pos3 = hashSearch(copy3, n, target);
        end = clock();
        printf("HashSearch: %.5f seg\n", (double)(end-start)/CLOCKS_PER_SEC);

        free(copy3);
        free(arr);
    }
    return 0;
}