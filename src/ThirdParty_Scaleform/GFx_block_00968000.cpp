#include "MovementPath.h"  // verified class header (tools/adopt.py)
#include <string.h>

struct Entry { char pad[12]; int refs; void FUN_009802B0(); };
struct Table { Entry* FUN_00980310(const char*, int, unsigned); };
struct Value { unsigned char type; unsigned char p1, p2, p3; int d1, d2, d3; bool FUN_00982F20(void*); void FUN_00983360(); };
struct Interface;
struct Vtable { void* slots[13]; bool (__thiscall *get)(Interface*, unsigned**, Entry**, Value*); };
struct Interface { Vtable* vtable; };
struct Object { char pad[16]; Interface iface; };
struct GFxSprite {
 char pad0[0x70]; Object* object; char pad74[0x50]; int unkC4; char padC8[0x74]; unsigned* unk13C; char pad140[0x89]; unsigned char unk1C9;
 bool FUN_00967F80(); bool FUN_009680C0();
};
// Looks up focusEnabled and falls back to the inherited focus setting.

struct FUN_009691D0_This {
    int pad[109];
    void* unk1B4;
    void FUN_009691D0();
    void FUN_00966B30(int);
};
struct FUN_009DBA80_This { void FUN_009DBA80(); };

struct Inner { void FUN_009DBBB0(int, int, int); };
struct Obj {
    char pad[0x1b4]; Inner* unk1B4;
    void FUN_00966B30(int);
    void FUN_00969230(int, int, int);
};

struct ScaleformOwnerStub { void FUN_009DB780(float, float); };
struct FUN_00969260_This { int pad[109]; ScaleformOwnerStub* unk1B4; void FUN_00966B30(int); void FUN_0097B310(); void FUN_00969260(float, float); };
float FUN_00920110(float);
// Converts two coordinates and forwards them to the object at +0x1b4.

struct GASStringContext;
struct GASObject;
struct RefVTable { void (__fastcall *unused)(void*, int); void (__fastcall *release)(void*, int); };
struct RefObject { int pad[2]; RefVTable* vtable; };
struct MemberVisitor {
    void* vtable;
    GASObject* object;
    GASStringContext* context;
    MemberVisitor(GASStringContext*, GASObject*);
};
struct ObjectInterface {
    virtual void f0();
    virtual void f4();
    virtual int f8();
    virtual void fC();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28(GASStringContext*, MemberVisitor*, int);
};
struct GASObject {
    int pad[4];
    ObjectInterface iface;
    void vfunction16(GASStringContext*, GASObject*);
};
struct GASMovieClipObject {
    int unk0;
    GASObject* unk4;
    void FUN_0096A1D0(GASStringContext*, GASObject*);
};
// Updates the prototype and visits members when the new object has the required type.

class GMemory { public: static void __stdcall Free(void*); };
struct ArrayData;

struct Element { unsigned unk0; void* unk4; };
struct ArrayData {
    Element* data;
    unsigned count;
    unsigned capacity;
    void FUN_00933B10(volatile unsigned);
    void FUN_0096A4B0(unsigned n);
};
__forceinline void Release(void*& p) { if (p) (*(void (__fastcall **)(void*, unsigned))(*(char**)((char*)p + 8) + 4))(p, 0); }
__forceinline void ClearCapacity(ArrayData* self, unsigned packed) {
    unsigned mode = packed >> 30;
    if (mode) {
        if ((unsigned char)(mode >> 1) & 1) {
            if (0 < (packed & 0x3fffffff)) return;
        }
        if (mode & 1) return;
    }
    self->capacity = packed & 0xc0000000;
    if (self->data) GMemory::Free(self->data);
    self->data = 0;
}
// Resizes the array and releases removed entries.

unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
struct FUN_0096B3E0_Object {
    int* table;
    int FUN_009247B0(int*, unsigned);
    bool FUN_0096B3E0(int*, unsigned*);
};
// Looks up a string and optionally returns its associated value.

struct GFxEntry;
struct GFxEntryOps { void* unk0; void (__fastcall *release)(GFxEntry*, int); };
struct GFxEntry { int unk0; int unk4; GFxEntryOps* unk8; };
struct Data { GFxEntry** entries; unsigned count; void FUN_00951840(unsigned); void FUN_0096B5A0(unsigned index); };
// Removes an entry and shifts subsequent entries down.

// Forwards three arguments to the resource at this+0x14, with the resource's address first.
void FUN_0091A770(void* resource, int a, int b, int c);

class GFxSpriteDef {
public:
    char pad0[0x14];
    int GFxResource_data;
    void FUN_0096BE20(int a, int b, int c);
};

// Copies the 8-byte entry idx of the array at +0x20 into *out and returns out.
struct Entry8 { int first; int second; };

class ArrayHolder {
public:
    int pad0[8];          // +0x00..+0x1F
    Entry8* entries;      // +0x20
    Entry8* GetEntry(Entry8* out, int idx) const;
};

// From src/ThirdParty_Scaleform/0x009680C0_FUN_009680C0.cpp
// FUNCTION: 0x009680C0
bool GFxSprite::FUN_009680C0() {
 if (!unk1C9) {
 Object* obj = object;
 if (obj) {
  Value value; value.type = 0; unsigned* context = unk13C;
  Entry* entry = ((Table*)((char*)context + 0x23c))->FUN_00980310("focusEnabled", 12, 0);
  ++entry->refs;
  bool found = obj->iface.vtable->get(&obj->iface, &unk13C, &entry, &value);
  Entry* e = entry; --e->refs; if (e->refs == 0) e->FUN_009802B0();
  if (found) { bool result = value.FUN_00982F20(&unkC4); if (value.type >= 5) value.FUN_00983360(); return result; }
  if (value.type >= 5) value.FUN_00983360();
 }
 return FUN_00967F80();
 }
 if (unk1C9 == 2) return FUN_00967F80();
 return unk1C9 == 1;
}

// From src/ThirdParty_Scaleform/0x009691D0_FUN_009691D0.cpp
// FUNCTION: 0x009691D0
void FUN_009691D0_This::FUN_009691D0() {
    FUN_00966B30(1);
    ((FUN_009DBA80_This*)unk1B4)->FUN_009DBA80();
}

// From src/ThirdParty_Scaleform/0x00969230_FUN_00969230.cpp
// FUNCTION: 0x00969230
void Obj::FUN_00969230(int a, int b, int c) {
    FUN_00966B30(1);
    unk1B4->FUN_009DBBB0(a, b, c);
}

// From src/ThirdParty_Scaleform/0x00969260_FUN_00969260.cpp
// FUNCTION: 0x00969260
void FUN_00969260_This::FUN_00969260(float a, float b) {
    FUN_00966B30(0);
    unk1B4->FUN_009DB780(FUN_00920110(a), FUN_00920110(b));
    FUN_0097B310();
}

// From src/ThirdParty_Scaleform/0x0096A1D0_FUN_0096A1D0.cpp
// FUNCTION: 0x0096A1D0
void GASMovieClipObject::FUN_0096A1D0(GASStringContext* context, GASObject* object) {
    ((GASObject*)this)->GASObject::vfunction16(context, object);
    if (object && object->iface.f8() != 11) {
        MemberVisitor visitor(context, (GASObject*)((char*)this - 16));
        unk4->iface.f28(context, &visitor, 5);
        if (visitor.object) ((RefObject*)visitor.object)->vtable->release(visitor.object, 0);
    }
}

// From src/ThirdParty_Scaleform/0x0096A4B0_FUN_0096A4B0.cpp
// FUNCTION: 0x0096A4B0
void ArrayData::FUN_0096A4B0(unsigned n) {
    unsigned old = count; unsigned saved = old;
    count = n;
    for (unsigned i = n; i < old; ++i) {
        Release(data[i].unk4);
    }
    unsigned flags = capacity;
    unsigned cap = flags & 0x3fffffff;
    if (!n) {
        ClearCapacity(this, flags);
    } else if (count > cap || count <= (cap >> 1)) {
        FUN_00933B10((count >> 2) + count);
    }
    for (unsigned j = saved; j < n; ++j) {
        Element* p = data + j;
        if (p) { p->unk4 = 0; p->unk0 = 1; }
    }
}

// From src/ThirdParty_Scaleform/0x0096B200_FUN_0096B200.cpp
// FUNCTION: 0x0096B200
void MovementPath::ClearWaypoints()
{
    // This function's original receiver stores its path at byte offset 0x1b0.
    Pathfinding::Path* path = *reinterpret_cast<Pathfinding::Path**>(
        reinterpret_cast<char*>(this) + 0x1b0);
    if (path != 0) {
        path->ClearWaypoints();
    }
}

// From src/ThirdParty_Scaleform/0x0096B3E0_FUN_0096B3E0.cpp
// FUNCTION: 0x0096B3E0
bool FUN_0096B3E0_Object::FUN_0096B3E0(int* key, unsigned* out) {
    if (table) {
        unsigned length = *(unsigned*)*key & 0x7fffffff;
        int* words = (int*)*key;
        const unsigned char* text = (const unsigned char*)(words + 3);
        unsigned hash = FUN_0090F100(text, length, 0x1505);
        int* slots = table;
        int bucket = slots[1];
        bucket &= hash;
        int index = FUN_009247B0(key, bucket);
        if (index >= 0) {
            int* entry = table + (index * 3 + 3);
            if (entry) {
                if (out) *out = entry[1];
                return true;
            }
        }
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x0096B5A0_FUN_0096B5A0.cpp
// FUNCTION: 0x0096B5A0
void Data::FUN_0096B5A0(unsigned index) {
    Data* self = this;
    if (self->count == 1) { self->FUN_00951840(0); return; }
    GFxEntry*& entry = self->entries[index];
    if (entry) entry->unk8->release(entry, 0);
    memmove(self->entries + index, self->entries + index + 1, (self->count - index - 1) * 4);
    --self->count;
}

// From src/ThirdParty_Scaleform/0x0096BE20_FUN_0096BE20.cpp
// FUNCTION: 0x0096BE20
void GFxSpriteDef::FUN_0096BE20(int a, int b, int c)
{
    FUN_0091A770(&GFxResource_data, a, b, c);
}

// From src/ThirdParty_Scaleform/0x0096BEA0_FUN_0096BEA0.cpp
// FUNCTION: 0x0096BEA0
Entry8* ArrayHolder::GetEntry(Entry8* __restrict out, int idx) const {
    Entry8* e = entries + idx;
    out->first = e->first;
    out->second = e->second;
    return out;
}

// From src/ThirdParty_Scaleform/0x0096BEC0_FUN_0096BEC0.cpp
// FUNCTION: 0x0096BEC0
void __stdcall FUN_0096BEC0(float* out) {
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 1.0f;
    out[3] = 1.0f;
}
