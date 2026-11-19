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
    void* InsertBefore(void* value, void* beforeNode);
};

// FUNCTION: 0x00A38500
void* PooledList::InsertBefore(void* value, void* beforeNode) {
    if (beforeNode == 0) {
        return 0;
    }
    void** node = (void**)PooledList::s_nodePool.AllocateNode();
    node[1] = beforeNode;
    node[0] = ((void**)beforeNode)[0];
    if (((void**)beforeNode)[0] != 0) {
        ((void**)((void**)beforeNode)[0])[1] = node;
    }
    ((void**)beforeNode)[0] = node;
    node[2] = value;
    if (tail == 0) {
        tail = node;
    }
    if (head == beforeNode) {
        head = node;
    }
    count = count + 1;
    return node;
}
