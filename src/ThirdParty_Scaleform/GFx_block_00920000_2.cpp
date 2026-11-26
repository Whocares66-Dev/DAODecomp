#include <string.h>
#include "GASEnvironment.h"  // verified class header (tools/adopt.py)
#include <windows.h>
#include "gfx/GRefCount.h"
#include "GFxResource.h"  // verified class header (tools/adopt.py)
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxTextDocView.h"  // verified class header (tools/adopt.py)

struct Node { int pad[3]; int refs; void FUN_009802B0(); };
struct Pool { Node* FUN_00980310(const char*, unsigned, int); };
struct SubContext { int pad[0x22c/4]; Pool pool; };
struct Context { int pad[4]; SubContext sub; };
struct Arg { Context* context; };
struct Object {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
 virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
 virtual bool v12(Arg*, Node**, int, bool*);
 bool FUN_00920270(Arg*, const char*, int);
};
// Interns a string and forwards it to the virtual operation.

struct GASValue {
    unsigned char type;
    int data1, data2, data3;
    void FUN_00983360();
};
struct GASObject;
struct GASRefVTable {
    void (__thiscall *AddRef)(GASObject*);
    void (__fastcall *Release)(GASObject*, int);
};
struct GASObject {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(GASEnvironment*, void*, GASValue*, unsigned char*);
    GASObject* unk4;
    GASRefVTable* unk8;
    void FUN_00920440(GASEnvironment*, GASObject*);
};
// Sets the object's referenced object, initializing a property on first assignment.

// Callee: stores a shared object's address into *p and bumps its refcount.
int** __fastcall FUN_0090F280(int** p);

struct Unk920600 {
    int* unk0;
    int* ref4;
    int* ref8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    bool flag20;
};

// Resets the object's fields, takes a reference in each of two members; returns this.

struct Stream { void FUN_0098D690(unsigned, unsigned); };
struct Owner { int pad[4]; Stream* stream; void FUN_00920660(unsigned, unsigned); };
// Forwards a bounded range to the wrapped stream.

struct RefBuf { int a; int b; volatile LONG refCount; };

struct RefPtr {
    RefBuf* p;
};
static __forceinline void ReleaseBuf(RefBuf* p) {
    LONG n = InterlockedExchangeAdd(&p->refCount, -1) - 1;
    if (n == 0)
        GMemory::Free(p);
}

struct GFxEditTextCharacterDef : GFxResource {
    int unk0C;
    int lib;
    GFxResource* pLib;
    char pad[0x48 - 0x18];
    RefPtr a;
    RefPtr b;
    virtual ~GFxEditTextCharacterDef() throw();
    virtual UInt GetResourceTypeCode() const;
};

struct ScaleformData {
    int pad0[25];
    unsigned char flags : 1;
};
struct ScaleformMiddle { int pad0[71]; ScaleformData* data; };
struct ScaleformFallback {
    int pad0[20];
    unsigned char padFlags : 3;
    unsigned char flags : 1;
};
struct ScaleformObject {
    int pad0[38];
    ScaleformFallback* fallback;
    ScaleformMiddle* middle;
    unsigned char FUN_00920730();
};

class DocumentListener : public GRefCountBaseImpl {
public:
    DocumentListener() throw() : unk10(14) {}
    unsigned char unk10;
};
class GFxEditTextCharacter {
public:
    class TextDocumentListener : public DocumentListener {
    public:
        TextDocumentListener() throw();
        virtual ~TextDocumentListener() throw();
    };
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
    virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15();
    virtual void* f16();
};
// Initializes the listener and copies a flag from the enclosing character's resource.

struct FUN_009223C0_Data {
    unsigned int value0;
    unsigned int value4;
    unsigned int value8;
    unsigned char valueC;
    FUN_009223C0_Data& operator=(const FUN_009223C0_Data& other);
};

struct FUN_00922D90_Fields {
    int unk00;
    int unk04;
    int unk08;
};

struct FUN_00922D90_Object {
    int pad0[2];
    int unk08;
    int unk0C;
    int unk10;

    bool Equals(const FUN_00922D90_Fields& other) const;
};

struct UnknownRange {
    int start, count;
    int unk8, unkC, unk10;
    int FUN_0091FB10(int) const;
};
class UnknownRangeArray {
public:
    UnknownRange* ranges;
    unsigned count;
    unsigned FUN_00922E00(int value);
};
// Searches ranges for a value and returns its index or insertion position.

class SlotOwner;
struct ResourceRef { GFxResource* resource; SlotOwner* owner; };
struct ResourceSource { int type; GFxResource* resource; };
class SlotOwner { public: void FUN_0090D660(GFxResource**, unsigned); ResourceRef* FUN_00922F10(ResourceRef*, ResourceSource*); };
// Constructs a resource reference from a tagged source.

// From src/ThirdParty_Scaleform/0x00920270_FUN_00920270.cpp
// FUNCTION: 0x00920270
bool Object::FUN_00920270(Arg* arg, const char* text, int value) {
 bool flag = false;
 SubContext* sub = &arg->context->sub;
 Node* node = sub->pool.FUN_00980310(text, strlen(text), 0);
 ++node->refs;
 bool result = v12(arg, &node, value, &flag);
 Node* saved = node;
 --saved->refs;
 if (*(&saved->refs) == 0) saved->FUN_009802B0();
 return result;
}

// From src/ThirdParty_Scaleform/0x00920440_FUN_00920440.cpp
// FUNCTION: 0x00920440
void GASObject::FUN_00920440(GASEnvironment* env, GASObject* obj) {
    if (!unk4) {
        unsigned char flags = 3;
        GASValue value;
        value.type = 10;
        v12(env, *reinterpret_cast<char**>(env) + 0x120, &value, &flags);
        if (value.type >= 5) value.FUN_00983360();
    }
    if (obj) obj->unk8->AddRef(obj);
    if (unk4) unk4->unk8->Release(unk4, 0);
    unk4 = obj;
}

// From src/ThirdParty_Scaleform/0x00920600_FUN_00920600.cpp
// FUNCTION: 0x00920600
Unk920600* __fastcall FUN_00920600(Unk920600* p)
{
    p->unk0 = 0;
    FUN_0090F280((int**)&p->ref4);
    FUN_0090F280((int**)&p->ref8);
    p->unkC = 0;
    p->unk10 = 0;
    p->unk14 = 0;
    p->unk18 = 0;
    p->flag20 = false;
    p->unk1C = -1;
    return p;
}

// From src/ThirdParty_Scaleform/0x00920660_FUN_00920660.cpp
// FUNCTION: 0x00920660
void Owner::FUN_00920660(unsigned start, unsigned end) {
unsigned n; if (end >= start) n=end-start; else n=0; stream->FUN_0098D690(start,n);
}

// From src/ThirdParty_Scaleform/0x009206C0_FUN_009206C0.cpp
// FUNCTION: 0x009206C0
GFxEditTextCharacterDef::~GFxEditTextCharacterDef() throw() {
    ReleaseBuf(b.p);
    ReleaseBuf(a.p);
    if (!lib) {
        if (pLib) pLib->Release();
    }
}

// From src/ThirdParty_Scaleform/0x00920730_FUN_00920730.cpp
// FUNCTION: 0x00920730
unsigned char ScaleformObject::FUN_00920730() {
    ScaleformData* data = middle->data;
    if (data != 0)
        return data->flags;
    return fallback->flags;
}

// From src/ThirdParty_Scaleform/0x00920870_FUN_00920870.cpp
// FUNCTION: 0x00920870
GFxEditTextCharacter::TextDocumentListener::TextDocumentListener() throw() {

    GFxEditTextCharacter* owner = (GFxEditTextCharacter*)((char*)this - 0xd4);
    char* p = (char*)owner->f16() + 0x10;
    void* obj = (*(void* (__thiscall **)(void*, int))(*(int*)p + 0xc))(p, 3);
    if (obj) {
        unsigned flags = (*(unsigned (__thiscall **)(void*))(*(int*)obj + 4))(obj);
        unsigned char bit = (unsigned char)((flags >> 3) & 1);
        if (bit) unk10 |= 1;
        (*(void (__fastcall **)(void*, int))(*(int*)((char*)obj + 8) + 4))(obj, 0);
    }
}

// From src/ThirdParty_Scaleform/0x009223C0_FUN_009223C0.cpp
// FUNCTION: 0x009223C0
FUN_009223C0_Data& FUN_009223C0_Data::operator=(const FUN_009223C0_Data& other) {
    value0 = other.value0;
    value4 = other.value4;
    value8 = other.value8;
    valueC = other.valueC;
    return *this;
}

// From src/ThirdParty_Scaleform/0x00922D90_FUN_00922D90.cpp
// FUNCTION: 0x00922D90
bool FUN_00922D90_Object::Equals(const FUN_00922D90_Fields& other) const {
    return unk08 == other.unk00 && unk0C == other.unk04 && unk10 == other.unk08;
}

// From src/ThirdParty_Scaleform/0x00922E00_FUN_00922E00.cpp
// FUNCTION: 0x00922E00
unsigned UnknownRangeArray::FUN_00922E00(int value) {
    if (!count) return 0;
    unsigned low = 0, previous = 0;
    unsigned high = count - 1;
    while (low < high && high != (unsigned)-1) {
        unsigned mid = (low + high) >> 1;
        UnknownRange* r = &ranges[mid];
        int cmp;
        if (value >= r->start && value <= r->start + r->count - 1) return mid;
        if (value < r->start) cmp = r->start - value;
        else cmp = r->count - value + r->start;
        if (!cmp) return mid;
        if (cmp < 0) { previous = low; low = mid + 1; }
        else high = mid - 1;
    }
    if (low == high && ranges[low].FUN_0091FB10(value) == 0) return low;
    while (previous < high) {
        UnknownRange* r = &ranges[previous + 1];
        int cmp;
        if (value >= r->start && value <= r->start + r->count - 1) return previous;
        if (value < r->start) cmp = r->start - value;
        else cmp = r->count - value + r->start;
        if (cmp >= 0) break;
        ++previous;
    }
    return previous;
}

// From src/ThirdParty_Scaleform/0x00922F10_FUN_00922F10.cpp
// FUNCTION: 0x00922F10
ResourceRef* SlotOwner::FUN_00922F10(ResourceRef* out, ResourceSource* source) {
    out->resource = 0;
    out->owner = 0;
    if (source->type == 1) {
        FUN_0090D660(&out->resource, (unsigned)source->resource);
        return out;
    }
    out->owner = this;
    GFxResource* resource = source->type == 0 ? source->resource : 0;
    if (resource) {
        reinterpret_cast<GFxResource*>(resource)->AddRef();
        if (out->resource) out->resource->Release();
    }
    out->resource = resource;
    return out;
}

// From src/ThirdParty_Scaleform/0x00922F80_FUN_00922F80.cpp
// FUNCTION: 0x00922F80
void __stdcall FUN_00922F80(float* out, int unused)
{
    out[0] = 0.0;
    out[1] = 0.0;
    out[2] = 0.0;
    out[3] = 0.0;
}
