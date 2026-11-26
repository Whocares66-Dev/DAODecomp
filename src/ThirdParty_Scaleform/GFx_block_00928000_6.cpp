#include <windows.h>
#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct Data { unsigned length, capacity; volatile long refs; };
struct Object { Data* data; Object* FUN_0090F2A0(const char*); };
struct Callback;
struct CallbackVtable { void (__fastcall *add)(Callback*); void (__fastcall *release)(Callback*, int); };
struct Callback { int unk0, unk4; CallbackVtable* unk8; };
struct Pair { Object* first; Callback** second; };
struct Table { int unk0; void FUN_00928730(Pair*); };
struct Owner { char pad0[0xf0]; Table* unkF0; void FUN_00928FD0(const char*, Callback*); };
// Associates a string with a reference-counted callback.

class RefObj { public: int a,b,c,refs; void FUN_009802B0(); };
class RefCountedStringManager { public: int* FUN_0091FA10(int*, const char*); char pad[0x78]; };
class Value { public: unsigned char type; unsigned char pad1; unsigned short pad2; int pad[3]; bool FUN_00982F20(RefCountedStringManager*); void FUN_00983360(); };
struct Obj { char pad[0x10]; char object[sizeof(GASObjectInterface)]; };
struct State { char pad[0x64]; unsigned char flag : 1; };
struct Data9C { char pad[0x11c]; State* state; };
struct Data98 { char pad[0x50]; unsigned char flags; };
class GFxEditTextCharacter { public:
 virtual void f0(); virtual void f1(); virtual void f2(); virtual bool f3();
 virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19(); virtual void f20(); virtual void f21(); virtual RefCountedStringManager* f22();
 char pad[0x6c]; Obj* obj; char pad74[0x18]; unsigned short flags; char pad8e[0xa]; Data98* data98; Data9C* data9c;
 bool FUN_0092AE50();
};
struct FlagWord { unsigned short value; };
__forceinline int flagtest(FlagWord x) { x.value &= 0x60; if(x.value && x.value!=0x60) return 1; return 0; }
// Tests whether this character is tab enabled.

class ScaleformObject {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual ScaleformObject* vf40();
    char pad04[0x98];
    ScaleformObject* unk9C;
    char padA0[0x7c];
    ScaleformObject* unk11C;
    char pad120[0x8aa];
    bool unk9CA;
    void FUN_00998740(bool, bool);
    void FUN_0092B0B0(bool, bool);
};
// Updates the associated object and marks the virtual result dirty.

struct GFxThing { char pad[0x131]; unsigned char unk131; void FUN_0092B5B0(float value); };
// Scales and rounds a float, clamps it to 255, and stores the result.

namespace GMemory { void __stdcall Free(void* ptr); }

struct Node;
struct NodeVt {
    void (__fastcall *f0)(Node* n);
    void (__fastcall *f1)(Node* n, int a);
};
struct Node {
    int unk0;
    int unk4;
    NodeVt* vt;
};
struct RefBlock {
    int refCount;
    char flag;
};

struct Holder {
    char pad[0xac4];
    RefBlock* block;
    Node* node;
    bool Check(Node* other);
};

// Drops an unflagged ref block, then finalises the node and compares it to other.

// From src/ThirdParty_Scaleform/0x00928FD0_FUN_00928FD0.cpp
// FUNCTION: 0x00928FD0
void Owner::FUN_00928FD0(const char* name, Callback* callback) {
    if (!unkF0) {
        Table* p = (Table*)GMemory::Alloc(4);
        if (p) p->unk0 = 0;
        else p = 0;
        unkF0 = p;
    }
    Callback* saved = callback;
    if (saved) { _ReadWriteBarrier(); saved->unk8->add(saved); }
    Callback* local = saved;
    Object* str = (Object*)&callback;
    str->FUN_0090F2A0(name);
    Pair pair = { str, &local };
    unkF0->FUN_00928730(&pair);
    Data* data = str->data;
    if (InterlockedExchangeAdd(&data->refs, -1) - 1 == 0) GMemory::Free(data);
    if (local) local->unk8->release(local, 0);
}

// From src/ThirdParty_Scaleform/0x0092AE50_FUN_0092AE50.cpp
// FUNCTION: 0x0092AE50
bool GFxEditTextCharacter::FUN_0092AE50() {
 if (f3()) {
 unsigned char disabled = data9c->state ? data9c->state->flag : (data98->flags >> 3) & 1;
 if (!disabled) {
 Obj* p;
 if (!(flags & 0x60) && (p = obj)) {
   Value value; value.type = disabled;
   RefCountedStringManager* manager = f22();
   int str;
   bool found = ((GASObjectInterface*)p->object)->vf13((GASEnvironment*)((char*)manager + 0x78), (char*)manager->FUN_0091FA10(&str, "tabEnabled"), (GASValue*)&value);
   RefObj* ref = (RefObj*)str;
   if (--ref->refs == 0) ref->FUN_009802B0();
   if (found) { bool result = value.FUN_00982F20(manager); if (value.type >= 5) value.FUN_00983360(); return result; }
   if (value.type >= 5) value.FUN_00983360();
 }
 FlagWord x; x.value=*(volatile unsigned short*)&flags; return !(unsigned char)flagtest(x);
 }
 }
 return false;
}

// From src/ThirdParty_Scaleform/0x0092B0B0_FUN_0092B0B0.cpp
// FUNCTION: 0x0092B0B0
void ScaleformObject::FUN_0092B0B0(bool first, bool second) {
    if (unk9C->unk11C) {
        unk9C->unk11C->FUN_00998740(first, second);
        ScaleformObject* result = vf40();
        if (result) result->unk9CA = true;
    }
}

// From src/ThirdParty_Scaleform/0x0092B5B0_FUN_0092B5B0.cpp
// FUNCTION: 0x0092B5B0
void GFxThing::FUN_0092B5B0(float value) {
    unsigned long rounded = (unsigned long)(value * 16.0 + 0.5);
    if (rounded >= 0xff) rounded = 0xff;
    unk131 = (unsigned char)rounded;
}

// From src/ThirdParty_Scaleform/0x0092B830_FUN_0092B830.cpp
// FUNCTION: 0x0092B830
bool Holder::Check(Node* other)
{
    if (node != 0 && block->flag == 0) {
        RefBlock* b = block;
        if (b != 0) {
            if (--b->refCount == 0)
                GMemory::Free(b);
        }
        block = 0;
        node = 0;
    }
    Node* n = node;
    if (n != 0) {
        n->vt->f0(n);
        n->vt->f0(n);
        n->vt->f1(n, 0);
    }
    bool r = (n == other);
    if (n != 0)
        n->vt->f1(n, 0);
    return r;
}
