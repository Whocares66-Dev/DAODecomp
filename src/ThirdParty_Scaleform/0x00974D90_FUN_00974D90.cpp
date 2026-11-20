class GLock { public: void Lock(); void Unlock(); };
typedef struct { void FUN_00974AE0(int); } Resource;
typedef struct { void* next; void* prev; Resource* resource; void* owner; } Node;
typedef struct { char pad0[0x2c]; Node* freeList; char pad30[0x9fc-0x30]; GLock lock; void FUN_00974D90(Node*); } Owner;
// Releases a node's resource and moves owned nodes to the free list.
// FUNCTION: 0x00974D90
void Owner::FUN_00974D90(Node* node) {
    lock.Lock();
    if (node) {
        if (node->owner != this) {
            if (node->resource) node->resource->FUN_00974AE0(1);
            node->resource = 0;
            lock.Unlock();
            return;
        }
        if (node->resource) node->resource->FUN_00974AE0(1);
        ((Node*)node->next)->prev = node->prev;
        ((Node*)node->prev)->next = node->next;
        node->prev = freeList;
        freeList = node;
    }
    lock.Unlock();
}
