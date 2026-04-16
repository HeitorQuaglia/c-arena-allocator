#include "pool_allocator.h"

/*
================================================================================
IMPLEMENTAÇÃO DO POOL ALLOCATOR
================================================================================

TODO: Implementar as funções abaixo.

DICAS DE IMPLEMENTAÇÃO:

1. pool_create:
   - Calcular tamanho total: sizeof(pool_allocator) + slot_size * slot_count
   - Alocar o bloco com malloc
   - Inicializar o header
   - Encadear os slots na free_list:
     Cada slot contém um ponteiro para o próximo slot livre.

2. pool_alloc:
   - Se free_list é NULL, retornar NULL (pool cheio)
   - Remover primeiro slot da free_list
   - Retornar ponteiro para o slot

3. pool_free:
   - Verificar se ptr está dentro do pool
   - Inserir slot de volta na free_list

EXEMPLO DE FREE LIST:

    typedef struct free_node {
        struct free_node* next;
    } free_node;

    Na inicialização:
        for (u64 i = 0; i < slot_count; i++) {
            free_node* node = (free_node*)((u8*)pool + sizeof(pool_allocator) + i * slot_size);
            node->next = free_list;
            free_list = node;
        }
================================================================================
*/

pool_allocator* pool_create(u64 slot_size, u64 slot_count) {
    // TODO: Implementar
    return 0;
}

void pool_destroy(pool_allocator* pool) {
    // TODO: Implementar
}

void* pool_alloc(pool_allocator* pool) {
    // TODO: Implementar
    return 0;
}

void pool_free(pool_allocator* pool, void* ptr) {
    // TODO: Implementar
}
