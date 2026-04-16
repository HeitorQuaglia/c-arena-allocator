#ifndef BUDDY_ALLOCATOR_H
#define BUDDY_ALLOCATOR_H

/*
================================================================================
BUDDY ALLOCATOR
================================================================================

COMO FUNCIONA:

Um Buddy Allocator divide a memória recursivamente em potências de 2.
Quando você pede N bytes, ele encontra o menor bloco de tamanho 2^k >= N.

O nome "buddy" vem do fato de que cada bloco tem um "parceiro" (buddy) do
mesmo tamanho. Quando ambos estão livres, podem ser fundidos em um bloco maior.

ÁRVORE DE BLOCOS:

    Tamanho total: 64 bytes

    Nível 0 (64B):  [==================================================]
                                              |
    Nível 1 (32B): [============]             [============]
                         |                         |
    Nível 2 (16B): [====]     [====]         [====]     [====]
                       |         |             |         |
    Nível 3 (8B):  [ ] [ ]   [ ] [ ]       [ ] [ ]   [ ] [ ]

    Cada bloco tem um "buddy" no mesmo nível.
    Buddies são adjacentes e endereços diferem por exatamente seu tamanho.

ENCONTRANDO O BUDDY:

    Dado um bloco de tamanho S no endereço A:
    buddy_address = A XOR S

    Exemplo:
    - Bloco no endereço 16, tamanho 8
    - Buddy = 16 XOR 8 = 24
    - Bloco no endereço 24, tamanho 8
    - Buddy = 24 XOR 8 = 16

OPERAÇÕES:

- buddy_create(capacity):
    Capacity DEVE ser potência de 2.
    Cria array de bitmaps ou free lists para cada nível.

- buddy_alloc(allocator, size):
    Arredonda size para próxima potência de 2.
    Busca bloco desse nível na free list.
    Se não há, divide um bloco do nível acima (recursivamente).

- buddy_free(allocator, ptr, size):
    Insere bloco na free list do nível apropriado.
    Verifica se buddy também está livre.
    Se sim, funde (coalesce) e sobe um nível.

DIVISÃO E FUSÃO (Split/Merge):

    Split: Um bloco de 32 bytes vira dois de 16:
    [============] --> [========][========]

    Merge: Dois buddies de 16 livres viram um de 32:
    [========][========] --> [============]

VANTAGENS:
    - Fast coalescing (buddy é trivial de encontrar com XOR)
    - Sem fragmentação externa
    - Lógica matemática elegante

DESVANTAGEM:
    - Fragmentação interna (desperdício dentro do bloco)
    - Desperdício de até 50% (se pedir 17 bytes, aloca 32)
    - Capacity deve ser potência de 2

USOS COMUNS:
    - Alocadores de memória física em kernels
    - Sistemas embarcados
    - Linux (para páginas de memória)
================================================================================
*/

#include <stdint.h>
#include <stdbool.h>

typedef uint8_t u8;
typedef uint64_t u64;

#define BUDDY_MAX_LEVELS 32

typedef struct buddy_block {
    struct buddy_block* next;
} buddy_block;

typedef struct {
    u64 capacity;
    u64 min_block_size;
    u64 max_level;
    void* memory;
    buddy_block* free_lists[BUDDY_MAX_LEVELS];
    bool* bitmap;  // Opcional: para rastrear se bloco está dividido
} buddy_allocator;

buddy_allocator* buddy_create(u64 capacity, u64 min_block_size);
void buddy_destroy(buddy_allocator* allocator);

void* buddy_alloc(buddy_allocator* allocator, u64 size);
void buddy_free(buddy_allocator* allocator, void* ptr, u64 size);

u64 buddy_level_for_size(buddy_allocator* allocator, u64 size);
void* buddy_get_buddy(void* ptr, u64 block_size);

u64 buddy_used_space(buddy_allocator* allocator);
u64 buddy_free_space(buddy_allocator* allocator);

#endif /* BUDDY_ALLOCATOR_H */
