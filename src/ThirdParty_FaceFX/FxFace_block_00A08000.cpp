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

// From src/ThirdParty_FaceFX/0x00A08C00_FUN_00A08C00.cpp
// FUNCTION: 0x00A08C00
void __fastcall FUN_00A08C00(Data* p, void*, int a, int b) { if (!p->enabled) return; bool special = p->type == 4 || p->type == 2 || p->type == 3; if (special) p->object->f5(a,b); else p->object->f4(a,b); }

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
