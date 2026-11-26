#include "gfx/GMemory.h"
#include "GFxResource.h"  // verified class header (tools/adopt.py)
#include <windows.h>
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)

struct Entry { int* ptr; int unk4; };
struct ArrayData { Entry* data; unsigned unk4, unk8; void FUN_00924580(unsigned); void FUN_00933B10(unsigned);
    __forceinline void ReserveZero(unsigned requested) {
        unsigned flags = unk8 >> 30;
        if (flags) {
            if ((unsigned char)(flags >> 1) & 1) {
                if (requested < (unk8 & 0x3fffffff)) return;
            }
            if (flags & 1) return;
        }
        (volatile unsigned&)unk8 = unk8 & 0xc0000000;
        Entry* ptr = (Entry* volatile&)data;
        if (ptr) GMemory::Free(ptr);
        data = 0;
    } };
// Resizes an array and releases removed reference-counted entries.

int** __fastcall FUN_0090F280(int**) throw();
class __declspec(novtable) GFxCharacterDef : public GFxResource {
public:
 volatile int unkC;
 GFxCharacterDef() : unkC(0x40000) {}
};
class GFxEditTextCharacterDef : public GFxCharacterDef {
public:
 virtual ~GFxEditTextCharacterDef() throw();
 virtual UInt GetResourceTypeCode() const;
 int unk10, unk14, unk18;
 float unk1C, unk20, unk24, unk28, unk2C;
 unsigned char unk30, unk31, unk32, unk33;
 int unk34;
 float unk38, unk3C, unk40, unk44;
 int* unk48; int* unk4C; short unk50; int unk54;
 GFxEditTextCharacterDef();
};
// Initializes an edit text character definition.

struct Ref { int pad[3]; volatile int count; void FUN_009802B0(); };
struct Value { unsigned char type; void FUN_00983360(); };
struct Embedded { int unk0; int unk4; int unk8; Value value; void FUN_00980BF0(); };
struct Owner { int unk0; Ref* ref; Embedded state; };
// For the object cleanup: destroys the embedded value, releases its ref, and marks it invalid.

void __fastcall FUN_00924950(void*);
struct RefData { int unk0, unk4; LONG refs; };
struct CallData { int unk0, unk4; void (__fastcall **unk8)(CallData*, int); };
struct RefPtr { RefData* p; ~RefPtr() throw() { RefData* q = p; if (InterlockedExchangeAdd(&q->refs, -1) - 1 == 0) GMemory::Free(q); } };
struct CallPtr { CallData* p; ~CallPtr() throw() { if (p) p->unk8[1](p, 0); } };
struct OtherPtr { void* p; ~OtherPtr() throw() { if (p) FUN_00924950(p); } };
class GFxTextFormat : public GRefCountBaseImpl {
public:
    RefPtr unk10;
    RefPtr unk14;
    CallPtr unk18;
    OtherPtr unk1C;
    virtual ~GFxTextFormat() throw();
};
// Releases the format's referenced resources.

// From src/ThirdParty_Scaleform/0x00924580_FUN_00924580.cpp
// FUNCTION: 0x00924580
void ArrayData::FUN_00924580(unsigned count) {
    const unsigned old = unk4;
    unk4 = count;
    for (unsigned i = count; i < old; ++i) {
        Entry* __restrict e = &data[i]; int* p = e->ptr;
        if (p && --*p == 0) GMemory::Free(p);
    }
    unsigned packed = unk8;
    unsigned capacity = packed & 0x3fffffff;
    if (!count) {
        ReserveZero(count);
    } else if (unk4 > capacity || unk4 <= (capacity >> 1)) {
        FUN_00933B10((unk4 >> 2) + unk4);
    }
    for (unsigned i = old; i < count; ++i) {
        Entry* p = &data[i];
        if (p) { p->ptr = 0; p->unk4 = 0; }
    }
}

// From src/ThirdParty_Scaleform/0x009249B0_FUN_009249B0.cpp
// FUNCTION: 0x009249B0
GFxEditTextCharacterDef::GFxEditTextCharacterDef() : unk10(0), unk14(0), unk18(0) {
 *(volatile float*)&unk2C=1.0f; unk38=0.0f; unk34=0; unk3C=0.0f; unk40=0.0f; unk44=0.0f;
 FUN_0090F280(&unk48); FUN_0090F280(&unk4C);
 unk50=0; unk54=0; unk32=0; unk31=0; unk30=0; unk33=255;
 *(volatile float*)&unk1C=0.0f; *(volatile float*)&unk20=0.0f; float zero=0.0f; float x=zero+zero; unk24=x; unk28=x;
}

// From src/ThirdParty_Scaleform/0x009252B0_FUN_009252B0.cpp
// FUNCTION: 0x009252B0
void __fastcall FUN_009252B0(Owner* self)
{
    Embedded* p = &self->state;
    if (p->value.type >= 5)
        p->value.FUN_00983360();
    p->FUN_00980BF0();
    Ref* ref = self->ref;
    if (--ref->count == 0)
        ref->FUN_009802B0();
    self->unk0 = -2;
}

// From src/ThirdParty_Scaleform/0x00925640_FUN_00925640.cpp
// FUNCTION: 0x00925640
GFxTextFormat::~GFxTextFormat() throw() {}
