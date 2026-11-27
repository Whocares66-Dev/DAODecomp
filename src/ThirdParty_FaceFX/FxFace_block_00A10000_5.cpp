#include "Graphics/MaterialLogicTemp.h"
#include <new>

extern volatile int DAT_00C4BDA4;
int FUN_00A12DC0();
extern volatile int DAT_00C4BDA8;
int FUN_00A13220();

namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
class FxObject;
class FxClass {
public:
 int unk0[6];
 static void* operator new(unsigned int n) { return FxAlloc(n); }
 static void operator delete(void*, unsigned int);
 FxClass(const char*, FxClass*, int, int, FxObject* (__cdecl*)());
};
} }
extern OC3Ent::Face::FxClass* DAT_00C4BD6C;
OC3Ent::Face::FxClass* FUN_00A10120();
OC3Ent::Face::FxObject* __cdecl FUN_004137B0();
// Creates class metadata for FxQuadraticLinkFn.

namespace OC3Ent {
namespace Face {

class FxName {
public:
    const char* GetAsString();
    int unk0;
    int unk4;
};

class FxLinkFn {
public:
    virtual const char* vfunction7(int index);
    char pad4[0x10];
    FxName* names;   // +0x14, 8-byte elements
};

}
}

// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
namespace OC3Ent { namespace Face {
class FxActor {
public:
    ~FxActor();
    FxActor* vfunction3(unsigned char flags);
};
void FxFree(void* p, int size);
}}

class FaceFXRefPtr {
public:
    FaceFXRefPtr(const FaceFXRefPtr& other);
    virtual ~FaceFXRefPtr();
    int unk[1];
};

namespace OC3Ent { namespace Face {
class FxObject {
public:
    FxObject();
    virtual ~FxObject();
};

class FxNamedObject : public FxObject {
public:
    FxNamedObject(const FaceFXRefPtr& value);
    virtual ~FxNamedObject();
    FaceFXRefPtr name;
};
}}

struct Inner { void Copy(Inner* other); };
struct Outer {
    int unk0;
    Inner inner;
    Outer* FUN_00A12CF0(Outer* other);
};

namespace OC3Ent { namespace Face { void* __cdecl FxAlloc(unsigned int); } }
struct ArrayLike { float* ptr; int pad; unsigned size; };
struct Destination { float* ptr; unsigned size; unsigned used; Destination* Copy(const ArrayLike*); };
// Allocates and copies the source array elements.

namespace OC3Ent { namespace Face {
class FxFaceGraphNodeUserProperty {
public:
    FxFaceGraphNodeUserProperty(const FxFaceGraphNodeUserProperty&);
};
}}
// Constructs a property in the supplied storage when it is non-null.

struct FxTmp { volatile int a, b, c; void FUN_00A08C90(void* p); };
namespace OC3Ent { namespace Face { void FxFree(void* p, unsigned size); } }
struct Wrapper { int pad0[2]; int kind; int pad0c[2]; FxTmp* data; void FUN_00A13350(void* p); };

// Replaces the stored three-word value and frees its previous allocation when the type is 3.

// From src/ThirdParty_FaceFX/0x00A13300_FUN_00A13300.cpp
// FUNCTION: 0x00A13300
void FUN_00A13EB0_(OC3Ent::Face::FxFaceGraphNodeUserProperty* p, const OC3Ent::Face::FxFaceGraphNodeUserProperty& value)
{
    new (p) OC3Ent::Face::FxFaceGraphNodeUserProperty(value);
}

// From src/ThirdParty_FaceFX/0x00A13350_FUN_00A13350.cpp
// FUNCTION: 0x00A13350
void Wrapper::FUN_00A13350(void* p)
{
    if (kind == 3) {
        FxTmp* d = data;
        FxTmp local;
        local.FUN_00A08C90(p);
        int old = d->a;
        int a = local.a;
        int b = local.b;
        d->a = a;
        int size = d->b;
        d->b = b;
        d->c = local.c;
        OC3Ent::Face::FxFree((void*)old, size);
    }
}
