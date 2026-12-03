// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <windows.h>
#include "GFxURLBuilder.h"

struct GFxLockListNode
{
    GFxLockListNode *next;
    GFxLockListNode *prev;
    int value;
    static void *operator new(unsigned int size)
    {
        return GMemory::Alloc(size);
    }
    GFxLockListNode(int v) : value(v)
    {
    }
};

// From src/ThirdParty_Scaleform/0x00913500_FUN_00913500.cpp
// FUNCTION: 0x00913500 GFxURLBuilder::LocationInfo::~LocationInfo
#pragma inline_depth(1)
void EmitLocationInfoDestructor(GFxURLBuilder::LocationInfo &location)
{
    location.~LocationInfo();
}
#pragma inline_depth()

// Inserts an allocated node into the object's linked list under its lock.
// From src/ThirdParty_Scaleform/0x00913540_FUN_00913540.cpp
// FUNCTION: 0x00913540
void __fastcall FUN_00913540(char *self, void *, int value)
{
    GLock *lock = (GLock *)(self + 0x2c);
    lock->Lock();
    GFxLockListNode *node = new GFxLockListNode(value);
    GFxLockListNode *head = (GFxLockListNode *)(self + 0x24);
    node->next = head->next;
    node->prev = head;
    head->next->prev = node;
    head->next = node;
    lock->Unlock();
}
