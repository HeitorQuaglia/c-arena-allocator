#include "arena_allocator.h"

mem_arena* arena_create(u64 capacity) {
    _Static_assert((ARENA_ALIGNMENT & (ARENA_ALIGNMENT - 1)) == 0, "Alignment must be power of 2");

    u64 total_size = sizeof(mem_arena) + capacity;
    mem_arena* arena = (mem_arena*)malloc(total_size);
    if (!arena) {
        return NULL; // Allocation failed
    }

    arena->capacity = capacity;
    arena->pos = ARENA_BASE_POSITION;

    return arena;
}

void arena_destroy(mem_arena* arena) {
    free(arena);
}

void* arena_push(mem_arena* arena, u64 size, b32 non_zero) {
    u64 current_pos = arena->pos;
    u64 pos_aligned = ALIGN_UP_POW2(current_pos, ARENA_ALIGNMENT);
    u64 next_pos = pos_aligned + size;

    if (next_pos > arena->capacity || next_pos < pos_aligned) {
        // Not enough space in the arena or overflow occurred
        return NULL;
    }

    arena->pos = next_pos;
    u8* out = (u8*)arena + pos_aligned;

    if (!non_zero) {
        memset(out, 0, size);
    }
    return out;
}

void arena_pop(mem_arena* arena, u64 size) {
    u64 min_pos = ARENA_BASE_POSITION;
    u64 actual_size = MIN(size, arena->pos - min_pos);
    
    #ifdef DEBUG_MODE
    memset((u8*)arena + arena->pos - actual_size, 0xFD, actual_size);
    #endif

    arena->pos -= actual_size;
}

void arena_pop_to(mem_arena* arena, u64 pos) {
    u64 size = pos < arena->pos ? arena->pos - pos : 0;
    arena_pop(arena, size);
}

void arena_clear(mem_arena* arena) {
    arena_pop_to(arena, ARENA_BASE_POSITION);
}

arena_temp arena_temp_begin(mem_arena* arena) {
    return (arena_temp){ .arena = arena, .pos = arena->pos };
}

void arena_temp_end(arena_temp temp) {
    temp.arena->pos = temp.pos;
}