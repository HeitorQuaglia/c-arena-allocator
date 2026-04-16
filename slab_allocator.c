#include "slab_allocator.h"

/*
================================================================================
IMPLEMENTAÇÃO DO SLAB ALLOCATOR
================================================================================

TODO: Implementar as funções abaixo.

DICAS DE IMPLEMENTAÇÃO:

1. slab_create:
   - Decidir os tamanhos dos slabs. Opções:
     * Potências de 2: 8, 16, 32, 64, 128, 256, 512, 1024
     * Ou receber como parâmetro
   - Para cada tamanho, criar um slab_pool:
     * Alocar memória para o pool
     * Inicializar free_list encadeando slots

2. Encontrar slab para tamanho N:
   - Percorrer pools em ordem crescente de slot_size
   - Retornar primeiro pool onde slot_size >= N
   - Eficiência: usar binary search ou bit tricks

   Exemplo com potências de 2:
     u64 slot_size = 8;
     while (slot_size < size && slot_size < max_size) {
         slot_size *= 2;
     }

3. slab_alloc:
   - Encontrar slab apropriado
   - Se não encontrou, usar fallback (flist ou malloc)
   - Pool_alloc do slab

4. slab_free:
   - Problema: saber de qual slab o ponteiro veio
   - Soluções:
     a) Armazenar metadados antes de cada alocação (header)
     b) Manter intervalo de endereços por slab
     c) Usar um header global que aponta para o slab

   Opção (c) é comum:
     struct alloc_header {
         slab_pool* owner;
     };
     Alocar: sizeof(alloc_header) + size
     Retornar: ptr + sizeof(alloc_header)

5. Fallback:
   - Se size > max_object_size, não há slab apropriado
   - Usar malloc direto ou criar uma alocação "grande" separada

EXEMPLO DE SETUP:

    slab_tamanhos = {8, 16, 32, 64, 128, 256, 512, 1024};
    capacity_per_slab = 4096;  // 4KB por slab

    slab_8:  512 slots de 8 bytes
    slab_16: 256 slots de 16 bytes
    slab_32: 128 slots de 32 bytes
    etc.
================================================================================
*/

slab_allocator* slab_create(u64 capacity_per_slab, u64 max_object_size) {
    // TODO: Implementar
    return 0;
}

void slab_destroy(slab_allocator* allocator) {
    // TODO: Implementar
}

void* slab_alloc(slab_allocator* allocator, u64 size) {
    // TODO: Implementar
    return 0;
}

void slab_free(slab_allocator* allocator, void* ptr) {
    // TODO: Implementar
}

u64 slab_total_used(slab_allocator* allocator) {
    // TODO: Implementar
    return 0;
}

u64 slab_total_free(slab_allocator* allocator) {
    // TODO: Implementar
    return 0;
}
