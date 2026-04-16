#include "buddy_allocator.h"

/*
================================================================================
IMPLEMENTAÇÃO DO BUDDY ALLOCATOR
================================================================================

TODO: Implementar as funções abaixo.

DICAS DE IMPLEMENTAÇÃO:

1. buddy_create:
   - Verificar se capacity é potência de 2: (capacity & (capacity - 1)) == 0
   - Calcular número de níveis:
     max_level = log2(capacity / min_block_size)
   - Alocar memória principal
   - Inicializar free_lists: apenas free_lists[max_level] contém o bloco inteiro
   - Opcional: alocar bitmap para rastrear blocos divididos

2. buddy_level_for_size:
   - Encontrar menor nível onde 2^level * min_block_size >= size
   - Ou: level = ceil(log2(size / min_block_size))

   Exemplo com min_block_size = 8:
     size = 4  -> level 0 (8 bytes)
     size = 9  -> level 1 (16 bytes)
     size = 33 -> level 3 (64 bytes)

3. buddy_alloc:
   - Obter nível desejado
   - Se free_lists[level] tem bloco, remover e retornar
   - Se não, subir níveis até encontrar bloco livre
   - Descer dividindo:
     * Remover bloco do nível acima
     * Adicionar segundo filho à free_list do nível atual
     * Retornar primeiro filho

   Exemplo: alocar 16 bytes (nível 1), mas apenas nível 2 tem livre:

   Estado inicial:
     free_lists[0] = NULL
     free_lists[1] = NULL
     free_lists[2] = [bloco0]

   Ação:
     1. Retirar bloco0 do nível 2
     2. Dividir em blocoA e blocoB
     3. Adicionar blocoB ao nível 1
     4. Tentar nível 1 novamente: tem blocoB? Não, errado!

   Correção: dividir recursivamente:
     1. Nível 2 tem bloco, dividir para nível 1
     2. Nível 1 tem bloco, dividir para nível 0
     ...até chegar no nível desejado

4. buddy_get_buddy:
   - buddy = (u8*)ptr XOR block_size
   - Funciona porque tamanhos são potências de 2 e buddies são adjacentes

5. buddy_free:
   - Calcular nível baseado no size
   - Adicionar à free_list[level]
   - COALESCING:
     * Encontrar buddy
     * Verificar se buddy está na free_list
     * Se sim, remover ambos e adicionar bloco fundido ao nível acima
     * Repetir até buddy não estar livre

6. Bitmap (opcional mas útil):
   - Marcar quando um bloco está dividido
   - Ajuda a saber se buddy é válido ou se pertence a um bloco maior
   - Uma bit por bloco: 0 = livre/undivided, 1 = dividido

EXEMPLO DE ESTADO DAS FREE LISTS:

    capacity = 64, min_block_size = 8
    níveis: 0(8B), 1(16B), 2(32B), 3(64B)

    Após buddy_create:
    free_lists[3] = [bloco 0-63]

    Após buddy_alloc(16):
    free_lists[1] = [bloco 16-31]
    free_lists[2] = [bloco 32-63]
    retorno: bloco 0-15

    Após buddy_alloc(16):
    free_lists[2] = [bloco 32-63]
    retorno: bloco 16-31

    Após buddy_free(bloco 0-15):
    free_lists[1] = [bloco 16-31, bloco 0-15]
    free_lists[2] = [bloco 32-63]

    Após buddy_free(bloco 16-31):
    Coalescing: 0-15 e 16-31 são buddies, fundem em 0-31
    free_lists[2] = [bloco 32-63, bloco 0-31]
================================================================================
*/

buddy_allocator* buddy_create(u64 capacity, u64 min_block_size) {
    // TODO: Implementar
    return 0;
}

void buddy_destroy(buddy_allocator* allocator) {
    // TODO: Implementar
}

void* buddy_alloc(buddy_allocator* allocator, u64 size) {
    // TODO: Implementar
    return 0;
}

void buddy_free(buddy_allocator* allocator, void* ptr, u64 size) {
    // TODO: Implementar
}

u64 buddy_level_for_size(buddy_allocator* allocator, u64 size) {
    // TODO: Implementar
    return 0;
}

void* buddy_get_buddy(void* ptr, u64 block_size) {
    // TODO: Implementar
    return 0;
}

u64 buddy_used_space(buddy_allocator* allocator) {
    // TODO: Implementar
    return 0;
}

u64 buddy_free_space(buddy_allocator* allocator) {
    // TODO: Implementar
    return 0;
}
