#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BLOCKS 20

typedef struct {
    int id;
    int size;
    int is_free;
    void* address;
} MemoryBlock;

MemoryBlock memory[MAX_BLOCKS];
int block_count = 0;

void visualize_memory() {
    printf("\nMemory Visualization:\n");
    for (int i = 0; i < block_count; i++) {
        printf("[Block %d | Size: %d | %s]\n",
               memory[i].id,
               memory[i].size,
               memory[i].is_free ? "FREE" : "ALLOCATED");
    }
    printf("\n");
}

void allocate_malloc(int size) {
    if (block_count >= MAX_BLOCKS) {
        printf("Memory limit reached!\n");
        return;
    }
    void* ptr = malloc(size);
    if (ptr == NULL) {
        printf("Malloc failed!\n");
        return;
    }
    memory[block_count++] = (MemoryBlock){block_count, size, 0, ptr};
    printf("Allocated %d bytes using malloc.\n", size);
}

void allocate_calloc(int count, int size) {
    if (block_count >= MAX_BLOCKS) {
        printf("Memory limit reached!\n");
        return;
    }
    void* ptr = calloc(count, size);
    if (ptr == NULL) {
        printf("Calloc failed!\n");
        return;
    }
    memory[block_count++] = (MemoryBlock){block_count, count * size, 0, ptr};
    printf("Allocated %d bytes using calloc.\n", count * size);
}

void free_block(int id) {
    for (int i = 0; i < block_count; i++) {
        if (memory[i].id == id && !memory[i].is_free) {
            free(memory[i].address);
            memory[i].is_free = 1;
            printf("Freed block %d.\n", id);
            return;
        }
    }
    printf("Block not found or already freed.\n");
}

void menu() {
    int choice, size, count, id;
    while (1) {
        printf("\n--- Memory Allocation Visualizer ---\n");
        printf("1. Allocate using malloc\n");
        printf("2. Allocate using calloc\n");
        printf("3. Free a block\n");
        printf("4. Visualize memory\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter size to allocate: ");
                scanf("%d", &size);
                allocate_malloc(size);
                break;
            case 2:
                printf("Enter count and size: ");
                scanf("%d %d", &count, &size);
                allocate_calloc(count, size);
                break;
            case 3:
                printf("Enter block ID to free: ");
                scanf("%d", &id);
                free_block(id);
                break;
            case 4:
                visualize_memory();
                break;
            case 5:
                printf("Exiting...\n");
                return;
            default:
                printf("Invalid choice!\n");
        }
    }
}

int main() {
    menu();
    return 0;
}