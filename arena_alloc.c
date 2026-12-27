#include "base.h"

//capacity: a large memory size to request  
Arena* create_arena(u64 capacity) {

    Arena* arena = (Arena*)malloc(sizeof(Arena)); 
    assert(arena); 

    arena->base = malloc(capacity); 
    assert(arena->base);
    arena->offset = 0;   
    arena->capacity = capacity;
    
    return arena;
}

// arena: the arena to free the memory heap
void destroy_arena(Arena* arena) {
    free(arena->base); 
    arena->base = NULL;
    free(arena);
    arena = NULL;
}

// arena: the arena to add an instance 
// size: takes the size of a reference type 
void* arena_alloc(Arena* arena, u64 size) {
    // Get proper alignment 
    u64 align_pos = ALIGN_UP(arena->offset, ALIGN);  
    // Ensure the addition does not exceed capacity
    assert(align_pos + size < arena->capacity); 
    // Set new displacement in the arena
    arena->offset = align_pos + size;    
    // pointer-bit arithmetic; return the starting address of object
    void* out = arena->base + align_pos;
          
    return out;
}
 
// arena: the arena to reset offset
void arena_clear(Arena* arena)  {
    arena->offset = 0; 
}

