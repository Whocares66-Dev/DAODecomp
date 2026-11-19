class PooledListNodePool {
public:
    void FreeNode(void** node);
};

class PooledList {
public:
    void* head;
    void* tail;
    int count;
    static PooledListNodePool s_nodePool;
    void* RemoveNode(void* node);
};

// FUNCTION: 0x00A38080
void* PooledList::RemoveNode(void* node) {
    if (node == 0) {
        return 0;
    }
    void* prev = *(void**)node;
    void* next = *(void**)((char*)node + 4);
    void* result = *(void**)((char*)node + 8);
    void* removed = node;
    if (prev != 0) {
        *(void**)((char*)prev + 4) = next;
    }
    if (next != 0) {
        *(void**)next = prev;
    }
    if (tail == node) {
        tail = *(void**)node;
    }
    if (head == node) {
        head = *(void**)((char*)node + 4);
    }
    s_nodePool.FreeNode(&removed);
    count = count - 1;
    return result;
}
