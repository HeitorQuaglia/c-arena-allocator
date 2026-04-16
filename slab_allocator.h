#ifndef SLAB_ALLOCATOR_H
#define SLAB_ALLOCATOR_H

/*
================================================================================
SLAB ALLOCATOR
================================================================================

COMO FUNCIONA:

Um Slab Allocator mantém múltiplos pools, cada um para um tamanho específico.
Tamanhos comuns são potências de 2: 8, 16, 32, 64, 128, 256, 512, etc.

Isto reduz fragmentação e melhora performance para alocações pequenas.

ESTRUTURA DE MEMÓRIA:

    slab_allocator
          |
          v
    +-----+-----+-----+-----+-----+
    |slab8|slab16|slab32|slab64|...|
    +-----+-----+-----+-----+-----+
       |      |      |      |
       v      v      v      v
    [pool] [pool] [pool] [pool]   (cada pool é um pool_allocator)

    slab8:  alocações de até 8 bytes
    slab16: alocações de até 16 bytes
    slab32: alocações de até 32 bytes
    etc.

OPERAÇÕES:

- slab_create(slab_sizes[], count):
    Cria um pool para cada tamanho especificado.

- slab_alloc(allocator, size):
    Encontra o menor slab que comporta `size`.
    Usa pool_alloc daquele slab.

- slab_free(allocator, ptr):
    Determina de qual slab o ptr veio.
    Usa pool_free daquele slab.

ENCONTRANDO O SLAB CORRETO:

    size = 20 -> usa slab32 (próxima potência de 2)
    size = 5  -> usa slab8
    size = 65 -> usa slab128

    Função auxiliar: next_pow2(size) ou tabela de lookup.

VANTAGENS:
    - Excelente para alocações pequenas (muito comum)
    - Cada slab é um pool: O(1) alloc/free
    - Baixa fragmentação
    - Usado no kernel Linux

DESVANTAGENS:
    - Desperdício se size não é potência de 2 (ex: 17 bytes usa slab32)
    - Múltiplos pools consomem mais memória
    - Mais complexo que um único pool

USOS COMUNS:
    - Kernels de OS (Linux, BSD)
    - Sistemas com muitas alocações pequenas variadas
    - Servidores de alta performance
================================================================================
*/

#include <stdint.h>

typedef uint8_t u8;
typedef uint64_t u64;

#define SLAB_MAX_SLOTS 64

typedef struct {
    u64 slot_size;
    u64 slot_count;
    u64 used_count;
    void* free_list;
    void* memory;
} slab_pool;

typedef struct {
    slab_pool* pools;
    u64 pool_count;
    u64 total_capacity;
} slab_allocator;

slab_allocator* slab_create(u64 capacity_per_slab, u64 max_object_size);
void slab_destroy(slab_allocator* allocator);

void* slab_alloc(slab_allocator* allocator, u64 size);
void slab_free(slab_allocator* allocator, void* ptr);

u64 slab_total_used(slab_allocator* allocator);
u64 slab_total_free(slab_allocator* allocator);

#endif /* SLAB_ALLOCATOR_H */
