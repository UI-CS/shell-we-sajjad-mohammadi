#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Global array pointer (so all threads can access it)
int *arr;

// The struct to pass arguments to threads
typedef struct {
    int low;
    int high;
} Args;

// Helper to swap two numbers
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// This sort the array, small numbers are on the left, big on the right
int partition(int low, int high) {
    int pivot = arr[high]; 
    int i = (low - 1);

    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}


void *quicksort_thread(void *input) {
    Args *args = (Args *)input;
    int low = args->low;
    int high = args->high;

    if (low >= high) return NULL;

    int pi = partition(low, high);

    Args left_args; 
    left_args.low = low;
    left_args.high = pi - 1;

    Args right_args;
    right_args.low = pi + 1;
    right_args.high = high;
    
    pthread_t t1, t2;

    pthread_create(&t1, NULL, quicksort_thread, &left_args);
    pthread_create(&t2, NULL, quicksort_thread, &right_args);
    
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    return NULL;
}

int main(int argc, char *argv[]) {

    if (argc < 2) {
        printf("Usage: ./quick_sort 10 5 2 9 8\n");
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

    Args root_args;
    root_args.low = 0;
    root_args.high = count - 1;

    pthread_t root_thread;
    pthread_create(&root_thread, NULL, quicksort_thread, &root_args);
    pthread_join(root_thread, NULL);

    printf("Sorted: ");
    for (int i = 0; i < count; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    free(arr);
    return 0;
}