#include <stddef.h>
#include <stdio.h>
#include <string.h>
struct FeslAllocator {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6();
    virtual void* allocate(size_t, int);
};
extern FeslAllocator* DAT_00C1D9E0;
struct Node { size_t size; int unk4; Node* next; };
typedef struct {
    int pad0[3]; void* unkC; size_t unk10; int pad14[7]; int unk30; Node* unk34; int unk38;
    void FUN_0041FA20(size_t size);
} FeslBlockList;
// Allocates and clears a new block and appends it to the list.
// FUNCTION: 0x0041FA20
void FeslBlockList::FUN_0041FA20(size_t size) {
    if (unk30) {
        if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
        Node* node = (Node*)DAT_00C1D9E0->allocate(size + 12, 3);
        node->next = 0;
        node->size = size;
        node->unk4 = 0;
        unk34->next = node;
        unk34 = node;
        unkC = node + 1;
        memset(node + 1, 0, size);
        unk10 += size;
        ++unk38;
    }
}
