#include "freelist_allocator.h"

/*
================================================================================
IMPLEMENTAÇÃO DO FREE LIST ALLOCATOR
================================================================================

TODO: Implementar as funções abaixo.

DICAS DE IMPLEMENTAÇÃO:

1. flist_create:
   - Alocar bloco de sizeof(flist_allocator) + capacity
   - Criar um block_header no início da área de dados
   - Esse header representa o bloco inteiro como livre
   - free_list aponta para esse bloco

2. flist_alloc (First-Fit):
   - Percorrer free_list procurando bloco >= size + sizeof(block_header)
   - Se bloco é muito maior, dividir em dois:
     * Primeiro bloco: tamanho = size + sizeof(block_header), ocupado
     * Segundo bloco: restante, livre
   - Remover bloco da free_list
   - Retornar ponteiro após o header

3. flist_free:
   - Obter header a partir do ponteiro do user:
     block_header* hdr = (block_header*)((u8*)ptr - sizeof(block_header))
   - Marcar como livre
   - COALESCING IMPORTANTE:
     * Verificar bloco anterior (se livre, fundir)
     * Verificar bloco posterior (se livre, fundir)
   - Inserir na free_list

EXEMPLO DE LAYOUT:

    Após flist_create(256):

    [flist_hdr|block_hdr(size=256,free)|.............................]
              ^free_list

    Após flist_alloc(alloc, 32):

    [flist_hdr|blk(40,used)|data...|blk(216,free)|.................]
                                ^free_list

    Coalescing após free:

    Se dois blocos livres são adjacentes, fundir em um só para evitar
    fragmentação.

    Como verificar adjacência:
    - Próximo bloco: (u8*)current + sizeof(block_header) + current->size
    - Bloco anterior: mais complexo, requer percorrer ou header extra
================================================================================
*/

flist_allocator* flist_create(u64 capacity) {
    // TODO: Implementar
    return 0;
}

void flist_destroy(flist_allocator* allocator) {
    // TODO: Implementar
}

void* flist_alloc(flist_allocator* allocator, u64 size) {
    // TODO: Implementar
    return 0;
}

void flist_free(flist_allocator* allocator, void* ptr) {
    // TODO: Implementar
}

u64 flist_used(flist_allocator* allocator) {
    // TODO: Implementar
    return 0;
}

u64 flist_free_space(flist_allocator* allocator) {
    // TODO: Implementar
    return 0;
}
