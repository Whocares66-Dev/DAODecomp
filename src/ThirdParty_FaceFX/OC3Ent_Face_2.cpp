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
