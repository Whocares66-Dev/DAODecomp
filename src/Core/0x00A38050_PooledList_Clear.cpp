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
    void Clear();
};

// FUNCTION: 0x00A38050
void PooledList::Clear() {
    void* p = head;
    while (p != 0) {
        void* node = p;
        p = *(void**)((char*)node + 4);
        s_nodePool.FreeNode(&node);
    }
}
