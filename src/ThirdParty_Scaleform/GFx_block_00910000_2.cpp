// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <windows.h>
#include "GFxURLBuilder.h"

typedef char(__thiscall *TestFn)(void *);
typedef void(__thiscall *InvokeFn)(void *, int, int, void *);

struct Holder
{
    int pad[11];
    float *rect;
    void FUN_00910130(float *p);
};

// Dispatches message 0x11 to the listener at +0x14 of the object at +0x18 of
// (param - 0x1c).
struct Listener
{
    virtual void vf0();
    virtual void OnMessage(int msg, int arg, void *args);
};
struct Inner
{
    char pad[0x14];
    Listener *listener;
};
struct Outer
{
    char pad[0x18];
    Inner *inner;
};

class FUN_00917220
{
  public:
    char *current;
    unsigned remaining;
    void *FUN_00917640(unsigned size);
};
struct Context
{
    char pad[0x28];
    struct Allocator *allocator;
};
struct Allocator
{
    char pad[0x10];
    FUN_00917220 pool;
};
struct Block
{
    int a, b, c, init, d, e, f;
};
int **__fastcall FUN_0090F280(int **p);

// Allocates and initializes a 28-byte block from the context's pool.

struct Text
{
    int value;
    void FUN_0090F6E0(const char *s);
};

struct Record
{
    void FUN_00913210(unsigned short, int, const char *, const char *, int);
    int unk00;
    int unk04;
    int unk08;
    unsigned short unk0C;
    char pad0E[2];
    union {
        int unk10;
        struct
        {
            int pad10;
            Text first;
            Text second;
        } strings;
    };
};

struct ListNode
{
    ListNode *next;
    ListNode *prev;
    int value;
    static void *operator new(unsigned int size)
    {
        return GMemory::Alloc(size);
    }
    ListNode(int v) : value(v)
    {
    }
};
// Inserts an allocated node into the object's linked list under its lock.

// From src/ThirdParty_Scaleform/0x00913500_FUN_00913500.cpp
// FUNCTION: 0x00913500 GFxURLBuilder::LocationInfo::~LocationInfo
#pragma inline_depth(1)
void EmitLocationInfoDestructor(GFxURLBuilder::LocationInfo &location)
{
    location.~LocationInfo();
}
#pragma inline_depth()

// From src/ThirdParty_Scaleform/0x00913540_FUN_00913540.cpp
// FUNCTION: 0x00913540
void __fastcall FUN_00913540(char *self, void *, int value)
{
    GLock *lock = (GLock *)(self + 0x2c);
    lock->Lock();
    ListNode *node = new ListNode(value);
    ListNode *head = (ListNode *)(self + 0x24);
    node->next = head->next;
    node->prev = head;
    head->next->prev = node;
    head->next = node;
    lock->Unlock();
}
