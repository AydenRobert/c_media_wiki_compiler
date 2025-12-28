#pragma once

#include <defines.h>

typedef enum allocator_type {
    ALLOCATOR_TYPE_LINEAR,
    ALLOCATOR_TYPE_UNKNOWN
} allocator_type;

typedef struct allocator allocator;

typedef struct arena {
    allocator *alloc;
    void *memory;
    usize size;
} arena;

struct allocator {
    allocator_type type;
    void *(*allocate)(arena *a, usize size);
    void (*free)(arena *a, void *ptr, usize size);
};

b8 arena_system_initialise();

b8 arena_system_allocator_register(allocator a);

arena arena_system_create_arena(allocator_type type, usize size);

void arena_system_destroy_arena(arena *a);

void arena_system_shutdown();
