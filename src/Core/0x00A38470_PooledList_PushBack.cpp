class PooledListNodePool {
public:
    void* AllocateNode();
};

class PooledList {
public:
    void* unk0;
    void* unk4;
    int unk8;
    static PooledListNodePool s_nodePool;
    void PushBack(void* value);
};

// FUNCTION: 0x00A38470
void PooledList::PushBack(void* value) {
    char* n = (char*)s_nodePool.AllocateNode();
    *(void**)n = unk4;
    *(void**)(n + 4) = 0;
    if (unk4 != 0) {
        *(void**)((char*)unk4 + 4) = n;
    }
    unk4 = n;
    *(void**)(n + 8) = value;
    if (unk0 == 0) {
        unk0 = n;
    }
    (*(volatile int*)&unk8)++;
}
