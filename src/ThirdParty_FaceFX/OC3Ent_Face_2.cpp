#include <intrin.h>
#include "Stub.h"

namespace OC3Ent { namespace Face {
class FxWString { public: wchar_t* unk0; unsigned int unk4; static wchar_t* __cdecl WidenChars(wchar_t*, const char*, unsigned int); };
} }
extern "C" int __cdecl btowc(int);

namespace OC3Ent { namespace Face {
class FxMemoryAllocationPolicy {
public:
    FxMemoryAllocationPolicy(int a, unsigned char b, int c, int d, int e);
};
} }

namespace OC3Ent { namespace Face {
void* FxAlloc(unsigned);
void FxFree(void*, unsigned);
class FxName { public: struct Entry; Entry** name; ~FxName(); };
}}
struct OC3Ent::Face::FxName::Entry {
    virtual Stub* GetClass();
    virtual void unused();
    virtual void Destroy(int);
    int refs; char* text; unsigned capacity; unsigned length;
};
class FUN_00A08C30_this { public: void Remove(int*); };
class FxTable { public: bool FUN_00A09390(const char*); };
extern FUN_00A08C30_this* DAT_00C3FD28;
extern FxTable DAT_00C3FD30;

namespace OC3Ent { namespace Face {
class FxActor {
public:
    int unk0;
    int unk4;
    static FxActor* FindActor(int* name);
    static bool AddActor(FxActor* actor);
};
} }
extern class {
public:
    void FUN_00A0A320(OC3Ent::Face::FxActor** actor);
} *DAT_00C4BD40;

namespace OC3Ent { namespace Face {
class FxNamedObject {
public:
    virtual ~FxNamedObject();
    int unk04;
    FxNamedObject();
};
}}
struct FxObjectState {
    int unk[10];
    FxObjectState();
    ~FxObjectState();
};
struct FxArray {
    int a, b, c;
    FxArray() : a(0), b(0), c(0) {}
    ~FxArray();
};
namespace OC3Ent { namespace Face {
class FxActorInstance : public FxNamedObject {
public:
    int unk08;
    bool unk0C, unk0D;
    FxObjectState state;
    FxArray unk38;
    bool unk44;
    FxActorInstance(void* actor);
    void FUN_00A0C5E0(void* actor);
};
}}

namespace OC3Ent { namespace Face {
void __cdecl FxFree(void*, int);
class FxArray {
public:
    void* data;
    unsigned size;
    unsigned capacity;
    ~FxArray();
};
}}

// From src/ThirdParty_FaceFX/0x0084C660_OC3Ent_Face_FxWString_WidenChars.cpp
// FUNCTION: 0x0084C660
wchar_t* __cdecl OC3Ent::Face::FxWString::WidenChars(wchar_t* dst, const char* src, unsigned int n) {
    unsigned int i = 0;
    if (n <= 0u) goto done;
    do { dst[i] = (wchar_t)btowc((int)src[i]); ++i; } while (i < n);
done:
    return dst;
}

// From src/ThirdParty_FaceFX/0x00A08470_OC3Ent_Face_FxMemoryAllocationPolicy_FxMemoryAllocationPolicy.cpp
// FUNCTION: 0x00A08470
OC3Ent::Face::FxMemoryAllocationPolicy::FxMemoryAllocationPolicy(int a, unsigned char b, int c, int d, int e) {
    *(int*)this = a;
    *((unsigned char*)this + 4) = b;
    *(int*)((char*)this + 8) = c;
    *(int*)((char*)this + 12) = d;
    *(int*)((char*)this + 16) = e;
}

// From src/ThirdParty_FaceFX/0x00A09A90_OC3Ent_Face_FxName_FxName.cpp
// FUNCTION: 0x00A09A90
OC3Ent::Face::FxName::~FxName() {
    if (DAT_00C3FD28 && name) {
        Entry* p = *name;
        Entry* volatile key = p;
        if (p && p->refs == 1) {
            if (!p->text) {
                char* s = (char*)FxAlloc(16); char* old = p->text; p->text = s; unsigned size = p->capacity; p->capacity = 16; *(volatile unsigned*)&p->length = 0; FxFree(old, size);
            }
            p->text[p->length] = 0;
            DAT_00C3FD30.FUN_00A09390(p->text);

            DAT_00C3FD28->Remove((int*)&key);
            name = 0;
        }
        if (--p->refs == 0) {
            unsigned size = p->GetClass()->GetDword_0x10();
            p->Destroy(0);
            FxFree(p, size);
        }
    }
}

// From src/ThirdParty_FaceFX/0x00A0A760_OC3Ent_Face_FxActor_AddActor.cpp
// FUNCTION: 0x00A0A760
bool OC3Ent::Face::FxActor::AddActor(FxActor* actor)
{
    if (DAT_00C4BD40 && actor && !FindActor(&actor->unk4)) {
        DAT_00C4BD40->FUN_00A0A320(&actor);
        return true;
    }
    return false;
}

// From src/ThirdParty_FaceFX/0x00A0C6C0_OC3Ent_Face_FxActorInstance_FxActorInstance.cpp
// FUNCTION: 0x00A0C6C0
OC3Ent::Face::FxActorInstance::FxActorInstance(void* actor)
    : unk08(0), unk0C(false), unk0D(false), unk44(false)
{
    FUN_00A0C5E0(actor);
}

// From src/ThirdParty_FaceFX/0x00A157E0_OC3Ent_Face_FxArray_FxArray.cpp
// FUNCTION: 0x00A157E0
OC3Ent::Face::FxArray::~FxArray() {
    OC3Ent::Face::FxFree(data, size);
    data = 0;
    capacity = 0;
    size = 0;
}
