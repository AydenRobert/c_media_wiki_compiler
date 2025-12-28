#include "memory/arena_system.h"

#include "memory/linear_allocator.h"

#include <assert.h>
#include <stdlib.h>
#include <string.h>

typedef struct internal_state {
    allocator allocs[ALLOCATOR_TYPE_UNKNOWN + 1];
} internal_state;

static internal_state state = {0};

#define ARENA_SYSTEM_ALLOC_SIZE MEBIBYTES(1ul)

b8 arena_system_initialise() {
    memset(&state.allocs, 0, sizeof(allocator) * ALLOCATOR_TYPE_UNKNOWN);
    for (i32 i = 0; i < ALLOCATOR_TYPE_UNKNOWN; i++) {
        state.allocs[i].type = ALLOCATOR_TYPE_UNKNOWN;
    }

    arena_system_allocator_register(linear_allocator_get());

    return true;
}

void arena_system_shutdown() {}

b8 arena_system_allocator_register(allocator a) {
    if ((a.type == ALLOCATOR_TYPE_UNKNOWN) || !a.allocate || !a.free) {
        return false;
    }

    assert(state.allocs[a.type].type == ALLOCATOR_TYPE_UNKNOWN);
    assert(state.allocs[a.type].allocate == 0);
    assert(state.allocs[a.type].free == 0);

    state.allocs[a.type] = a;

    return true;
}

arena arena_system_create_arena(allocator_type type, usize size) {
    if (type == ALLOCATOR_TYPE_UNKNOWN) {
        type = ALLOCATOR_TYPE_LINEAR;
    }
    arena out_arena = {0};
    if (!size) {
        out_arena.alloc = &state.allocs[ALLOCATOR_TYPE_UNKNOWN];
        out_arena.memory = 0;
        out_arena.size = 0;
        return out_arena;
    }
    out_arena.memory = malloc(size);
    out_arena.alloc = &state.allocs[type];
    out_arena.size = size;
    return out_arena;
}

void arena_system_destroy_arena(arena *a) {
    free(a->memory);
    memset(a, 0, sizeof(arena));
}
