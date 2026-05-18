#include <stdio.h>
#include <string.h>

#define MAX 20

// Job structure
struct Job {
    int job_no;
    char job_name[20];
    int priority;
};

// Heap structure
struct Heap {
    struct Job a[MAX];
    int n;
} h;


// Initialize
void initialize() {
    h.n = 0;
}


// Swap function
void swap(struct Job *x, struct Job *y) {
    struct Job temp = *x;
    *x = *y;
    *y = temp;
}


// Reheap Up (Max Heap)
void reheapup(int i) {
    while(i > 0 && h.a[i].priority > h.a[(i-1)/2].priority) {
        swap(&h.a[i], &h.a[(i-1)/2]);
        i = (i-1)/2;
    }
}


// Reheap Down (Max Heap)
void reheapdown(int i) {
    int largest, left, right;

    while(1) {
        left = 2*i + 1;
        right = 2*i + 2;
        largest = i;

        if(left < h.n && h.a[left].priority > h.a[largest].priority)
            largest = left;

        if(right < h.n && h.a[right].priority > h.a[largest].priority)
            largest = right;

        if(largest != i) {
            swap(&h.a[i], &h.a[largest]);
            i = largest;
        }
        else
            break;
    }
}


// Insert Job
void insert() {
    struct Job j;

    printf("Enter Job No: ");
    scanf("%d", &j.job_no);

    printf("Enter Job Name: ");
    scanf("%s", j.job_name);

    printf("Enter Priority: ");
    scanf("%d", &j.priority);

    h.a[h.n] = j;
    reheapup(h.n);
    h.n++;
}


// Delete Max Priority Job
void deletemax() {
    if(h.n == 0) {
        printf("Heap is empty!\n");
        return;
    }

    printf("Deleted Job: %s (Priority: %d)\n", h.a[0].job_name, h.a[0].priority);

    swap(&h.a[0], &h.a[h.n - 1]);
    h.n--;
    reheapdown(0);
}


// Peek (Highest Priority Job)
void peek() {
    if(h.n == 0) {
        printf("Heap is empty!\n");
        return;
    }

    printf("Top Job: %s (Priority: %d)\n", h.a[0].job_name, h.a[0].priority);
}


// Display Heap
void display() {
    printf("\nCurrent Jobs in Heap:\n");
    for(int i = 0; i < h.n; i++) {
        printf("JobNo:%d Name:%s Priority:%d\n",
               h.a[i].job_no, h.a[i].job_name, h.a[i].priority);
    }
}


// Main
int main() {
    int choice;

    initialize();

    while(1) {
        printf("\n1.Insert Job\n2.Delete Max Job\n3.Peek\n4.Display\n5.Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                insert();
                break;

            case 2:
                deletemax();
                break;

            case 3:
                peek();
                break;

            case 4:
                display();
                break;

            case 5:
                return 0;
        }
    }
}