// Candidate for 0x00A384B0 PooledList::InsertAfter.

class PooledListNodePool {
public:
    void* AllocateNode();
};

class PooledList {
public:
    void* head;
    void* tail;
    int count;
    static PooledListNodePool s_nodePool;
    void* InsertAfter(void* value, void* afterNode);
};

// FUNCTION: 0x00A384B0
void* PooledList::InsertAfter(void* value, void* afterNode) {
    if (afterNode == 0) {
        return 0;
    }
    void** node = (void**)s_nodePool.AllocateNode();
    node[1] = ((void**)afterNode)[1];
    if (((void**)afterNode)[1] != 0) {
        ((void**)((void**)afterNode)[1])[0] = node;
    }
    ((void**)afterNode)[1] = node;
    node[0] = afterNode;
    node[2] = value;
    if (tail == afterNode) {
        tail = node;
    }
    if (head == 0) {
        head = node;
    }
    count = count + 1;
    return node;
}
