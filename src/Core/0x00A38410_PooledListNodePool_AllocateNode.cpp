class PooledListNodePool {
public:
    void * AllocateSlot();
    void * AllocateNode();
};

// FUNCTION: 0x00A38410
void * PooledListNodePool::AllocateNode()
{
    int *p = (int *)AllocateSlot();
    if (p != 0) {
        p[2] = 0;
        p[1] = 0;
        p[0] = 0;
    }
    return p;
}
