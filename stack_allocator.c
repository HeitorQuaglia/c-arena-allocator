#include "stack_allocator.h"

/*
================================================================================
IMPLEMENTAÇÃO DO STACK ALLOCATOR
================================================================================

TODO: Implementar as funções abaixo.

DICAS DE IMPLEMENTAÇÃO:

1. stack_create:
   - Alocar bloco de sizeof(stack_allocator) + capacity
   - bot_pos = sizeof(stack_allocator)
   - top_pos = sizeof(stack_allocator) + capacity

2. stack_push_bot:
   - Verificar se há espaço: bot_pos + size <= top_pos
   - Retornar ponteiro em (u8*)stack + bot_pos
   - Incrementar bot_pos

3. stack_push_top:
   - Decrementar top_pos primeiro
   - Verificar se há espaço: top_pos >= bot_pos
   - Retornar ponteiro em (u8*)stack + top_pos

4. Verificação de colisão:
   bot_pos > top_pos significa overflow das duas pontas se encontrando

EXEMPLO VISUAL:

    Estado inicial (capacity = 64):
    [header|...........................................................]
           ^                                                       ^
         bot_pos=8                                              top_pos=72

    Após stack_push_bot(stack, 16):
    [header|AAAAAAAA|...............................................]
           ^       ^                                               ^
         bot=8   bot=24                                          top=72

    Após stack_push_top(stack, 8):
    [header|AAAAAAAA|.......................................BBBBBBBB]
           ^       ^                                   ^           ^
         bot=8   bot=24                              top=64      top=72
================================================================================
*/

stack_allocator* stack_create(u64 capacity) {
    // TODO: Implementar
    return 0;
}

void stack_destroy(stack_allocator* stack) {
    // TODO: Implementar
}

void* stack_push_bot(stack_allocator* stack, u64 size) {
    // TODO: Implementar
    return 0;
}

void* stack_push_top(stack_allocator* stack, u64 size) {
    // TODO: Implementar
    return 0;
}

void stack_pop_bot(stack_allocator* stack, u64 size) {
    // TODO: Implementar
}

void stack_pop_top(stack_allocator* stack, u64 size) {
    // TODO: Implementar
}

void stack_clear(stack_allocator* stack) {
    // TODO: Implementar
}

u64 stack_used_space(stack_allocator* stack) {
    // TODO: Implementar
    return 0;
}

u64 stack_free_space(stack_allocator* stack) {
    // TODO: Implementar
    return 0;
}
