/*
Thanks to Magicalbat for the original code. Please see https://www.youtube.com/watch?v=jgiMagdjA1s and subscribe to https://www.youtube.com/@Magicalbat for more content like this. 

This code is public domain, but if you use it in a project, please credit Magicalbat. Thanks!

In this code, we implement a simple arena allocator. 
An arena allocator is a memory management technique that allows for efficient allocation and deallocation of memory. 
It works by allocating a large block of memory (the arena) and then carving out smaller pieces of it as needed. 
When the arena is no longer needed, the entire block can be deallocated at once, which can be much faster than individually freeing each piece of memory.
*/
#include "arena_allocator.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    char* name;
    int age;
} Person;

void bubble_sort(int* arr, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // Swap arr[j] and arr[j + 1]
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main(void) {
    mem_arena* arena = arena_create(MiB(1));

    if (!arena) {
        fprintf(stderr, "Failed to create arena\n");
        return 1;
    }

    printf("Enter your name: ");
    char name[100];
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0'; // Remove newline character
    char* name_in_arena = PUSH_ARRAY(arena, char, strlen(name) + 1);
    strcpy(name_in_arena, name);

    printf("Enter your age: ");
    int age;
    scanf("%d", &age);
    Person* person = PUSH_STRUCT(arena, Person);
    person->name = name_in_arena;
    person->age = age;

    printf("Hi %s! now we will ask you to enter some integers, and we will calculate the median and average for you.\n", person->name);
    printf("Enter the number of integers to allocate: ");
    
    int count;
    scanf("%d", &count);

    arena_temp temp = arena_temp_begin(arena);
    int* numbers = PUSH_ARRAY(arena, int, count);

    printf("Enter %d integers:\n", count);
    for (int i = 0; i < count; i++) {
        scanf("%d", &numbers[i]);
    }

    bubble_sort(numbers, count);

    double median;
    if (count % 2 == 0) {
        median = (numbers[count / 2 - 1] + numbers[count / 2]) / 2.0;
    } else {
        median = numbers[count / 2];
    }

    double sum = 0;
    for (int i = 0; i < count; i++) {
        sum += numbers[i];
    }
    double average = sum / count;

    arena_temp_end(temp);

    printf("Median: %.2f\n", median);
    printf("Average: %.2f\n", average);

    arena_destroy(arena);
    return 0;
}