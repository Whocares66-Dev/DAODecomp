#include <windows.h>

struct GMemory { static void __stdcall Free(void* ptr); };

struct RCNode { int unk0; int unk4; volatile LONG refCount; };

struct RCPtr {
    RCNode* p;
    void Assign(const RCPtr& other);
    void FUN_0090F6E0(const char* s);
};

int** __fastcall FUN_0090F280(int** p);

struct Elem {
    RCPtr name;
    int a;
    int b;
};

struct ElemArray {
    Elem* data;
    int size;
    void FUN_009116F0(int n);
    void Push(const char* s, int a, int b);
};

// Appends an element (ref-counted name, two ints) to the array.
// FUNCTION: 0x00911970
void ElemArray::Push(const char* s, int a, int b)
{
    Elem e;
    FUN_0090F280((int**)&e.name);
    e.name.FUN_0090F6E0(s);
    e.a = a;
    int n = size + 1;
    e.b = b;
    FUN_009116F0(n);
    Elem* slot = &data[n - 1];
    slot->name.Assign(e.name);
    slot->a = e.a;
    slot->b = e.b;
    RCNode* old = e.name.p;
    if (InterlockedExchangeAdd(&old->refCount, -1) - 1 == 0) {
        GMemory::Free(old);
    }
}
