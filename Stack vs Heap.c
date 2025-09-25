/*
    Memory Management in C: Stack vs Heap (5 Problems)
    Author: Your Name
    Description:
    This file demonstrates common memory management concepts
    with code examples: 
    1. Dangling Pointer Trap
    2. Memory Leak Detector
    3. Stack Overflow Simulation
    4. Dynamic 2D Array on Heap
    5. Struct Padding and Alignment

*/

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

/* =========================================================
   1. Dangling Pointer Trap
   ========================================================= */
void dangling_pointer_demo() {
    printf("\n--- 1. Dangling Pointer Trap ---\n");

    int *ptr = (int *)malloc(sizeof(int));
    *ptr = 42;
    printf("Before free: %d\n", *ptr);

    free(ptr); // memory released

    // Dangling pointer usage (undefined behavior!)
    printf("After free (dangling): %d (undefined behavior)\n", *ptr);

    // Fix: Set pointer to NULL after free
    ptr = NULL;
    if (ptr == NULL) {
        printf("Pointer set to NULL after free. Safe now.\n");
    }
}

/* =========================================================
   2. Memory Leak Detector
   ========================================================= */
void memory_leak_demo() {
    printf("\n--- 2. Memory Leak Demo ---\n");

    int *arr = (int *)malloc(100 * sizeof(int));
    for (int i = 0; i < 100; i++) arr[i] = i;

    printf("Allocated memory for 100 integers but forgot to free it!\n");
    printf("Run with valgrind to detect leak: valgrind --leak-check=full ./a.out\n");

    // To fix the leak:
    // free(arr);
}

/* =========================================================
   3. Stack Overflow Simulation
   ========================================================= */
void recurse(int n) {
    printf("Recursion depth: %d\n", n);
    recurse(n + 1); // no base case -> infinite recursion
}

void stack_overflow_demo() {
    printf("\n--- 3. Stack Overflow Demo ---\n");
    printf("Warning: This will crash the program with segmentation fault.\n");
    // to run:
    // recurse(1);
}

/* =========================================================
   4. Dynamic 2D Array on Heap
   ========================================================= */
void dynamic_2d_array_demo() {
    printf("\n--- 4. Dynamic 2D Array on Heap ---\n");

    int rows = 3, cols = 4;
    int **matrix = (int **)malloc(rows * sizeof(int *));
    for (int i = 0; i < rows; i++) {
        matrix[i] = (int *)malloc(cols * sizeof(int));
    }

    // Fill values
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix[i][j] = i + j;
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }

    // Free memory
    for (int i = 0; i < rows; i++) free(matrix[i]);
    free(matrix);
}

/* =========================================================
   5. Struct Padding and Alignment
   ========================================================= */
struct Example {
    char a;     // 1 byte
    int b;      // 4 bytes (aligned -> padding before)
    double c;   // 8 bytes
};

void struct_padding_demo() {
    printf("\n--- 5. Struct Padding and Alignment ---\n");

    printf("Size of struct: %zu\n", sizeof(struct Example));
    printf("Offset of a: %zu\n", offsetof(struct Example, a));
    printf("Offset of b: %zu\n", offsetof(struct Example, b));
    printf("Offset of c: %zu\n", offsetof(struct Example, c));
}

/* =========================================================
   Main Function
   ========================================================= */
int main() {
    dangling_pointer_demo();
    memory_leak_demo();
    stack_overflow_demo();
    dynamic_2d_array_demo();
    struct_padding_demo();

    return 0;
}
