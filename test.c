#include "base.h" 

// ------------ PROTOTYPES ------------ // 
void printArena(Arena* arena); 

// --------- TYPEDEF INSTANCES -------- // 
typedef struct {
    int ID; 
    char* name; 
} Person; 

typedef struct {
    int x; 
    int y;
} Point; 

typedef struct {
    int key; 
    void* value; 
} entry_t; 

typedef struct node {
    void* value; 
    struct node* next;
} node_t; 
/* MAIN CONTEXT:
 -----------------------------------------
 1. CREATE ARENA
 2. ADDING INSTANCES
 3. CLEAR ARENA
 4. ADDING AN INSTANCE AFTER CLEAR
 5. END OF ARENA ALLOCATION
 */
int main() {
    // ------------------- CREATE ARENA -------------------// 

    Arena* arena = create_arena(GiB(1), KiB(1));
    printArena(arena);
    
    //------------------ ADDING INSTANCES -----------------// 
    
    Person* p = (Person*)arena_push(arena, sizeof(Person)); 
    p->ID = 1; 
    p->name = "Ashvin";
    printf("size: %zu | address: %p\n", sizeof(Person), &p);
    printArena(arena); 

    Point* pt = (Point*)arena_push(arena, sizeof(Point)); 
    pt->x = 1;
    pt->y = 2;
    printf("size: %zu | address: %p\n", sizeof(Point), &pt);
    printArena(arena);
    
    entry_t* entry = (entry_t*)arena_push(arena, sizeof(entry_t));
    entry->key = 23;
    entry->value = &p;
    printf("size: %zu | address: %p\n", sizeof(entry_t), &entry);
    printArena(arena);

    // ------------------ CLEAR ARENA ------------------ // 
    
    arena_clear(arena); 
    printArena(arena);

    // --------------- ADDING AN INSTANCE -------------- // 

    node_t* node = (node_t*)arena_push(arena, sizeof(node_t)); 
    node->value = &pt->x; 
    node->next = node; 
    printf("size: %zu | address: %p\n", sizeof(node_t), &node);
    printArena(arena);
    
    // ------------ END OF ARENA ALLOCAtion ------------ // 

    destroy_arena(arena);
    return 0; 

}

// ------------ FUNCTIONS ------------ // 
void printArena(Arena* arena) {
    printf("offset: %llu | capacity: %llu\n", arena->offset, arena->reserved_size);
}
