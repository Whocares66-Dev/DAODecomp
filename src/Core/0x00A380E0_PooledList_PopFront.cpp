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
    void* PopFront();
};

// FUNCTION: 0x00A380E0
void* PooledList::PopFront() {
    void* node = head;
    if (node == 0) {
        return 0;
    }
    void* value = ((void**)node)[2];
    void* freed = node;
    void* next = ((void**)node)[1];
    head = next;
    if (next == 0) {
        tail = 0;
    } else {
        ((void**)next)[0] = 0;
    }
    s_nodePool.FreeNode(&freed);
    count = count - 1;
    return value;
}
