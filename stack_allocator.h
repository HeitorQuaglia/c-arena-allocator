#ifndef STACK_ALLOCATOR_H
#define STACK_ALLOCATOR_H

/*
================================================================================
STACK ALLOCATOR
================================================================================

COMO FUNCIONA:

Um Stack Allocator gerencia um bloco de memória com duas "pontas" independentes:
- Bottom: cresce para cima (malloc normal)
- Top: cresce para baixo (malloc reverso)

Isso permite dois escopos de alocação no mesmo bloco sem interferência.

ESTRUTURA DE MEMÓRIA:

    baixo                                           alto
    +--------------------------------------------------+
    | header | ---- alocações bottom --->     <--- top |
    +--------------------------------------------------+
             ^                                 ^
             bot_pos                          top_pos

OPERAÇÕES:

- stack_create(capacity):
    Aloca um bloco e inicializa bot_pos = header_size, top_pos = total_size.

- stack_push_bot(stack, size):
    Aloca a partir da base, move bot_pos para cima. Retorna ponteiro.

- stack_push_top(stack, size):
    Aloca a partir do topo, move top_pos para baixo. Retorna ponteiro.

- stack_pop_bot(stack, size):
    Libera da base, move bot_pos para baixo.

- stack_pop_top(stack, size):
    Libera do topo, move top_pos para cima.

- stack_clear(stack):
    Reseta ambas as pontas.

VANTAGENS:
    - Dois escopos independentes no mesmo bloco
    - Útil para persistentes (bottom) vs temporários (top)
    - O(1) para todas operações

DESVANTAGENS:
    - Não detecta estouro quando bot e top se encontram
    - Liberação deve ser em ordem LIFO

USOS COMUNS:
    - Matrizes temporárias vs dados persistentes
    - Scratch buffer e dados de frame em jogos
    - Double-ended stack para parsing
================================================================================
*/

#include <stdint.h>

typedef uint8_t u8;
typedef uint32_t u32;
typedef uint64_t u64;

typedef struct {
    u64 capacity;
    u64 bot_pos;
    u64 top_pos;
} stack_allocator;

stack_allocator* stack_create(u64 capacity);
void stack_destroy(stack_allocator* stack);

void* stack_push_bot(stack_allocator* stack, u64 size);
void* stack_push_top(stack_allocator* stack, u64 size);

void stack_pop_bot(stack_allocator* stack, u64 size);
void stack_pop_top(stack_allocator* stack, u64 size);

void stack_clear(stack_allocator* stack);

u64 stack_used_space(stack_allocator* stack);
u64 stack_free_space(stack_allocator* stack);

#endif /* STACK_ALLOCATOR_H */
