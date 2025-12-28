#include "linear_allocator.h"

typedef struct internal_state {
    usize used;
} internal_state;

void *linear_allocator_allocate(arena *a, usize size) {
    internal_state *state = (internal_state *)a->memory;
    void *memory = (void *)((usize)a->memory + sizeof(internal_state));

    if ((state->used + size) > a->size || !size) {
        return 0;
    }

    void *out_memory = (void *)((usize)memory + state->used);
    state->used += size;
    return out_memory;
}

void linear_allocator_free(arena *a, void *ptr, usize size) {}

allocator linear_allocator_get() {
    return (allocator){ALLOCATOR_TYPE_LINEAR, linear_allocator_allocate,
                       linear_allocator_free};
}
