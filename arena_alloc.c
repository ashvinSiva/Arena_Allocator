#include "base.h"

/* Creates arena with a certain capacity. 
 *
 * capacity: requested memory size 
 */
Arena* create_arena(u64 capacity) {

    Arena* arena = (Arena*)malloc(sizeof(Arena)); 
    assert(arena); 
    arena->base = malloc(capacity); 
    assert(arena->base);
    
    arena->offset = BASE;   
    arena->capacity = capacity;
    
    return arena;
}
// takes the arena to free the memory space
void destroy_arena(Arena* arena) {
    free(arena->base); 
    arena->base = NULL;
    free(arena);
    arena = NULL;
}

// size: takes the sizeof() from a data type or reference type 
void* arena_alloc(Arena* arena, u64 size) {
    
    u64 align_pos = ALIGN_UP(arena->offset, ALIGN);  //get aligned position     
    assert(align_pos + size < arena->capacity); //make sure the new position (align_pos + size) is not greater than the capacity 
    arena->offset = align_pos + size; // set new postion to offset
    /*
        set the out pointer to the beginning of its own memory space from the start of arena ptr + sizeof(ptr) alignment position 
        to not write on fragmented space.
     */                                
    u8* out = (u8*)arena->base + align_pos; 
   
    return out;
}

// takes the specific arena to pop the top object by taking its size of object type (prev_size)
void* arena_pop(Arena* arena, u64 prev_size) {
   
    assert(prev_size < arena->capacity && prev_size < arena->offset); 
    u64 align_pos = ALIGN_UP(prev_size, ALIGN); //alignment in memory space is very necessary to ensure contiguous sequence 
    arena->offset -= align_pos;
    
    return arena; 
}

// takes the specific arena to clear all objects 
void arena_clear(Arena* arena)  {
    arena->offset = BASE; 
}

