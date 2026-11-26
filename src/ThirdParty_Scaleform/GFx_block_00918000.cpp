#include "Stub.h"
#include <windows.h>
#include "GFxResource.h"
#include "GFxResource.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/ObjectNode.h"

struct NodeData { int unk0; unsigned unk4; };
struct Node { NodeData* unk0; };
struct Anonymous {
 Node* unk0; unsigned unk4;
 __forceinline bool Invalid() const {
  return !unk0 || !unk0->unk0 || unk4 > unk0->unk0->unk4;
 }
 bool FUN_00918000(const Anonymous* other);
};
// Compares positions, treating invalid positions as equal.

struct RefData { int pad0[2]; LONG count; };
struct Pair { int unk0; GFxResource* unk4; };
struct Result { RefData* unk0; int unk4; GFxResource* unk8; };
struct Input { RefData** unk0; Pair* unk4; };
// Copies a reference and a pair, incrementing their reference counts as needed.

// Copies a four-word record; the last word is a ref-counted pointer that is addref'd
// when the word before it (+8) is zero.
class GFxRecord4 {
public:
    int unk0;
    int unk4;
    int unk8;
    GFxResource* unkC;

    GFxRecord4& operator=(const GFxRecord4& other);
};

class SlotOwner { public: void FUN_0090D660(GFxResource**, unsigned); };
// Resolves a resource through the supplied binding and releases its temporary reference.

struct ResourceRef {
    int unk0;
    GFxResource* resource;
    GFxResource* FUN_009181E0(void* owner, unsigned* out);
    void FUN_0090D660(GFxResource** result, unsigned value);
};

struct GFxResourceData {
    void FUN_00917850(void*, unsigned);
};
struct GFxMovieDataDef {
    char pad0[0x1c];
    GFxResourceData* resource;
    void vfunction12(void*, unsigned);
};

struct Sub {
    virtual void v0(void* p);
    virtual void v1(void* p);
};

struct Holder {
    char pad[0x10];
    Sub sub;
    void* FUN_00918320(void* p);
};

// Forwards the argument to virtual slot 1 of the embedded object at +0x10 and returns it.

struct Inner { void FUN_00913210(unsigned short, int, int, int, int); };
struct FUN_00918390_Type { int a; int b; float c,d,e,f,g; int h,i; Inner inner; FUN_00918390_Type& operator=(const FUN_00918390_Type&); };

class GFxMovieDefImpl {
public:
    char pad0[0x1c];
    struct {
        char pad0[0x10];
        void* unk10;
    } *unk1C;
    void FUN_009184C0();
};

// Forwards to slot 9 of the object held at offset 0x10.

// From src/ThirdParty_Scaleform/0x00918000_FUN_00918000.cpp
// FUNCTION: 0x00918000
bool Anonymous::FUN_00918000(const Anonymous* other) {
 if (Invalid() && other->Invalid()) return true;
 return unk0 == other->unk0 && unk4 == other->unk4;
}

// From src/ThirdParty_Scaleform/0x00918060_FUN_00918060.cpp
// FUNCTION: 0x00918060
void FUN_00918060(Stub* source, int arg, ...)
{
    void* handler = source->GetDword_0x4();
    if (handler) {
        typedef void (__thiscall *Callback)(void*, int, int, void*);
        ((Callback)(*(void***)handler)[1])(handler, 0x11, arg, &arg + 1);
    }
}

// From src/ThirdParty_Scaleform/0x00918110_FUN_00918110.cpp
// FUNCTION: 0x00918110
Result* __fastcall FUN_00918110(Result* self, void*, Input* input) {
    self->unk0 = *input->unk0;
    InterlockedExchangeAdd(&self->unk0->count, 1);
    Pair* pair = input->unk4;
    self->unk4 = pair->unk0;
    self->unk8 = pair->unk4;
    if (!self->unk4 && self->unk8) self->unk8->AddRef();
    return self;
}

// From src/ThirdParty_Scaleform/0x00918150_FUN_00918150.cpp
// FUNCTION: 0x00918150
GFxRecord4& GFxRecord4::operator=(const GFxRecord4& other)
{
    unk0 = other.unk0;
    unk4 = other.unk4;
    unk8 = other.unk8;
    unkC = other.unkC;
    if (unk8 == 0 && unkC != 0) {
        unkC->AddRef();
    }
    return *this;
}

// From src/ThirdParty_Scaleform/0x00918190_FUN_00918190.cpp
// FUNCTION: 0x00918190
GFxResource* __fastcall FUN_00918190(unsigned* self, void*, SlotOwner* arg)
{
    GFxResource* resource;
    if (self[0]) {
        resource = (GFxResource*)self[1];
        GFxResource* local[2] = {0, 0};
        arg->FUN_0090D660(local, (unsigned)resource);
        resource = local[0];
        if (resource) resource->Release();
    }
    else resource = (GFxResource*)self[1];
    return resource;
}

// From src/ThirdParty_Scaleform/0x009181E0_FUN_009181E0.cpp
// FUNCTION: 0x009181E0
GFxResource* ResourceRef::FUN_009181E0(void* owner, unsigned* out) {
    if (unk0 == 0) { *out = (unsigned)owner; return resource; }
    volatile GFxResource* result = 0;
    volatile unsigned local = 0;
    ((ResourceRef*)owner)->FUN_0090D660((GFxResource**)&result, (unsigned)resource);
    int* __restrict outLocal = (int*)&local;
    *out = *outLocal;
    GFxResource* p = (GFxResource*)result;
    if (p) p->Release();
    return p;
}

// From src/ThirdParty_Scaleform/0x00918260_FUN_00918260.cpp
// FUNCTION: 0x00918260
void GFxMovieDataDef::vfunction12(void* a, unsigned b) {
    resource->FUN_00917850(a, b);
}

// From src/ThirdParty_Scaleform/0x00918320_FUN_00918320.cpp
// FUNCTION: 0x00918320
void* Holder::FUN_00918320(void* p)
{
    sub.v1(p);
    return p;
}

// From src/ThirdParty_Scaleform/0x00918390_FUN_00918390.cpp
// FUNCTION: 0x00918390
FUN_00918390_Type& FUN_00918390_Type::operator=(const FUN_00918390_Type& other)
{
    a = other.a; b = other.b;
    float t1 = other.d; float t2 = other.e; float t3 = other.f;
    c = other.c; d = t1; e = t2; f = t3; g = other.g;
    h = other.h; i = other.i;
    inner.FUN_00913210(*(unsigned short*)((char*)&other+0x30), *(int*)((char*)&other+0x24), *(int*)((char*)&other+0x2c), *(int*)((char*)&other+0x28), *(int*)((char*)&other+0x34));
    return *this;
}

// From src/ThirdParty_Scaleform/0x009184C0_FUN_009184C0.cpp
// FUNCTION: 0x009184C0
void GFxMovieDefImpl::FUN_009184C0()
{
    void* object = unk1C->unk10;
    ((void (__thiscall **)(void*))*(void**)object)[9](object);
}

// From src/ThirdParty_Scaleform/0x009185E0_FUN_009185E0.cpp
// FUNCTION: 0x009185E0
void* GraphicsStructures::ObjectNode::GetOwnerSimulatable()
{
    if (reinterpret_cast<ObjectNode*>(reinterpret_cast<char*>(this) - 0x14C)->owner != 0) {
        return reinterpret_cast<char*>(reinterpret_cast<ObjectNode*>(reinterpret_cast<char*>(this) - 0x14C)->owner) + 0x10;
    }
    return 0;
}
