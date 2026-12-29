#include "base.h"
#include <stdlib.h>

Arena* create_arena(u64 reserved_size, u64 committed_size) {
    
    Arena* arena = (Arena*)malloc(sizeof(Arena)); 
    assert(arena);

    u32 page_size = getpagesize(); 
    reserved_size = ALIGN_UP(reserved_size, page_size); 
    committed_size = ALIGN_UP(committed_size, page_size);
    
    // void* addr: arena->base
    // int len: reserved_size
    // int prot: PROT_NONE -- no protection
    // int flags: MAP_SHARED -- how maped memory should be handled
    // int flides: -1 -- no file descriptor
    // off_t off: 0 -- offset position
    void* mem_map = mmap(arena->base, reserved_size, PROT_NONE, MAP_SHARED, -1, 0);
    assert(mem_map != MAP_FAILED); 
    arena->offset = 0; 
    arena->commit_offset = committed_size-1; 
    arena->reserved_size = reserved_size; 
    arena->committed_size = committed_size;
    
    return arena;
}

void destroy_arena(Arena* arena) {
    // Caution when -DNDEBUG when asserting this condition
    int result = munmap(arena->base, arena->reserved_size);
    if (result == -1) {
        perror("unmap was unsuccessful\n"); 
        exit(EXIT_FAILURE);
    }
    arena->base = NULL;

    free(arena);
    arena = NULL;
}

void* arena_push(Arena* arena, u64 size) {

    // Get proper alignment 
    u64 align_pos = ALIGN_UP(arena->offset, ALIGN);  
    // Ensure the addition does not exceed capacity
    assert(align_pos + size < arena->reserved_size); 
    // Set new displacement in the arena
    arena->offset = align_pos + size;    
    // pointer-bit arithmetic; return the starting address of object
    void* out = arena->base + align_pos;
          
    return out;
}

void arena_pop(Arena* arena, u64 size){
    // Ensures if the size of object is not greater than the offset.
    // Otherwise it exceeds the arena deletion, so arena->offset is the limit 
    // to clear the arena
    size = MIN(size, arena->offset);
    arena->offset -= size; 
}

void arena_clear(Arena* arena)  {
    arena->offset = 0; 
}


void arena_commit() {
    
}

void arena_release_reserve() {
    
}

void arena_release_commit() {
    
}
