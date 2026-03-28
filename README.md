# Arena Allocator

A simple arena (bump) allocator in C. Based on [Magicalbat's implementation](https://www.youtube.com/watch?v=jgiMagdjA1s).

## How it works

An arena allocates one large block of memory upfront and carves out smaller pieces from it linearly. Deallocation is O(1) — just reset the position pointer. No per-allocation `free` calls needed.

The `mem_arena` struct is stored inline at the start of the allocated block:

```
[ mem_arena header | ... allocations grow here ... ]
```

## API

```c
mem_arena* arena_create(u64 capacity);   // allocate arena of given capacity
void       arena_destroy(mem_arena*);    // free the entire arena

void* arena_push(mem_arena*, u64 size, b32 non_zero); // allocate bytes
void  arena_pop(mem_arena*, u64 size);                // free last N bytes
void  arena_pop_to(mem_arena*, u64 pos);              // rewind to position
void  arena_clear(mem_arena*);                        // reset all allocations
```

### Convenience macros

```c
PUSH_STRUCT(arena, T)           // zero-initialized T*
PUSH_STRUCT_NZ(arena, T)        // uninitialized T*
PUSH_ARRAY(arena, T, count)     // zero-initialized T[count]
PUSH_ARRAY_NZ(arena, T, count)  // uninitialized T[count]
```

### Size macros

```c
KiB(n)  // n * 1024
MiB(n)  // n * 1024^2
GiB(n)  // n * 1024^3
```

## Build

```sh
make        # builds to build/arena
make clean  # removes build directory
```

Requires GCC and C11.

## License

Public domain. Credit to [Magicalbat](https://www.youtube.com/@Magicalbat) if you use it.
