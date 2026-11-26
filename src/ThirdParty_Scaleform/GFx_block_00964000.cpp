#include "GFxResource.h"  // verified class header (tools/adopt.py)
#include <string.h>

class GFxInner {
public:
    void FUN_00963CF0(void* pair);
};

class GFxOwner {
public:
    char _pad[0x2c];
    GFxInner inner;
    void FUN_00964CA0(unsigned int p1, GFxResource* p2);
};

struct GFxPair {
    unsigned int* a;
    GFxResource** b;
};

struct ResourceRef { int type; GFxResource* resource; };
struct Pair { void* key; ResourceRef* value; };
void __fastcall FUN_00963CF0(void*, void*, Pair*);
// Copies a resource reference into the collection at offset 0x2c.

struct ScaleformObject {
    int pad0[35];
    unsigned short flags;
    void SetFlag(char enabled);
};

// Updates the flag word at +0x8c based on enabled.

struct Receiver { void* FUN_009804B0(int zero); };
struct Result { void* object; float value; int unk08; int unk0C; unsigned char unk10; Result* Init(int** param_1); };

struct Object00964E00 {
    int pad0[0x1c8 / 4];
    unsigned char unk1C8;
    void SetFlag(char enabled);
};

// Sets or clears bit 0x20 in the object's byte at +0x1c8.

struct Inner { int pad[0x9ca / 4]; unsigned short pad9c8; unsigned char flag; };
struct Outer { int pad[0x9c / 4]; Inner* inner; };

struct Entry {
    char pad0[0x10];
    int value10;
    int value14;
    unsigned char pad18;
};
struct Wrapper {
    char pad0[0x1ac];
    Entry* entry;
    void Update(int value14, unsigned value10);
};
// Forwards two values into the wrapped entry when it exists.

// Stand-in for the object at GFxSprite+0x9C; its method is the unnamed callee FUN_0094E080 (__thiscall, ret 4).
struct GFxSprite_Unk9C {
    void FUN_0094E080(int a);
};

struct GFxSprite {
    char pad0[0x9C];
    GFxSprite_Unk9C* field_0x9C;
    // Forwards its one stack argument to FUN_0094E080 on the object at +0x9C.
    void FUN_00964EF0(int a);
};

struct FUN_009802B0Receiver { char pad[12]; int refs; void FUN_009802B0(); };
__forceinline void release(FUN_009802B0Receiver* p) { --p->refs; if (p->refs == 0) p->FUN_009802B0(); }
struct FUN_009804B0Receiver { FUN_009802B0Receiver* FUN_009804B0(const char*); };

template<class T> __forceinline FUN_009802B0Receiver* lookup(T* c, const char* name) { return c->strings.FUN_009804B0(name); }
int __cdecl FUN_0090B0D0(char*, size_t, const char*, ...);
struct FUN_00964F80Receiver {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(FUN_009802B0Receiver**);
 char pad[0x138]; struct { char pad[0x23c]; FUN_009804B0Receiver strings; } *context; char pad140[0x68]; int level;
 void FUN_00964F80(int);
};
// Formats a level name, interns it, and passes it to the virtual handler.

struct InitVisitor {
    void* unk0;
    void* unk4;
    struct {
        char pad[0x6c];
        struct {
            virtual void v0();
            virtual void v1();
            virtual void v2();
            virtual void v3();
            virtual void v4(void*, void*, void*, bool*);
        } target;
    } *unk8;
    void FUN_00965020(void*, void*, void*);
};
// Forwards the visited member to the owner's visitor with a false flag.

typedef struct {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c();
    virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c();
    virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c();
    virtual void f50(); virtual void f54(); virtual void f58(); virtual void f5c();
    virtual void f60(); virtual void f64(); virtual void f68(); virtual void f6c();
    virtual void f70(); virtual void f74(); virtual void f78(); virtual void f7c();
    virtual void f80(); virtual void f84(); virtual void f88(); virtual void f8c();
    virtual void f90(); virtual void f94(); virtual bool f98();
    int pad[109];
    int unk1B8;
    int FUN_00965460();
} Context;

// Returns the field at +0x1b8 if the virtual check is false.

// From src/ThirdParty_Scaleform/0x00964CA0_FUN_00964CA0.cpp
// FUNCTION: 0x00964CA0
void GFxOwner::FUN_00964CA0(unsigned int p1, GFxResource* p2)
{
    struct Locals {
        GFxResource* out;
        GFxResource* res;
    } L;
    L.out = 0;
    L.res = p2;
    if (p2 != 0) {
        reinterpret_cast<GFxResource*>(p2)->AddRef();
    }
    GFxPair pr;
    pr.a = &p1;
    pr.b = &L.out;
    inner.FUN_00963CF0(&pr);
    if (L.out == 0 && L.res != 0) {
        L.res->Release();
    }
}

// From src/ThirdParty_Scaleform/0x00964D00_FUN_00964D00.cpp
// FUNCTION: 0x00964D00
void __fastcall FUN_00964D00(char* self, void*, int key, ResourceRef* ref) {
    ResourceRef local = {0, 0};
    if (ref->type == 0 && ref->resource) {
        reinterpret_cast<GFxResource*>(ref->resource)->AddRef();
        if (local.type == 0 && local.resource) local.resource->Release();
    }
    local = *ref;
    Pair pair = { &key, &local };
    FUN_00963CF0(self + 0x2c, &key, &pair);
    if (local.type == 0 && local.resource) local.resource->Release();
}

// From src/ThirdParty_Scaleform/0x00964D90_FUN_00964D90.cpp
// FUNCTION: 0x00964D90
void ScaleformObject::SetFlag(char enabled)
{
    if (enabled != 0) {
        flags |= 0x180;
        return;
    }
    flags = (flags & 0xff7f) | 0x100;
}

// From src/ThirdParty_Scaleform/0x00964DC0_FUN_00964DC0.cpp
// FUNCTION: 0x00964DC0
Result* Result::Init(int** param_1) {
    int* q = *param_1;
    Receiver* receiver = (Receiver*)((char*)q + 0x10);
    void* p = ((Receiver*)((char*)receiver + 0x22c))->FUN_009804B0(0);
    object=p; *(int*)((char*)p+0xc)+=1; value=0.0f; unk08=0; unk0C=0; unk10=0; return this;
}

// From src/ThirdParty_Scaleform/0x00964E00_FUN_00964E00.cpp
// FUNCTION: 0x00964E00
void Object00964E00::SetFlag(char enabled) {
    unsigned value = unk1C8;
    if (enabled) {
        value |= 0x20;
        unk1C8 = (unsigned char)value;
        return;
    }
    value &= 0xdf;
    unk1C8 = (unsigned char)value;
}

// From src/ThirdParty_Scaleform/0x00964E90_FUN_00964E90.cpp
// FUNCTION: 0x00964E90
void __fastcall FUN_00964E90(Outer* self) { self->inner->flag = 1; }

// From src/ThirdParty_Scaleform/0x00964EA0_FUN_00964EA0.cpp
// FUNCTION: 0x00964EA0
void Wrapper::Update(int value14, unsigned value10) {
    if (entry) {
        entry->value14 = value14;
        entry->value10 = entry->pad18 ? 0 : value10;
    }
}

// From src/ThirdParty_Scaleform/0x00964EF0_FUN_00964EF0.cpp
// FUNCTION: 0x00964EF0
void GFxSprite::FUN_00964EF0(int a)
{
    this->field_0x9C->FUN_0094E080(a);
}

// From src/ThirdParty_Scaleform/0x00964F80_FUN_00964F80.cpp
// FUNCTION: 0x00964F80
void FUN_00964F80Receiver::FUN_00964F80(int levelNumber) {
 level = levelNumber;
 char name[64] = {0};
 FUN_0090B0D0(name, 64, "_level%d", levelNumber);
 FUN_009802B0Receiver* value = lookup(context, name);
 ++value->refs;
 v9(&value);
 release(value);
}

// From src/ThirdParty_Scaleform/0x00965020_FUN_00965020.cpp
// FUNCTION: 0x00965020
void InitVisitor::FUN_00965020(void* a, void* b, void* c) {
    bool flag = false;
    unk8->target.v4(unk4, a, b, &flag);
}

// From src/ThirdParty_Scaleform/0x00965460_FUN_00965460.cpp
// FUNCTION: 0x00965460
int Context::FUN_00965460() {
    if (unk1B8 && !f98()) return unk1B8;
    return 0;
}

// From src/ThirdParty_Scaleform/0x009654D0_FUN_009654D0.cpp
// FUNCTION: 0x009654D0
int __fastcall FUN_009654D0(int* object)
{
    if (object[0x6e] && ((bool (__thiscall *)(int*))(*(int**)object)[0x26])(object))
        return object[0x6e];
    return 0;
}
