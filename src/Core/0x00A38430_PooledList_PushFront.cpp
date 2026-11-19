#include <intrin.h>
class PooledListNodePool {
public:
    void * AllocateNode();
};

class PooledList {
public:
    PooledList* head;
    PooledList* tail;
    int count;
    static PooledListNodePool s_nodePool;
    void PushFront(void* value);
};

// FUNCTION: 0x00A38430
void PooledList::PushFront(void* value)
{
    int* node = (int*)s_nodePool.AllocateNode();
    node[1] = (int)head;
    node[0] = 0;
    if (head != 0) {
        *(int*)head = (int)node;
    }
    head = (PooledList*)node;
    node[2] = (int)value;
    if (tail == 0) {
        tail = (PooledList*)node;
    }
    _ReadWriteBarrier();
    count++;
}
