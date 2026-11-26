#include <windows.h>

typedef char (__thiscall *TestFn)(void*);
typedef void (__thiscall *InvokeFn)(void*, int, int, void*);

namespace GMemory { void* __stdcall Alloc(unsigned int size); }
struct Holder { int pad[11]; float* rect; void FUN_00910130(float* p); };

// Dispatches message 0x11 to the listener at +0x14 of the object at +0x18 of (param - 0x1c).
struct Listener {
    virtual void vf0();
    virtual void OnMessage(int msg, int arg, void* args);
};
struct Inner { char pad[0x14]; Listener* listener; };
struct Outer { char pad[0x18]; Inner* inner; };

class FUN_00917220 { public: char* current; unsigned remaining; void* FUN_00917640(unsigned size); };
struct Context { char pad[0x28]; struct Allocator* allocator; };
struct Allocator { char pad[0x10]; FUN_00917220 pool; };
struct Block { int a, b, c, init, d, e, f; };
int** __fastcall FUN_0090F280(int** p);

// Allocates and initializes a 28-byte block from the context's pool.

struct Text {
    int value;
    void FUN_0090F6E0(const char* s);
};

struct Record {
    void FUN_00913210(unsigned short, int, const char*, const char*, int);
    int unk00;
    int unk04;
    int unk08;
    unsigned short unk0C;
    char pad0E[2];
    union {
        int unk10;
        struct {
            int pad10;
            Text first;
            Text second;
        } strings;
    };
};

namespace GMemory { void __stdcall Free(void*); }

// Releases the two reference-counted allocations held at offsets 8 and 4.

struct GLock { void Lock(); void Unlock(); };
namespace GMemory { void* __stdcall Alloc(unsigned int size); }
inline void* operator new(unsigned int size) { return GMemory::Alloc(size); }
struct ListNode { ListNode* next; ListNode* prev; int value; ListNode(int v) : value(v) {} };
// Inserts an allocated node into the object's linked list under its lock.

// From src/ThirdParty_Scaleform/0x00910130_FUN_00910130.cpp
// FUNCTION: 0x00910130
void Holder::FUN_00910130(float* p) {
    if (!rect) rect = (float*)GMemory::Alloc(0x10);
    float* dst = rect;
    dst[0] = p[0];
    dst[1] = p[1];
    dst[2] = p[2] - p[0];
    dst[3] = p[3] - p[1];
}

// From src/ThirdParty_Scaleform/0x009105B0_FUN_009105B0.cpp
// FUNCTION: 0x009105B0
void FUN_009105B0(char* p, int a, int b)
{
    Outer* o = p ? (Outer*)(p - 0x1c) : 0;
    Listener* l = o->inner->listener;
    if (l)
        l->OnMessage(0x11, a, &b);
}

// From src/ThirdParty_Scaleform/0x00912F70_FUN_00912F70.cpp
// FUNCTION: 0x00912F70
Block* __fastcall FUN_00912F70(Context* context) {
    FUN_00917220* pool = &context->allocator->pool;
    unsigned remaining = pool->remaining;
    Block* p;
    if (remaining >= 0x1c) {
        p = (Block*)pool->current;
        pool->current += 0x1c;
        pool->remaining = remaining - 0x1c;
    } else {
        p = (Block*)pool->FUN_00917640(0x1c);
    }
    if (p) {
        p->a = 0; p->b = 0; p->c = 0;
        FUN_0090F280((int**)&p->init);
        p->d = 0; p->e = 0; p->f = 0;
        return p;
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x00913210_FUN_00913210.cpp
// FUNCTION: 0x00913210
void Record::FUN_00913210(unsigned short a, int b, const char* c, const char* d, int e) {
    unk0C = a;
    unk00 = b;
    if (!d) d = "";
    strings.first.FUN_0090F6E0(d);
    if (!c) c = "";
    strings.second.FUN_0090F6E0(c);
    unk08 = strings.second.value + 12;
    unk04 = strings.first.value + 12;
    unk10 = e;
}

// From src/ThirdParty_Scaleform/0x00913500_FUN_00913500.cpp
// FUNCTION: 0x00913500
void __fastcall FUN_00913500(void** p)
{
    void* a = p[2];
    switch (InterlockedExchangeAdd((volatile LONG*)a + 2, -1)) case 1:
        GMemory::Free(a);
    void* b = p[1];
    switch (InterlockedExchangeAdd((volatile LONG*)b + 2, -1)) case 1:
        GMemory::Free(b);
}

// From src/ThirdParty_Scaleform/0x00913540_FUN_00913540.cpp
// FUNCTION: 0x00913540
void __fastcall FUN_00913540(char* self, void*, int value)
{
    GLock* lock = (GLock*)(self + 0x2c);
    lock->Lock();
    ListNode* node = new ListNode(value);
    ListNode* head = (ListNode*)(self + 0x24);
    node->next = head->next;
    node->prev = head;
    head->next->prev = node;
    head->next = node;
    lock->Unlock();
}

// From src/ThirdParty_Scaleform/0x00913CB0_FUN_00913CB0.cpp
// FUNCTION: 0x00913CB0
void FUN_00913CB0(void* p, int value, int extra)
{
    char* object = p ? (char*)p - 0x14 : 0;
    char* secondary = object + 0x14;
    char* base = secondary ? secondary - 0x14 : 0;
    void* iface = base + 0x14;
    if ((*(TestFn**)iface)[1](iface))
        (*(InvokeFn**)object)[1](object, 0x21, value, &extra);
}
