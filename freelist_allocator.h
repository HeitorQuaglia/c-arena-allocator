#ifndef FREELIST_ALLOCATOR_H
#define FREELIST_ALLOCATOR_H

/*
================================================================================
FREE LIST ALLOCATOR
================================================================================

COMO FUNCIONA:

Um Free List Allocator gerencia um bloco de memória permitindo alocações de
tamanhos variados com liberação individual (malloc/free tradicional).

Usa uma lista ligada de blocos livres para rastrear espaço disponível.

ESTRUTURA DE MEMÓRIA:

    Cada alocação tem um header:

    +------------+----------------+
    | block_hdr  | dados do user |
    +------------+----------------+
    ^            ^
    |            ponteiro retornado ao user
    início do bloco

    block_hdr contém:
    - tamanho do bloco
    - flag: livre ou ocupado
    - ponteiros para prev/next (se livre)

LISTA DE LIVRES:

    NULL <--- [free] <--> [free] <--> [free] ---> NULL

    Blocos livres são mantidos em uma lista duplamente encadeada.
    Blocos ocupados não estão na lista.

OPERAÇÕES:

- flist_create(capacity):
    Aloca bloco grande, cria primeiro free block que cobre tudo.

- flist_alloc(allocator, size):
    Percorre free list (first-fit ou best-fit).
    Divide bloco se maior que necessário.
    Marca como ocupado.

- flist_free(allocator, ptr):
    Marca bloco como livre.
    Coalesce com blocos adjacentes livres (fundir).

VANTAGENS:
    - Suporta tamanhos variados
    - Free individual (não LIFO)
    - Uso flexível de memória

DESVANTAGENS:
    - Fragmentação externa
    - Overhead de header por alocação
    - First-fit/Best-fit não é O(1)

USOS COMUNS:
    - Allocator geral de propósito
    - Sistemas onde tamanhos variam muito
    - Quando free individual é necessário
================================================================================
*/

#include <stdint.h>
#include <stdbool.h>

typedef uint8_t u8;
typedef uint64_t u64;

typedef struct block_header {
    u64 size;
    bool is_free;
    struct block_header* prev;
    struct block_header* next;
} block_header;

typedef struct {
    u64 capacity;
    u64 used;
    block_header* free_list;
} flist_allocator;

flist_allocator* flist_create(u64 capacity);
void flist_destroy(flist_allocator* allocator);

void* flist_alloc(flist_allocator* allocator, u64 size);
void flist_free(flist_allocator* allocator, void* ptr);

u64 flist_used(flist_allocator* allocator);
u64 flist_free_space(flist_allocator* allocator);

#endif /* FREELIST_ALLOCATOR_H */
