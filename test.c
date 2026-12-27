#include "base.h" 
#include <stdio.h>

void printArena(Arena* arena); 

typedef struct person {
    u32 ID; 
    char* firstName; 
    char* lastName; 
} Student;

typedef struct pt {
    i32 x;
    i32 y;
} Point;

int main() {
    Arena* arena = create_arena(KiB(1)); 
    Student* student = NULL; 
    Point* pt = NULL; 
    printArena(arena); 

    int input = 0; 
    while (input != 6) {
        printf("Select input:\n");
        printf("1. Add student\n"); 
        printf("2. Add point\n");
        printf("3. Clear arena\n");
        printf("4. Edit Student\n"); 
        printf("5. Edit point\n");
        printf("6. Exit\n"); 
        scanf("%d", &input);

        switch(input) {
            case(1): {
                student = (Student*)arena_alloc(arena, sizeof(Student)); 
                student->ID = 1; 
                student->firstName = "Charlie"; 
                student->lastName = "Cox";
                printArena(arena); 
                break; 
            } case(2): {
                pt = (Point*)arena_alloc(arena, sizeof(Point));
                pt->x = 0; 
                pt->y = 0;
                printArena(arena);
                break;
            } 
            case(3):
                arena_clear(arena);
                break;
            case(4): 
                printf("New first name: "); 
                scanf("%s", student->firstName);
                printf("New last name: "); 
                scanf("%s", student->lastName); 
                break;
            case(5):
                printf("x: "); 
                scanf("%d", &pt->x);
                printf("y: "); 
                scanf("%d", &pt->y); 
                break;
            case(6):
                printf("Exiting...\n");
                break;
            default:
                printf("Not an input\n"); 
        }
    }
    
    printArena(arena); 
    destroy_arena(arena); 

    return 0; 

}

void printArena(Arena* arena) {
    
    printf("offset: %llu, capacity: %llu\n", arena->offset, arena->capacity);
    
}
