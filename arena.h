#ifndef ARENA_H
#define ARENA_H

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef i8 b8;
typedef i32 b32;

/*  Memory size macros 
    You can use these macros to easily specify memory sizes in your code. 
    For example, KiB(4) would represent 4 kilobytes (4096 bytes), MiB(2) would represent 2 megabytes (2097152 bytes), and GiB(1) would represent 1 gigabyte (1073741824 bytes). 
    These macros can help improve the readability of your code when working with memory sizes.
*/
#define KiB(n) ((u64)(n) << 10)
#define MiB(n) ((u64)(n) << 20)
#define GiB(n) ((u64)(n) << 30)

/*
    Utility macros 
    These macros provide common utility functions for working with values. 
    The MIN and MAX macros can be used to find the minimum or maximum of two values, respectively. 
    The ALIGN_UP_POW2 macro can be used to align a value up to the nearest power of two, which is often useful when working with memory addresses or sizes that need to be aligned to certain boundaries.
*/
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define ALIGN_UP_POW2(n, p) (((u64)(n) + ((u64)(p) - 1)) & (~((u64)(p) - 1)))


/*
    The porpuse of these macros is to define the base position and alignment for the arena allocator.
    ARENA_BASE_POSITION defines the starting position of the arena, which is typically the size of the mem_arena structure itself.
    ARENA_ALIGNMENT defines the alignment requirement for the arena, which is typically the size of a pointer on the target platform.
*/
#define ARENA_BASE_POSITION (sizeof(mem_arena))
#define ARENA_ALIGNMENT (sizeof(void*))

/*
    MACROS FOR PUSHING STRUCTS TO THE ARENA
    These macros provide a convenient way to allocate memory for a struct of type T in the arena. 
    
    The PUSH_STRUCT macro allocates memory for a struct of type T and initializes it to zero, 
    while the PUSH_STRUCT_NZ macro allocates memory for a struct of type T without initializing it to zero. 
*/
#define PUSH_STRUCT(arena, T) (T*)arena_push(arena, sizeof(T), false)
#define PUSH_STRUCT_NZ(arena, T) (T*)arena_push(arena, sizeof(T), true)

#define PUSH_ARRAY(arena, T, count) (T*)arena_push(arena, sizeof(T) * (count), false)
#define PUSH_ARRAY_NZ(arena, T, count) (T*)arena_push(arena, sizeof(T) * (count), true) 
typedef struct {
    u64 capacity;
    u64 pos;
} mem_arena;


/*
    The arena_temp structure is used to store a temporary state of the arena, including a pointer to the arena and the current position. 
    This can be useful for saving and restoring the state of the arena during complex operations or when working with multiple arenas.
*/
typedef struct {
    mem_arena* arena;
    u64 pos;
} arena_temp;

/*
    Arena allocator functions 
     - arena_create: Initializes a new memory arena with the specified capacity.
     - arena_destroy: Cleans up the memory arena, freeing any resources it may be using.
     - arena_push: Allocates a block of memory of the specified size from the arena and updates the position accordingly.
     - arena_pop: Deallocates a block of memory of the specified size from the arena and updates the position accordingly.
     - arena_pop_to: Deallocates memory back to a specific position in the arena, effectively undoing any allocations made after that position.
     - arena_clear: Resets the position of the arena to zero, effectively clearing all allocated memory without actually freeing it.
     This can be useful for quickly resetting the state of the arena without incurring the overhead of deallocating individual blocks of memory.
*/
mem_arena* arena_create(u64 capacity);
void arena_destroy(mem_arena* arena);
void* arena_push(mem_arena* arena, u64 size, b32 non_zero);
void arena_pop(mem_arena* arena, u64 size);
void arena_pop_to(mem_arena* arena, u64 pos);
void arena_clear(mem_arena* arena);
arena_temp arena_temp_begin(mem_arena* arena);
void arena_temp_end(arena_temp temp);

#endif /* ARENA_H */
