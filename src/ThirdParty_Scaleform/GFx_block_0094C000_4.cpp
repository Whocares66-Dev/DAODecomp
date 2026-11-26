#include <stddef.h>
#include <string.h>
#include "Command.h"  // verified class header (tools/adopt.py)
#include <intrin.h>

class GFxShapeNoStyles {
public:
    void vfunction7(int param_1, float param_2);
    void FUN_0094A7D0(int param_1, float param_2);
};

class GFxShapeBase {
public:
    char pad0[0x28]; unsigned char flags; char pad2d[3];
    GFxShapeBase(); virtual ~GFxShapeBase();
};
class GFxConstShapeWithStyles : public GFxShapeBase {
public:
    int unk30, unk34, unk38, unk3c, unk40, unk44;
    float unk48; volatile float unk4c, unk50, unk54, unk58;
    GFxConstShapeWithStyles(); virtual ~GFxConstShapeWithStyles();
};

class GFxShapeWithStyles {
public:
    int pad0[0x5c / 4];
    int field_0x5C;
    unsigned field_0x60;
    int vfunction11(unsigned* out);
};

// Rounds a buffer capacity to 4 KiB and reallocates when shrinking by more than 4 KiB.
namespace GMemory { void* __stdcall Realloc(void* ptr, unsigned int newSize); }

struct GMemoryBuffer {
    void* data;
    unsigned int capacity;
    void* Resize(unsigned int requested);
};

class GFxMovieRoot {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(void*);
    char pad04[0x34];
    int unk38;
    char pad3C[0x48];
    int unk84;
    void FUN_0094D660(int value);
};
// Stores a value and forwards the field at offset 0x38 to virtual slot 0x50.

namespace GMemory { void* __stdcall Alloc(unsigned int size); }
struct Blob44 { unsigned words[11]; void* operator new(unsigned n) { return GMemory::Alloc(n); } };
struct UnknownObject { int pad0[0x2bb]; Blob44* data; void FUN_0094D8A0(const Blob44& source); };
// Copies a 44-byte value into the stored allocation, allocating it if needed.

struct Obj { char pad[0xaec]; unsigned* data; void Copy(unsigned* out); };
// Forwards eleven words from the object buffer or a zeroed fallback word.

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct RefObj { char pad[12]; unsigned refs; __forceinline void AddRef() { refs++; } __forceinline void Release() { refs--; if (refs == 0) FUN_009802B0(); } void FUN_009802B0() throw(); };
struct FUN_009804B0Receiver { RefObj* FUN_009804B0(const char*) throw(); };
struct Context;
struct RefPtr { RefObj* p; __forceinline const RefPtr& Set(Context* context, const char* name); RefPtr() throw() : p(0) {} RefPtr(RefObj* q) throw() : p(q) { p->AddRef(); } RefPtr(const RefPtr& q) throw() : p(q.p) { p->AddRef(); } operator RefObj*() const { return p; } ~RefPtr() throw() { p->Release(); } };
struct Movie { char pad[16]; RefPtr resource; char pad14[0x228]; FUN_009804B0Receiver lookup; };
struct Context { char pad[0x78]; Movie* movie; };
__forceinline const RefPtr& RefPtr::Set(Context* context, const char* name) { Movie* movie = context->movie; p = movie->lookup.FUN_009804B0(name); p->AddRef(); _ReadWriteBarrier(); return *this; }
struct GFxSprite { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual Context* v23() throw(); void FUN_00965050(int*) throw(); void FUN_00967740(int*, RefObj**) throw(); void AddDisplayObject(int*, RefObj**, void*, int, bool, int, int, int, int) throw(); };
// Scaleform display-list command; distinct from the gameplay Command in Command.h.
struct ScaleformDisplayListCommand { int unk0; int unk4; const char* unk8; char padC[0x50]; int unk5C; int unk60; void FUN_0094D950(int*, GFxSprite*, int); };
// Executes a display-list command using its referenced resource.

struct FUN_0094DBF0_owner {
    int pad0[0x7d8 / 4];
    struct { float x, y; } values[4];
    unsigned flags;
    void SetValue(unsigned index, const float* value);
};
// Stores one of four two-float values and marks its index as initialized.

struct ScaleformObject {
    char pad0[0x7f8];
    unsigned flags;
    void* FUN_0094DB90();
    void FUN_0094DC30(unsigned index, float* values, unsigned short type, unsigned char extra);
};
struct ResultRecord { int unk0; float x, y; unsigned short type; unsigned char unkE; unsigned char extra; unsigned char unk10; };

struct Vec2 { float x, y; };
struct Item { int zero; float x, y; unsigned short unkC; unsigned char unkE; unsigned char unkF; volatile unsigned char kind; };
struct Owner {
    int pad[0x7f8 / 4];
    unsigned flags;
    Item* FUN_0094DB90();
    void FUN_0094DC90(int kind, Vec2* value, unsigned char mode);
};

struct Result { int unk0; int unk4; unsigned short unk8; unsigned char unkA; unsigned char unkB; unsigned char unkC; };
Result* FUN_0094DB90();
// Initializes the returned Scaleform record fields.

// From src/ThirdParty_Scaleform/0x0094C420_FUN_0094C420.cpp
// FUNCTION: 0x0094C420
void GFxShapeNoStyles::vfunction7(int param_1, float param_2) {
    FUN_0094A7D0(param_1, param_2);
}

// From src/ThirdParty_Scaleform/0x0094CAA0_FUN_0094CAA0.cpp
// FUNCTION: 0x0094CAA0
GFxConstShapeWithStyles::GFxConstShapeWithStyles() {
    flags |= 0xc0;
    unk48 = 100.0f;
    unk30 = 0; unk34 = 0; unk38 = 0; unk3c = 0; unk44 = 0; unk40 = 0;
    unk4c = 0; unk50 = 0; unk54 = 0; unk58 = 0;
}

// From src/ThirdParty_Scaleform/0x0094CDB0_FUN_0094CDB0.cpp
// FUNCTION: 0x0094CDB0
int GFxShapeWithStyles::vfunction11(unsigned* out) {
    *out = field_0x60;
    if (field_0x60 > 0)
        return field_0x5C;
    return 0;
}

// From src/ThirdParty_Scaleform/0x0094D360_FUN_0094D360.cpp
// FUNCTION: 0x0094D360
void* GMemoryBuffer::Resize(unsigned int requested) {
    unsigned int newSize = (requested + 0xfffU) & 0xfffff000U;
    if (capacity < newSize)
        goto reallocate;
    if (capacity <= newSize)
        goto done;
    if (capacity - newSize <= 0x1000U)
        goto done;
reallocate:
    data = GMemory::Realloc(data, newSize);
    capacity = newSize;
done:
    return data;
}

// From src/ThirdParty_Scaleform/0x0094D660_FUN_0094D660.cpp
// FUNCTION: 0x0094D660
void GFxMovieRoot::FUN_0094D660(int value) {
    unk84 = value;
    vf20(&unk38);
}

// From src/ThirdParty_Scaleform/0x0094D8A0_FUN_0094D8A0.cpp
// FUNCTION: 0x0094D8A0
void UnknownObject::FUN_0094D8A0(const Blob44& source) {
    if (!data) data = new Blob44(source);
    else *data = source;
}

// From src/ThirdParty_Scaleform/0x0094D900_FUN_0094D900.cpp
// FUNCTION: 0x0094D900
void Obj::Copy(unsigned* out) {
    unsigned* src = data;
    unsigned local[11];
    if (src) {
        memcpy(out, src, 44);
    } else {
        *(unsigned short*)&local[10] = 0;
        memcpy(out, local, 44);
    }
}

// From src/ThirdParty_Scaleform/0x0094D950_FUN_0094D950.cpp
// FUNCTION: 0x0094D950
void ScaleformDisplayListCommand::FUN_0094D950(int* arg, GFxSprite* sprite, int value) {
 switch (unk5C) {
 case 0: { Context* context = sprite->v23(); RefPtr local = !unk8 ? context->movie->resource : RefPtr().Set(context, unk8); sprite->AddDisplayObject(arg, &local.p, &unk60, 0, unk4 != 4, value, 1, 0, 0);  break; }
 case 1: sprite->FUN_00965050(arg); return;
 case 2: { Context* context = sprite->v23(); RefPtr local = !unk8 ? context->movie->resource : RefPtr().Set(context, unk8); sprite->FUN_00967740(arg, &local.p);  break; }
 }
}

// From src/ThirdParty_Scaleform/0x0094DBF0_FUN_0094DBF0.cpp
// FUNCTION: 0x0094DBF0
void FUN_0094DBF0_owner::SetValue(unsigned index, const float* value) {
    if (index < 4) {
        flags |= 1 << index;
        values[index].x = value[0];
        values[index].y = value[1];
    }
}

// From src/ThirdParty_Scaleform/0x0094DC30_FUN_0094DC30.cpp
// FUNCTION: 0x0094DC30
void ScaleformObject::FUN_0094DC30(unsigned index, float* values, unsigned short type, unsigned char extra) {
    if (*values != 1.1754943508222875e-38f)
        flags &= ~(1u << index);
    ResultRecord* out = (ResultRecord*)FUN_0094DB90();

    volatile int* first = (volatile int*)out; *first = 0; ((volatile unsigned char*)out)[0x10] = (unsigned char)index;
    out->x = values[0];
    out->y = values[1];
    out->type = type;
    out->extra = extra;
}

// From src/ThirdParty_Scaleform/0x0094DC90_FUN_0094DC90.cpp
// FUNCTION: 0x0094DC90
void Owner::FUN_0094DC90(int kind, Vec2* value, unsigned char mode)
{
    if (value->x != 1.1754943508222875e-38f) {
        flags &= ~(1 << (kind));
    }
    Item* item = FUN_0094DB90();
    item->zero = 0;
    item->kind = (unsigned char)kind;
    item->x = value->x;
    item->y = value->y;
    item->unkE = mode;
    item->unkC = 0;
    item->unkF = 0x20;
}

// From src/ThirdParty_Scaleform/0x0094DCF0_FUN_0094DCF0.cpp
// FUNCTION: 0x0094DCF0
void __stdcall FUN_0094DCF0(unsigned short a, unsigned char b, int c, unsigned char d, unsigned char e) {
    volatile Result* p = FUN_0094DB90();
    p->unk0 = 1;
    p->unk8 = a; p->unkA = b; p->unk4 = c; p->unkB = e; p->unkC = d;
}
