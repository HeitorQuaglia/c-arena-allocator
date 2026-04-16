#ifndef POOL_ALLOCATOR_H
#define POOL_ALLOCATOR_H

/*
================================================================================
POOL ALLOCATOR
================================================================================

COMO FUNCIONA:

Um Pool Allocator gerencia um bloco de memória dividido em "slots" de tamanho
fixo. Cada slot pode alocar exatamente um objeto de um tamanho pré-definido.

ESTRUTURA DE MEMÓRIA:

    +--------------------------------------------------+
    | pool_allocator header | slot | slot | slot | ... |
    +--------------------------------------------------+
                           ^
                           free_list aponta para o primeiro slot livre

LISTA LIVRE (Free List):

Os slots livres são encadeados em uma lista ligada. Cada slot livre contém
um ponteiro para o próximo slot livre:

    +------+------+------+------+
    | next | next | next | NULL |
    +------+------+------+------+
      slot0   slot1   slot2   slot3

OPERAÇÕES:

- pool_create(capacity, slot_size):
    Aloca um bloco grande, divide em slots, encadeia na free_list.

- pool_alloc(pool):
    Remove o primeiro slot da free_list e retorna. O(1).

- pool_free(pool, ptr):
    Insere o slot de volta na free_list. O(1).

VANTAGENS:
    - Alloc e free são O(1)
    - Sem fragmentação externa (slots são fixos)
    - Cache-friendly (memória contígua)
    - Ideal para muitos objetos do mesmo tipo

DESVANTAGENS:
    - Tamanho fixo por slot (desperdício se objetos variam muito)
    - Não suporta tamanhos diferentes no mesmo pool

USOS COMUNS:
    - Nós de listas ligadas, árvores
    - Partículas em sistemas de partículas
    - Entidades em jogos
    - Objetos em sistemas ECS
================================================================================
*/

#include <stdint.h>

typedef uint8_t u8;
typedef uint64_t u64;

typedef struct {
    u64 capacity;
    u64 slot_size;
    u64 slot_count;
    u64 used_count;
    void* free_list;
} pool_allocator;

pool_allocator* pool_create(u64 slot_size, u64 slot_count);
void pool_destroy(pool_allocator* pool);

void* pool_alloc(pool_allocator* pool);
void pool_free(pool_allocator* pool, void* ptr);

#endif /* POOL_ALLOCATOR_H */
