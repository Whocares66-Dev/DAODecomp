#include <math.h>

class GASButtonObject {
public:
    GASButtonObject(int arg);
};
inline void* operator new(unsigned int, void* p) { return p; }
namespace GMemory { void* __stdcall Alloc(unsigned int size); }
class GASButtonCtorFunction {
public:
    GASButtonObject* vfunction13(int arg);
};

struct Event { int type; int unk4; short unk8; char unkA, unkB, unkC, unkD; };
class GFxButtonCharacter {
public:
 virtual void v0();
 virtual void v1();
 virtual void v2();
 virtual void v3();
 virtual void v4();
 virtual void v5();
 virtual void v6();
 virtual void v7();
 virtual void v8();
 virtual void v9();
 virtual void v10();
 virtual void v11();
 virtual void v12();
 virtual void v13();
 virtual void v14();
 virtual void v15();
 virtual char* vfunction17();
 virtual void v17();
 virtual void v18();
 virtual void v19();
 virtual void v20();
 virtual void v21();
 virtual void v22();
 virtual void v23();
 virtual void v24();
 virtual void v25();
 virtual void v26();
 virtual void v27();
 virtual void v28();
 virtual void v29();
 virtual void v30();
 virtual void v31();
 virtual void v32();
 virtual void v33();
 virtual void v34();
 virtual void v35();
 virtual void v36();
 virtual void v37();
 virtual void v38();
 virtual void v39();
 virtual void v40();
 virtual void v41();
 virtual void v42();
 virtual void v43();
 virtual void v44();
 virtual void v45();
 virtual void v46();
 virtual void v47();
 virtual void v48();
 virtual void v49();
 virtual void v50();
 virtual void v51();
 virtual void v52();
 virtual void v53();
 virtual void v54();
 virtual void vfunction56(Event*);
 bool FUN_009703B0(int, int);
};
// Dispatches an event when the associated state allows it.

// Propagates the "hidden/flag bit 0" state to all children, then notifies each child (vslot 15).
struct GFxChar {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual int v14();
    virtual void v15();
    char pad[0x6a - 4];
    unsigned char flags6a;
    char pad2[0xa0 - 0x6b];
    GFxChar** children;
    unsigned int childCount;
    __forceinline void SetBit(bool v) {
        if (v) flags6a |= 1;
        else flags6a &= 0xfe;
    }
    void FUN_009704E0();
};

struct Item { char pad[0x44]; unsigned char flags; char rest[3]; };
struct Data { char pad[0x14]; Item* items; unsigned count; };
struct Target { virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(); virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c(); virtual void f50(); virtual void f54(); virtual void f58(); virtual void f5c(); virtual void f60(); virtual void f64(); };
struct GFxUnknown { char pad[0x98]; Data* data; char pad9c[4]; Target** targets; char pada4[0x10]; int mode; void FUN_00970900(int); };
// Updates targets whose flags differ between the current and requested modes.

struct GMatrix2D {
    float a,b,c,d,e,f;
    void SetIdentity();
    GMatrix2D& Prepend(const GMatrix2D&);
};
struct Rect { float a,b,c,d; };
struct Node {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void f8(); virtual void f9(); virtual void f10();
    virtual Rect* GetBounds(Rect*, const GMatrix2D&);
    char pad[0x44]; GMatrix2D matrix;
};
struct Context { char pad[0xa0]; Node** nodes; };
// Initializes the output bounds and computes transformed bounds for the selected entry.

struct Value009724F0 {
    int unk0;
    short unk4;
    char unk6, unk7, unk8, unk9, unkA, unkB;
    int FUN_009724F0(const Value009724F0& other);
};
// Compares the twelve-byte value field by field.

// Stand-in for the object: a 12-bit value at +4, a flag byte at +6 (0x10 = scale by 1/16).
struct SfxStub {
    char pad0[4];
    unsigned short value;
    unsigned char flags;
};

// Returns the 12-bit value as a float, divided by 16 when flags & 0x10 is set.

struct Stub9DBE60 {
    int unk0; unsigned unk4, unk8;
    bool Check() const;
    void FUN_009DC3F0(unsigned);
};
struct Entry { int unk0; unsigned short unk4; unsigned short unk6; };
struct FUN_00973DE0_Type {
    Entry *unk0, *unk4;
    int unk8;
    Stub9DBE60 unkC;
    char pad18[0x40];
    unsigned unk58;
    void FUN_009B0550();
    void FUN_009725B0();
};
// Advances the current entry and updates the stream offset.

struct Matrix { float a,b,c,d,e,f; };
struct FUN_009728A0 { char pad0[0x9dc]; float angle; char pad1[4]; float one0, tangent0, zero, tangent1, one1, zero1; void Init(float); };
// Sets the angle and builds a shear matrix from its tangent.

namespace GMemory { void* __stdcall Alloc(unsigned int size); }

struct Pool {
    void* first;
    void* blocks;
    unsigned int used;
    void* freeList;
};

// Pops a free slot, advances through the current block, or allocates a new block.

// From src/ThirdParty_Scaleform/0x00970090_FUN_00970090.cpp
// FUNCTION: 0x00970090
GASButtonObject* GASButtonCtorFunction::vfunction13(int arg)
{
    GASButtonObject* p = (GASButtonObject*)GMemory::Alloc(0x38);
    if (p) {
        *(unsigned int*)((char*)p + 4) = 0x56471e89;
        *(unsigned int*)((char*)p + 8) = 0x9fe1234a;
        return new (p) GASButtonObject(arg);
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x009703B0_FUN_009703B0.cpp
// FUNCTION: 0x009703B0
bool GFxButtonCharacter::FUN_009703B0(int, int) {
 char* state = vfunction17();
 if (state[0xab4] && state[0xae6] != 1) {
 Event e; e.unk4=0; e.unk8=0; e.unkA=0; e.unkC=0; e.unkD=0; e.type=0x4000; e.unkB=-1; vfunction56(&e);
 }
 return true;
}

// From src/ThirdParty_Scaleform/0x009704E0_FUN_009704E0.cpp
// FUNCTION: 0x009704E0
void GFxChar::FUN_009704E0()
{
    bool b = v14() != 0;
    if ((flags6a & 1) || !b) {
        for (unsigned int i = 0; i < childCount; i++) {
            GFxChar* c = children[i];
            if (c) {
                c->SetBit((flags6a & 1) || b);
                c->v15();
            }
        }
    }
}

// From src/ThirdParty_Scaleform/0x00970900_FUN_00970900.cpp
// FUNCTION: 0x00970900
void GFxUnknown::FUN_00970900(int mode2) {
    for (unsigned i = 0; i < data->count; ++i) {
        Item* item = &data->items[i];
        unsigned char flags;
        switch (mode) { case 0: goto mode0; case 1: goto mode1; case 2: goto mode2label; default: goto next; }
    mode2label:
        flags = item->flags;
        if (!(flags & 4)) goto next;
        if (mode2 == 0) { if (flags & 8) goto next; goto update; }
        if (mode2 == 1) { if (flags & 2) goto next; goto update; }
        if (mode2 != 2) goto update;
        goto next;
    mode1:
        flags = item->flags;
        if (!(flags & 2)) goto next;
        if (mode2 == 0) { if (flags & 8) goto next; goto update; }
        if (mode2 == 1) goto next;
        if (mode2 != 2) goto update;
        if (!(flags & 4)) goto update;
        goto next;
    mode0:
        flags = item->flags;
        if (!(flags & 8)) goto next;
        if (mode2 == 0) goto next;
        if (mode2 == 1) { if (flags & 2) goto next; goto update; }
        if (mode2 != 2) goto update;
        if (flags & 4) goto next;
    update:
        targets[i]->f64();
    next:;
    }
}

// From src/ThirdParty_Scaleform/0x00970E90_FUN_00970E90.cpp
// FUNCTION: 0x00970E90
Rect* __fastcall FUN_00970E90(Context* self, void*, Rect* out, const GMatrix2D* input, int index) {
    out->a = 0.0f; out->b = 0.0f; out->c = 0.0f; out->d = 0.0f;
    GMatrix2D matrix;
    matrix.SetIdentity();
    if (self->nodes[index]) {
        matrix.a = input->a; matrix.b = input->b; matrix.c = input->c; matrix.d = input->d; matrix.e = input->e; matrix.f = input->f;
        matrix.Prepend(self->nodes[index]->matrix);
        Rect result; Rect* bounds = self->nodes[index]->GetBounds(&result, matrix);
        out->a = bounds->a; out->b = bounds->b; out->c = bounds->c; out->d = bounds->d;
    }
    return out;
}

// From src/ThirdParty_Scaleform/0x009724F0_FUN_009724F0.cpp
// FUNCTION: 0x009724F0
int Value009724F0::FUN_009724F0(const Value009724F0& other) {
    if (unk0 == other.unk0 && unk4 == other.unk4 && unk6 == other.unk6 && unk7 == other.unk7 && unk8 == other.unk8 && unk9 == other.unk9 && unkA == other.unkA && unkB == other.unkB)
        return 1;
    return 0;
}

// From src/ThirdParty_Scaleform/0x00972550_FUN_00972550.cpp
// FUNCTION: 0x00972550
float __fastcall FUN_00972550(SfxStub* self)
{
    unsigned int v = self->value & 0xfff;
    if ((self->flags & 0x10) == 0)
        return (float)v;
    float f = (float)v;
    float r = (float)((double)f * 0.0625);
    return r;
}

// From src/ThirdParty_Scaleform/0x009725B0_FUN_009725B0.cpp
// FUNCTION: 0x009725B0
void FUN_00973DE0_Type::FUN_009725B0() {
    Entry* p = unk0;
    if (p && p < unk4) {
        if (!unk58) unk58 = p->unk4 >> 12;
        unk0 = ++p;
        if ((p->unk4 & 0xf000) > 0 && unk58 > 0 && !unkC.Check()) {
            unkC.FUN_009DC3F0(unk58);
            unk58 = 0;
        }
        FUN_009B0550();
    }
}

// From src/ThirdParty_Scaleform/0x00972610_FUN_00972610.cpp
// FUNCTION: 0x00972610
float __fastcall FUN_00972610(unsigned int* p)
{
    unsigned char flag = (unsigned char)(*p >> 31);
    float value;
    if (flag & 1)
        value = (float)*(unsigned short*)((char*)p + 0x1a);
    else
        value = (float)*(unsigned short*)((char*)p + 0x26);
    return value;
}

// From src/ThirdParty_Scaleform/0x009728A0_FUN_009728A0.cpp
// FUNCTION: 0x009728A0
void FUN_009728A0::Init(float value) {
 angle = value;
 volatile Matrix tmp;
 tmp.b = (float)tan(-value);
 value = (float)tan(0.0);
 tmp.d = value;
 one0=1.0f; tangent0=tmp.b; zero=0.0f; tangent1=tmp.d; one1=1.0f; zero1=0.0f;
}

// From src/ThirdParty_Scaleform/0x00972AF0_FUN_00972AF0.cpp
// FUNCTION: 0x00972AF0
void* __fastcall FUN_00972AF0(Pool* pool)
{
    void* result = pool->freeList;
    if (result != 0) {
        pool->freeList = *(void**)((char*)result + 4);
        return result;
    }
    if (pool->used < 0x7f) {
        return (char*)pool->blocks + pool->used++ * 16;
    }
    result = GMemory::Alloc(0x7f4);
    *(void**)((char*)result + 0x7f0) = 0;
    if (pool->blocks != 0) {
        *(void**)((char*)pool->blocks + 0x7f0) = result;
        pool->used = 1;
        pool->blocks = result;
        return result;
    }
    pool->first = result;
    pool->used = 1;
    pool->blocks = result;
    return result;
}
