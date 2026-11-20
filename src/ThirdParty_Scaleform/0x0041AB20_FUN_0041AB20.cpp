struct HeapNode { HeapNode* next; HeapNode* prev; };

struct SysAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual char* Alloc(int size, int align, int align2);
};

struct Bucket { int size; HeapNode head; int a, b; };

SysAlloc* FUN_00419210();

struct Pool {
    Bucket buckets[64];
    char pad[0x504 - sizeof(Bucket) * 64];
    SysAlloc* sys;
    bool AddBucket(int idx);
};

// FUNCTION: 0x0041AB20
bool Pool::AddBucket(int idx)
{
    if (!sys)
        sys = FUN_00419210();
    char* blk = sys->Alloc(buckets[idx + 1].size * 2, 4, 4);
    if (blk) {
        HeapNode* a = (HeapNode*)(blk + 4);
        HeapNode* head = &buckets[idx].head;
        HeapNode* b = (HeapNode*)((char*)a + buckets[idx + 1].size);
        head->next->prev = b;
        b->next = head->next;
        b->prev = a;
        a->next = b;
        a->prev = head;
        head->next = a;
        ((char*)a)[-2] = idx;
        ((char*)a)[-1] = 1;
        ((char*)b)[-2] = idx;
        ((char*)b)[-1] = 0;
        return true;
    }
    return false;
}
