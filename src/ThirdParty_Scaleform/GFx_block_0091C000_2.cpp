#include "GRefCountBase.h"
#include "GFxResource.h"
#include <new>
#include "GRenderer.h"
#include "GFxPlaceObject2.h"  // verified class header (tools/adopt.py)
#include "gfx/GMemory.h"
#include <string.h>

void FUN_00983360();

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)


struct Key {
    unsigned value;
    __forceinline Key(unsigned v) : value(v) {}
};

class GFxShapeWithStyles {
public:
    GFxShapeWithStyles(unsigned flags);
    void FUN_0094CF30(GFxResource* image, int bitmapMode);
    char pad0[0x88];
};

class __declspec(novtable) GFxCharacterDef : public GFxResource {
public:
    Key unkC;
    __forceinline GFxCharacterDef() throw() : unkC(0x40000) {
        _ReadWriteBarrier();
    }
};

class __declspec(novtable) GFxShapeBaseCharacterDef : public GFxCharacterDef {};

class GFxShapeCharacterDef : public GFxShapeBaseCharacterDef {
public:
    GFxShapeWithStyles shape;
    virtual UInt GetResourceTypeCode() const;
    __forceinline GFxShapeCharacterDef() throw() : shape(0x1fe2) {}
    static __forceinline void* operator new(unsigned bytes) throw() {
        return GMemory::Alloc(bytes);
    }
    void FUN_0094D0A0(GFxResource* image, int bitmapMode);
};

void GFxShapeCharacterDef::FUN_0094D0A0(GFxResource* image, int bitmapMode) {
    shape.FUN_0094CF30(image, bitmapMode);
}


struct PlacementValues {
    GRenderer::Cxform color;
    GMatrix2D matrix;
    unsigned unk38;
    float unk3C;
    int unk40;
    Key unk44;
    unsigned short unk48;
    unsigned char unk4A, unk4B;
    GFxPlaceObject2::Ref* unk4C;

    PlacementValues(Key id, int depth, bool flag, const GRenderer::Cxform& color,
                    bool useMatrix, const GMatrix2D& matrix, float ratio,
                    unsigned short clipDepth, int finalValue);
    __forceinline void ClearReference() {
        if (unk4C) unk4C->vt->release(unk4C, 0);
    }
};

struct __declspec(novtable) ImagePlacement : GFxPlaceObject2 {
    __forceinline ImagePlacement() throw() {}
    void FUN_009536C0(const PlacementValues& values);
};

struct PlacementBlock {
    GFxPlaceObject2* tag;
    ImagePlacement placement;
};

class ArrayData {
public:
    struct Frame {
        PlacementBlock* tags;
        unsigned count;
    }* data;
    unsigned size, capacity;
    void FUN_004172D0(unsigned count);
};

class FUN_00917220 {
public:
    unsigned unk0, unk4;
    unsigned* head;
    unsigned* Add(unsigned size);
};

class GFxMovieDataDef {
public:
    class LoadTaskData {
    public:
        char pad0[0x10];
        FUN_00917220 allocator;
        char pad1C[8];
        int unk24;
        char pad28[0x18];
        unsigned unk40;
        char pad44[0xa0];
        GLock lock;
        ArrayData frames, initActions;
        int unk110;
        void FUN_0091BB70(Key id, GFxResource* resource);
        void FUN_00917260(int first, int second);
        void FUN_0091C750(int source, GFxResource* image, int bitmapMode);
    };
};

// Registers the image and its shape and places the shape in the first frame.

struct Interface { virtual void unused(); virtual bool call(int); };
struct Object { int pad[8]; Interface* target; bool FUN_0091DDF0(int arg); };
// Returns whether the wrapped object's virtual operation succeeds.

class Waiter { public: void FUN_00918AE0(int arg); };
struct Data { char pad0[0x14]; int unk14; int unk18; char pad1c[0x14]; int unk30; };
class FUN_00913F80_Class { public: bool FUN_00913F80(int, int, int, int, int); };
class FUN_0091DE30_Class {
public:
    char pad0[0x18]; Data* unk18;
    char pad1c[0x0c]; Waiter* unk28;
    char pad2c[4]; FUN_00913F80_Class unk30;
    char pad31[0x243]; int unk274;
    bool FUN_0091DE30(int arg);
};
// Calls the embedded operation and notifies the waiter when it succeeds.

__forceinline bool Flag(long f, unsigned b) { union { long value; unsigned bits; } u; u.value=f; return ((u.bits >> b) & 1) != 0; }
struct Entry { virtual void Release(int); };
struct Array { Entry** data; unsigned size; unsigned capacity; };
struct FUN_0091E970_context {
    char pad[0x2ec];
    Array a, b, c;
    void FUN_0091E970();
};
// Releases entries and clears three arrays.

struct TextRef {
    const char** value;
    bool FUN_0091F920(const char* other);
};
// Compares the referenced string with another string.

struct RefCounted { int pad[3]; volatile int refs; void FUN_009802B0(); };
struct Holder { RefCounted* value; void FUN_0091F970(RefCounted* value); };

struct RefThing { unsigned char state; int* ptr; void f(int**); };
void FUN_00983360();

void FUN_00983360();

#pragma pack(push, 1)
class FUN_0091F9D0_type {
public:
    unsigned char tag;
    unsigned char unk1;
    unsigned char unk2;
    unsigned char unk3;
    double value;
    void Set(double input);
};
#pragma pack(pop)

struct ScaleformUnknown {
    void FUN_0091F9F0(unsigned char value);
    void FUN_00983360();
    unsigned char unk0;
    unsigned char pad1[3];
    unsigned char unk4;
};

struct StringRef { int pad[3]; int refs; };
struct Store { StringRef* FUN_00980310(const char* text, int length, int flags); };
struct RefCountedStringManager { int pad0[30]; volatile int unk78; int* FUN_0091FA10(int* out, const char* text); };
// Creates a counted string from the supplied text.

struct FUN_0091FAC0 { int unk0; unsigned unk4; unsigned f(unsigned value); };

// From src/ThirdParty_Scaleform/0x0091C750_FUN_0091C750.cpp
// FUNCTION: 0x0091C750
void GFxMovieDataDef::LoadTaskData::FUN_0091C750(int source, GFxResource* image, int bitmapMode) {
    unk24 = source;
    FUN_0091BB70(0, image);
    GFxShapeCharacterDef* shape = new GFxShapeCharacterDef;
    shape->FUN_0094D0A0(image, bitmapMode);
    Key* id = reinterpret_cast<Key*>(reinterpret_cast<ULONG_PTR>(shape) + offsetof(GFxShapeCharacterDef, unkC));
    *id = 1;
    FUN_0091BB70(1, shape);

    lock.Lock();
    const unsigned count = unk40;
    ArrayData* first = &frames;
    first->FUN_004172D0(count);
    const unsigned initActionCount = unk40;
    initActions.FUN_004172D0(initActionCount);
    unk110 = 0;
    PlacementBlock* block = reinterpret_cast<PlacementBlock*>(allocator.Add(sizeof(PlacementBlock)));
    if (block) {
        ImagePlacement* place = &block->placement;
        if (place) new(place) ImagePlacement;
        GMatrix2D matrix;
        PlacementValues values(1, 1, false, GRenderer::Cxform(), true, matrix, 0.0f, 0, 0);
        place->FUN_009536C0(values);
        block->tag = place;
        first->data[0].tags = block;
        first->data[0].count = 1;
        values.ClearReference();
    }
    lock.Unlock();
    FUN_00917260(unk40, 2);
    if (shape) shape->Release();
}

// From src/ThirdParty_Scaleform/0x0091DDF0_FUN_0091DDF0.cpp
// FUNCTION: 0x0091DDF0
bool Object::FUN_0091DDF0(int arg) {
    Interface* p = target;
    if (!p) return false;
    return p->call(arg) ? true : false;
}

// From src/ThirdParty_Scaleform/0x0091DE30_FUN_0091DE30.cpp
// FUNCTION: 0x0091DE30
bool FUN_0091DE30_Class::FUN_0091DE30(int arg) {
    Data* p = unk18;
    int z = p->unk18; int y = p->unk30; int x = p->unk14;
    if (!unk30.FUN_00913F80(arg, x, y, z, 1)) return false;
    unk28->FUN_00918AE0((int)&unk274);
    return true;
}

// From src/ThirdParty_Scaleform/0x0091E970_FUN_0091E970.cpp
// FUNCTION: 0x0091E970
void FUN_0091E970_context::FUN_0091E970() {
    unsigned i;
    for (i=0; i<b.size; ++i) b.data[i]->Release(0);
    for (i=0; i<a.size; ++i) a.data[i]->Release(0);
    for (i=0; i<c.size; ++i) c.data[i]->Release(0);
    b.size=0;
    if (!(b.capacity >> 30) || ((!Flag(b.capacity >> 30, 1) || (b.capacity & 0x3fffffff) <= 0u) && !((b.capacity >> 30) & 1))) {
        b.capacity &= 0xc0000000;
        if (b.data) GMemory::Free(b.data);
        b.data=0;
    }
    a.size=0;
    if (!(a.capacity >> 30) || ((!Flag(a.capacity >> 30, 1) || (a.capacity & 0x3fffffff) <= 0u) && !((a.capacity >> 30) & 1))) {
        a.capacity &= 0xc0000000;
        if (a.data) GMemory::Free(a.data);
        a.data=0;
    }
    c.size=0;
    if (!(c.capacity >> 30) || ((!Flag(c.capacity >> 30, 1) || (c.capacity & 0x3fffffff) <= 0u) && !((c.capacity >> 30) & 1))) {
        c.capacity &= 0xc0000000;
        if (c.data) GMemory::Free(c.data);
        c.data=0;
    }
}

// From src/ThirdParty_Scaleform/0x0091F920_FUN_0091F920.cpp
// FUNCTION: 0x0091F920
bool TextRef::FUN_0091F920(const char* other) {
    return strcmp(*value, other) == 0;
}

// From src/ThirdParty_Scaleform/0x0091F970_FUN_0091F970.cpp
// FUNCTION: 0x0091F970
void Holder::FUN_0091F970(RefCounted* value)
{
    ++value->refs;
    RefCounted* old = this->value;
    if (--old->refs != 0)
        goto done;
    old->FUN_009802B0();
done:
    this->value = value;
}

// From src/ThirdParty_Scaleform/0x0091F990_FUN_0091F990.cpp
// FUNCTION: 0x0091F990
void __fastcall FUN_0091F990(unsigned char* p)
{
    if (*p >= 5)
        FUN_00983360();
}

// From src/ThirdParty_Scaleform/0x0091F9A0_FUN_0091F9A0.cpp
// FUNCTION: 0x0091F9A0
void RefThing::f(int** p) {
    if (state >= 5) FUN_00983360();
    state = 5;
    int* q = *p;
    ptr = q;
    ++q[3];
}

// From src/ThirdParty_Scaleform/0x0091F9D0_FUN_0091F9D0.cpp
// FUNCTION: 0x0091F9D0
void FUN_0091F9D0_type::Set(double input)
{
    if (tag >= 5) {
        FUN_00983360();
    }
    tag = 3;
    value = input;
}

// From src/ThirdParty_Scaleform/0x0091F9F0_FUN_0091F9F0.cpp
// FUNCTION: 0x0091F9F0
void ScaleformUnknown::FUN_0091F9F0(unsigned char value) {
    FUN_00983360();
    unk0 = 2;
    unk4 = value;
}

// From src/ThirdParty_Scaleform/0x0091FA10_FUN_0091FA10.cpp
// FUNCTION: 0x0091FA10
int* RefCountedStringManager::FUN_0091FA10(int* out, const char* text) {
    int owner = this->unk78;
    int length = strlen(text);
    Store* store = (Store*)((char*)owner + 0x23c);
    StringRef* result = store->FUN_00980310(text, length, 0);
    result->refs += 1;
    *out = (int)result;
    return out;
}

// From src/ThirdParty_Scaleform/0x0091FAC0_FUN_0091FAC0.cpp
// FUNCTION: 0x0091FAC0
unsigned FUN_0091FAC0::f(unsigned value) {
    if (value > unk4) {
        unk4 = 0;
        return *(volatile unsigned*)&unk4;
    }
    unk4 -= value;
    return unk4;
}
