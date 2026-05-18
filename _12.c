#include <stdio.h>

#define MAX 100

int arr[MAX];
int segTree[4 * MAX];
int n;

// Build Segment Tree
void buildTree(int node, int start, int end) {
    if(start == end) {
        segTree[node] = arr[start];
    }
    else {
        int mid = (start + end) / 2;

        buildTree(2 * node, start, mid);
        buildTree(2 * node + 1, mid + 1, end);

        segTree[node] = segTree[2 * node] + segTree[2 * node + 1];
    }
}

// Update value at index
void updateTree(int node, int start, int end, int idx, int val) {

    if(start == end) {
        arr[idx] = val;
        segTree[node] = val;
    }
    else {
        int mid = (start + end) / 2;

        if(idx <= mid)
            updateTree(2 * node, start, mid, idx, val);
        else
            updateTree(2 * node + 1, mid + 1, end, idx, val);

        segTree[node] = segTree[2 * node] + segTree[2 * node + 1];
    }
}

// Range Sum Query
int rangeQuery(int node, int start, int end, int l, int r) {

    // No overlap
    if(r < start || end < l)
        return 0;

    // Complete overlap
    if(l <= start && end <= r)
        return segTree[node];

    // Partial overlap
    int mid = (start + end) / 2;

    int p1 = rangeQuery(2 * node, start, mid, l, r);
    int p2 = rangeQuery(2 * node + 1, mid + 1, end, l, r);

    return p1 + p2;
}

// Print Segment Tree
void printTree(int size) {
    printf("\nSegment Tree:\n");

    for(int i = 1; i < size; i++) {
        printf("%d ", segTree[i]);
    }

    printf("\n");
}

int main() {

    int i, choice;
    int idx, val, l, r;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter array elements:\n");

    for(i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    // Build Tree
    buildTree(1, 0, n - 1);

    do {

        printf("\n----- Segment Tree Menu -----\n");
        printf("1. Print Segment Tree\n");
        printf("2. Update Value\n");
        printf("3. Range Sum Query\n");
        printf("4. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {

            case 1:
                printTree(2 * n);
                break;

            case 2:
                printf("Enter index and new value: ");
                scanf("%d%d", &idx, &val);

                updateTree(1, 0, n - 1, idx, val);

                printf("Value Updated Successfully\n");
                break;

            case 3:
                printf("Enter range (l r): ");
                scanf("%d%d", &l, &r);

                printf("Sum = %d\n",
                       rangeQuery(1, 0, n - 1, l, r));

                break;

            case 4:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid Choice\n");
        }

    } while(choice != 4);

    return 0;
}