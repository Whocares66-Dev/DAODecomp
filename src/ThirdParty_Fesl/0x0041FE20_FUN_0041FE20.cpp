#include <stdio.h>

struct FeslAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void Free(void* p, int n);
};
extern FeslAllocator* DAT_00c1d9e0;

struct FeslNode {
    FeslNode* first;
    int unk4;
    FeslNode* next;
    char data[1];
};

struct FeslBuf {
    int unk0, unk4, unk8;
    char* cur;
    FeslNode* head;
    int unk14;
    int unk18, unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    FeslNode* block;
    FeslNode* block2;
    int flag;
    void Reset();
};

// Clears a FESL string buffer: frees its chained blocks and resets the fields.
// FUNCTION: 0x0041FE20
void FeslBuf::Reset()
{
    if (block) {
        FeslNode* n = block->next;
        while (n) {
            FeslNode* nx = n->next;
            if (!DAT_00c1d9e0)
                printf("no FESL allocator defined\n");
            DAT_00c1d9e0->Free(n, 3);
            n = nx;
        }
        head = block->first;
        block->next = 0;
        block->unk4 = 0;
        block2 = block;
        flag = 1;
        cur = block->data;
    }
    if (cur)
        *cur = 0;
    unk14 = 0;
    unk20 = 0;
    unk28 = 4;
}
