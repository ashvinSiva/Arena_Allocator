#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#include <assert.h>


/* TODO:
 * Add reserved and committed size in arena
 * Provide more test cases (specifically for arena_pop)
 */ 

// The strict padding alignment in memory
#define ALIGN (sizeof(void*)) 
// --------------------------- FUNCTION MACROS ----------------------------- //
/* Rounds the cursor to the next aligned address, maintaining contiguos 
 * memory space consistently.
 * -------------------------------------------------------------------------
 * offset: the current offset of the arena
 * align: the specified padding size for proper memory alignment  
 */
#define ALIGN_UP(offset, align) ((offset + (align - 1)) & ~(align - 1))
#define MIN(a,b) (a < b ? a : b)
#define MAX(a,b) (a > b ? a : b)

#define KiB(n) ((u64)n << 10) // 1 KiB = 2^10 Bytes, shift left 10 times
#define MiB(n) ((u64)n << 20) // 1 MiB = 2^20 Bytes, multiply by 2 20 times
#define GiB(n) ((u64)n << 30) // 1 GiB = 2^30 Bytes, shl(30) == *2 30 times

// ------------------------------- TYPEDEFS --------------------------------- // 

// Shorter typedef's
typedef int32_t i32; 
typedef uint8_t u8; 
typedef uint32_t u32; 
typedef uint64_t u64; 

// base: the allocated memory space in the heap
// offset: the displacement to track the size of the arena
// capacity: the maximum size that the arena can hold
typedef struct {
    void* base; 
    u64 offset;
    u64 capacity;
} Arena; 

// ------------------------------- FUNCTIONS --------------------------------- // 
// Create a heap-based arena, accepts an unsigned capacity integer 
Arena* create_arena(u64);
// Frees the heap-based arena 
void destroy_arena(Arena*);
// Add an instance into the arena, accepts the size of an object
void* arena_push(Arena*, u64);
// Resets offset to 0
void arena_clear(Arena*);
// Removes an object from the top of the arena
void arena_pop(Arena*, u64);



