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
void* arena_push(Arena* arena, u64 size) {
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

// arena: the arena that pops the object
// size: the most recent object size in bytes to pop in the arena
void arena_pop(Arena* arena, u64 size){
    // Ensures if the size of object is not greater than the offset.
    // Otherwise it exceeds the arena deletion, so arena->offset is the limit 
    // to clear the arena
    size = (size < arena->offset) ? size : arena->offset;
    arena->offset -= size; 
} 

// arena: the arena to reset offset
void arena_clear(Arena* arena)  {
    arena->offset = 0; 
}

