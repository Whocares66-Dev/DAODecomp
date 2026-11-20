#include <windows.h>

struct WaitNode {
    HANDLE event;
    WaitNode* next;
    int unk8;
};

struct WaitPool {
    char pad0[0x14];
    WaitNode* freeList;
    // Resets the node's event and pushes it onto the free list.
    void FUN_00418360(WaitNode* node);
};

// FUNCTION: 0x00418360
void WaitPool::FUN_00418360(WaitNode* node)
{
    ResetEvent(node->event);
    node->next = freeList;
    node->unk8 = 0;
    freeList = node;
}
