#include <stdio.h>

#define MAX 20

struct Heap {
    int a[MAX];
    int n;
} h;

void initialize();
void reheapup(int i);
void reheapdown(int i);
void insert(int x);
void deletemaxval();
void heapsort();
void display();


void initialize() {
    for(int i = 0; i < MAX; i++) {
        h.a[i] = -999;
    }
    h.n = 0;
}


void reheapup(int i) {
    int temp;
    while(i > 0 && h.a[i] > h.a[(i-1)/2]) {
        temp = h.a[i];
        h.a[i] = h.a[(i-1)/2];
        h.a[(i-1)/2] = temp;
        i = (i-1)/2;   // move to parent
    }
}

void reheapdown(int i) {
    int largest, left, right, temp;

    while(1) {
        left = 2*i + 1;
        right = 2*i + 2;
        largest = i;

        if(left < h.n && h.a[left] > h.a[largest])
            largest = left;

        if(right < h.n && h.a[right] > h.a[largest])
            largest = right;

        if(largest != i) {
            temp = h.a[i];
            h.a[i] = h.a[largest];
            h.a[largest] = temp;
            i = largest;
        }
        else
            break;
    }
}


void insert(int x) {
    h.a[h.n] = x;
    reheapup(h.n);
    h.n = h.n + 1;
}

void deletemaxval() {
    int temp;
    temp = h.a[0];
    h.a[0] = h.a[h.n - 1];
    h.a[h.n - 1] = temp;

    h.n = h.n - 1;
    reheapdown(0);
}

void heapsort() {
    int original_n = h.n;

    for(int i = 0; i < original_n; i++) {
        deletemaxval();
    }

    h.n = original_n;   // restore size for display
}

void display() {
    for(int i = 0; i < h.n; i++) {
        printf("%d ", h.a[i]);
    }
    printf("\n");
}

int main() {
    int n, x;

    initialize();

    printf("Enter number of elements: ");
    scanf("%d", &n);

    for(int i = 0; i < n; i++) {
        printf("Enter element: ");
        scanf("%d", &x);
        insert(x);
    }

    printf("\nHeap before sorting:\n");
    display();

    heapsort();

    printf("\nSorted elements (Ascending):\n");
    display();

    return 0;
}

/*
    INPUT:

    Enter number of elements: 13
    Enter element: 25
    Enter element: 22
    Enter element: 17
    Enter element: 19
    Enter element: 22
    Enter element: 14
    Enter element: 15
    Enter element: 18
    Enter element: 14
    Enter element: 21
    Enter element: 3
    Enter element: 9
    Enter element: 11

    Heap before sorting:
    25 22 17 19 22 14 15 18 14 21 3 9 11

    OUTPUT:
    Sorted elements (Ascending):
    3 9 11 14 14 15 17 18 19 21 22 22 25


    MAX HEAP
                        25
                     /      \
                  /           \
                22              17
               /  \            /  \
             19      22       14  15
            /  \    /   \    /
          18   14  21    3  9
         /
       11
*/