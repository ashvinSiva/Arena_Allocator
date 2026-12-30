#include "base.h"

Arena* create_arena(u64 reserved_size, u64 committed_size) {
    
    Arena* arena = (Arena*)malloc(sizeof(Arena)); 
    assert(arena);

    u32 page_size = getpagesize(); 
    reserved_size = ALIGN_UP(reserved_size, page_size); 
    committed_size = ALIGN_UP(committed_size, page_size);
    
    // void* addr: starting address point
    // int len: reserved_size
    // int prot: PROT_NONE -- no protection
    // int flags: MAP_SHARED -- how maped memory should be handled
    // int flides: -1 -- no file descriptor
    // off_t off: 0 -- offset position
    arena->base = arena_reserve(reserved_size); 
    arena->offset = 0; 
    arena->commit_offset = 0; 
    arena->reserved_size = reserved_size; 
    arena->committed_size = committed_size;

    assert(arena_commit(arena));

    return arena;
}

bool destroy_arena(Arena* arena) {
    // Caution when -DNDEBUG when asserting this condition
    int result = munmap(arena->base, arena->reserved_size);
    if (result == -1) {
        perror("unmap was unsuccessful\n"); 
        exit(EXIT_FAILURE);
    }
    arena->base = NULL;

    free(arena);
    arena = NULL;

    return true;
}

void* arena_push(Arena* arena, u64 size) {

    u64 align_offset = ALIGN_UP(arena->offset, ALIGN);  
    u64 offset = align_offset + size; 
    
    // if arena offset is greater than reserved size, produce error, for now
    if (offset > arena->reserved_size) {
        perror("offset exceeded reserved size\n"); 
        exit(EXIT_FAILURE); 
    }
    
    // if arena offset is greater than commit size, create new commit
    // if new commit make it greater than reserve size, then produce error, for now
    // is it offset or align_offset that is updated once 
    if (offset > arena->commit_offset) {
        // tracks new commit_offset
        // tracks whether new commit_offset is not greater than the reserved size
        assert(arena_commit(arena));
    }
    
    // update new offset
    arena->offset = offset;   
    // return the address of the start of the object
    void* new_mem_pos = arena->base + align_offset;   

    return new_mem_pos;
}

void arena_pop(Arena* arena, u64 size) {

    size = MIN(size, arena->offset);
    arena->offset -= size;

}

void arena_clear(Arena* arena) {
    
    while(arena_decommit(arena) && 
          arena->commit_offset != arena->committed_size) {}
    
    arena->offset = 0; 
}

void* arena_reserve(u64 reserved_size) {

    void* mem = mmap(NULL, reserved_size, PROT_NONE, MAP_PRIVATE, -1, 0); 
    
    if (mem == MAP_FAILED) {
        perror("unable to mmap\n"); 
        exit(EXIT_FAILURE); 
    }

    return mem; 
}

bool arena_commit(Arena* arena) { 
    // 0 if success, -1 if failed
    int res = mprotect(
            arena->base + arena->commit_offset,
            arena->committed_size, 
            PROT_READ | PROT_WRITE); 

    if (res == -1) {
        perror("unable to commit\n"); 
        exit(EXIT_FAILURE);
    }
    
    arena->commit_offset += arena->committed_size; 
    assert(arena->commit_offset < arena->reserved_size);

    return res+1; 
}

bool arena_decommit(Arena* arena) {
    
    //Edge case: 
    //> decommit until first commit size, then make it false (for clearing arena)

    arena->offset = arena->commit_offset - arena->committed_size;
    int res = madvise(
            arena->base,
            arena->committed_size, 
            MADV_FREE);
    if (res == -1) {
        perror("unable to decommit\n"); 
        exit(EXIT_FAILURE);
    }
    

    int res2 = mprotect(
            arena->base + arena->commit_offset, 
            arena->committed_size, 
            PROT_READ | PROT_WRITE); 
    if (res2 == -1) {
        perror("unable to commit\n"); 
        exit(EXIT_FAILURE); 
    }
    
    // assert(arena_commit(arena));    
    
    return res+1; 
}
