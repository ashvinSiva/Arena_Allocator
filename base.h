#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
 
#define ALIGN (sizeof(void*))
// The offset begins after offset and capacity of Arena 
#define BASE 0  
// -------------------------------FUNCTION MACROS--------------------------------- // 
/* Rounds the cursor to the next aligned address,
 * maintaining contiguos memory space consistently.
 * Parameters:
 * o: offset
 * p: power of 2
*/
#define ALIGN_UP(offset, pow) ((offset + pow - 1) & ~(pow - 1))
#define KiB(n) ((u64)n << 10) // 1 KiB = 2^10 Bytes, shift left 10 times
#define MiB(n) ((u64)n << 20) // 1 MiB = 2^20 Bytes, multiply by 2 20 times
#define GiB(n) ((u64)n << 30) // 1 GiB = 2^30 Bytes, shift left 30 == multiply by 2 30 times

// -------------------------------TYPEDEFS--------------------------------- // 

typedef int32_t i32; 
typedef uint8_t u8; 
typedef uint32_t u32; 
typedef uint64_t u64; 

// An Arena object has an offset to add objects onto a certain displacement 
// It also requires a capacity to ensure the objects do not exceed the memory space
typedef struct {
    void* base; 
    u64 offset;
    u64 capacity;
} Arena; 

// -------------------------------FUNCTIONS--------------------------------- // 
// Create a heap-based arena, accepts an unsigned capacity integer 
Arena* create_arena(u64);
// Frees the specific heap-based arena 
void destroy_arena(Arena*);
// Add an instance into the arena, accepts the size of object
void* arena_alloc(Arena*, u64); 
// Pops an object in the arena from the top, knowing the most recent object size.
void* arena_pop(Arena*, u64); 
// Completely clears the specified arena.
void arena_clear(Arena*);




