#include <intrin.h>
#include <stdlib.h>
#include <string.h>

struct FaceFXInitData {
    int unk0;
    unsigned char unk4;
    int unk8;
    FaceFXInitData();
};

struct Node { void* unk0; unsigned unk4; char unk8, unk9; char padA[2]; Node* unkC; };
struct State { void* unk0; char unk4; char pad5[3]; Node* unk8; };
extern void (__cdecl *DAT_00C3FC60)(void*, unsigned);
// Releases a linked list and clears its owning state.

__forceinline void Initialize(unsigned char* p, int stride, unsigned char count) {
    unsigned char i = 0;
    if (count) do {
        ++i;
        *p = i;
        p += stride;
    } while (i != count);
}
extern void* (__cdecl *DAT_00C3FC58)(unsigned);
struct FxStorage {
    unsigned char* data;
    unsigned size;
    unsigned char unk8, unk9;
    void FUN_00A08540(int stride, unsigned char count);
};
// Allocates a buffer and initializes the first byte of each element.

namespace OC3Ent { namespace Face {
struct FxName {
    int** name;
    static int** NullName;
    FxName();
};
}}

struct FaceFXRefCount { int unk0; int count; };
struct FaceFXRefObject { FaceFXRefCount* refCount; };
struct FaceFXRefPtr {
    FaceFXRefObject* ptr;
    FaceFXRefPtr(const FaceFXRefPtr& other);
};

// Copies the pointer and increments its reference count when non-null.

struct Interface {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4(int, int);
    virtual void f5(int, int);
};
struct Data { Interface* object; int type; int unk8; bool enabled; };
// Dispatches two arguments to one of two virtual methods when enabled.

namespace OC3Ent { namespace Face { void* __cdecl FxAlloc(unsigned int); } }
struct FaceText { char* data; unsigned int capacity; unsigned int length; FaceText& FUN_00A08C90(const FaceText& src); };
// Copies the source buffer and appends its terminator.

struct Reader { unsigned words[3]; void FUN_00A08C90(unsigned*); };
namespace OC3Ent { namespace Face { void FxFree(unsigned, unsigned); } }
struct FxBuffer {
    volatile unsigned data;
    unsigned size;
    unsigned capacity;
    FxBuffer* FUN_00A08CF0(unsigned* input);
};
// Replaces the buffer contents with a newly read copy and frees the old contents.

#pragma function(memcmp)
namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
void __cdecl FxFree(void*, unsigned int);
} }
struct FxStringData { char* data; unsigned int capacity; unsigned int size; };
// Compares the contents of two lazily allocated strings.

#pragma function(memcmp)
namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
void __cdecl FxFree(void*, unsigned int);
}}
// Compares a counted string with a null-terminated string.

// From src/ThirdParty_FaceFX/0x00A084C0_FUN_00A084C0.cpp
// FUNCTION: 0x00A084C0
void* __cdecl operator_newDebug(unsigned int size)
{
    void* p = ::operator new(size);
    _ReadWriteBarrier();
    return p;
}

// From src/ThirdParty_FaceFX/0x00A084D0_FUN_00A084D0.cpp
// FUNCTION: 0x00A084D0
void FUN_00A084D0(void* p, void* unused) { free(p); }

// From src/ThirdParty_FaceFX/0x00A084E0_FUN_00A084E0.cpp
// FUNCTION: 0x00A084E0
FaceFXInitData::FaceFXInitData()
{
    unk0 = 0;
    unk4 = 0;
    unk8 = 0;
}

// From src/ThirdParty_FaceFX/0x00A084F0_FUN_00A084F0.cpp
// FUNCTION: 0x00A084F0
void __fastcall FUN_00A084F0(State* state) {
    Node* node = state->unk8;
    while (node) {
        DAT_00C3FC60(node->unk0, node->unk4);
        node->unk0 = 0;
        node->unk4 = 0;
        node->unk8 = 0;
        node->unk9 = 0;
        Node* old = node;
        node = node->unkC;
        DAT_00C3FC60(old, 16);
    }
    state->unk8 = 0;
    state->unk0 = 0;
    state->unk4 = 0;
}

// From src/ThirdParty_FaceFX/0x00A08540_FUN_00A08540.cpp
// FUNCTION: 0x00A08540
void FxStorage::FUN_00A08540(int stride, unsigned char count) {
    size = count * stride;
    data = (unsigned char*)DAT_00C3FC58(size);
    unk8 = 0;
    unk9 = count;
    Initialize(data, stride, count);
}

// From src/ThirdParty_FaceFX/0x00A08BA0_FUN_00A08BA0.cpp
// FUNCTION: 0x00A08BA0
OC3Ent::Face::FxName::FxName() {
    name = 0;
    name = OC3Ent::Face::FxName::NullName;
    if (name) {
        ++*reinterpret_cast<int*>((char*)*name + 4);
    }
}

// From src/ThirdParty_FaceFX/0x00A08BC0_FUN_00A08BC0.cpp
// FUNCTION: 0x00A08BC0
FaceFXRefPtr::FaceFXRefPtr(const FaceFXRefPtr& other) : ptr(other.ptr)
{
    if (ptr)
        ++ptr->refCount->count;
}

// From src/ThirdParty_FaceFX/0x00A08C00_FUN_00A08C00.cpp
// FUNCTION: 0x00A08C00
void __fastcall FUN_00A08C00(Data* p, void*, int a, int b) { if (!p->enabled) return; bool special = p->type == 4 || p->type == 2 || p->type == 3; if (special) p->object->f5(a,b); else p->object->f4(a,b); }

// From src/ThirdParty_FaceFX/0x00A08C90_FUN_00A08C90.cpp
// FUNCTION: 0x00A08C90
FaceText& FaceText::FUN_00A08C90(const FaceText& src) {
    unsigned int n = src.length;
    char* p;
    if (n == 0) p = 0;
    else {
        ++n;
        if (n == 0) p = 0;
        else p = (char*)OC3Ent::Face::FxAlloc(n);
    }
    data = p; capacity = n; length = 0;
    memcpy(data, src.data, src.length);
    length = src.length;
    if (length) data[length] = 0;
    return *this;
}

// From src/ThirdParty_FaceFX/0x00A08CF0_FUN_00A08CF0.cpp
// FUNCTION: 0x00A08CF0
FxBuffer* FxBuffer::FUN_00A08CF0(unsigned* input) {
    Reader local;
    local.FUN_00A08C90(input);
    unsigned oldData = data;
    data = local.words[0];
    unsigned oldSize = size;
    size = local.words[1];
    capacity = local.words[2];
    OC3Ent::Face::FxFree(oldData, oldSize);
    return this;
}

// From src/ThirdParty_FaceFX/0x00A08D30_FUN_00A08D30.cpp
// FUNCTION: 0x00A08D30
bool __cdecl FUN_00A08D30(FxStringData* a, FxStringData* b) {
    unsigned int count = a->size;
    if (count == b->size) {
        if (!b->data) {
            char* p = (char*)OC3Ent::Face::FxAlloc(16);
            char* old = b->data;
            b->data = p;
            unsigned int capacity = b->capacity;
            b->capacity = 16;
            (volatile unsigned&)b->size = 0;
            OC3Ent::Face::FxFree(old, capacity);
        }
        b->data[b->size] = 0;
        char* data = b->data;
        if (!a->data) {
            char* p = (char*)OC3Ent::Face::FxAlloc(16);
            char* old = a->data;
            a->data = p;
            unsigned int capacity = a->capacity;
            a->capacity = 16;
            (volatile unsigned&)a->size = 0;
            OC3Ent::Face::FxFree(old, capacity);
        }
        a->data[a->size] = 0;
        return !memcmp(a->data, data, (volatile unsigned&)count);
    }
    return false;
}

// From src/ThirdParty_FaceFX/0x00A08DE0_FUN_00A08DE0.cpp
// FUNCTION: 0x00A08DE0
bool __cdecl FUN_00A08DE0(unsigned int* value, const char* text)
{
    if (text && value[2] == strlen(text)) {
        unsigned int count = value[2];
        if (!value[0]) {
            void* p = OC3Ent::Face::FxAlloc(16);
            void* old = (void*)value[0];
            value[0] = (unsigned int)p;
            unsigned int size = value[1];
            ((volatile unsigned*)value)[1] = 16;
            ((volatile unsigned*)value)[2] = 0;
            OC3Ent::Face::FxFree(old, size);
        }
        ((char*)value[0])[value[2]] = 0;
        return memcmp((void*)value[0], text, count) == 0;
    }
    return false;
}
