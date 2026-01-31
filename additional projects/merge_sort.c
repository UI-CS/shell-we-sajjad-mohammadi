#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Global array pointer (so all threads can access it)
int *arr;

// The struct to pass arguments to threads
typedef struct {
    int left;
    int right;
} Args;

void merge(int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    // Create temp arrays
    int *L = malloc(n1 * sizeof(int));
    int *R = malloc(n2 * sizeof(int));

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) arr[k++] = L[i++];
        else              arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    free(L);
    free(R);
}

// 2. The Thread Function
void *merge_sort_thread(void *input) {
    Args *args = (Args *)input;
    int left = args->left;
    int right = args->right;

    if (left >= right) return NULL;

    int mid = left + (right - left) / 2;

    Args left_args = {left, mid};
    Args right_args = {mid + 1, right};

    pthread_t t1, t2;

    pthread_create(&t1, NULL, merge_sort_thread, &left_args);
    pthread_create(&t2, NULL, merge_sort_thread, &right_args);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    merge(left, mid, right);
    return NULL;
}

int main(int argc, char *argv[]) {

    if (argc < 2) {
        printf("Usage: ./merge_sort 5 3 1 9 20\n");
        return 1;
    }

    // Determine how many numbers the user typed
    // argc includes the program name, so we subtract 1
    int count = argc - 1;

    // Allocate memory for the array based on input size
    arr = malloc(count * sizeof(int));

    // Convert input strings to integers
    // We start loop at i=0 for array, but use argv[i+1]
    // because argv[0] is the program name.
    for (int i = 0; i < count; i++) {
        arr[i] = atoi(argv[i + 1]);
    }

    printf("Input:  ");
    for (int i = 0; i < count; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    Args full_args;
    full_args.left = 0;
    full_args.right = count - 1;

    pthread_t root_thread;
    pthread_create(&root_thread, NULL, merge_sort_thread, &full_args);
    pthread_join(root_thread, NULL);

    printf("Sorted: ");
    for (int i = 0; i < count; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    free(arr);
    return 0;
}