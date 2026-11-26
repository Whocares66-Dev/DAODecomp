#include "OC3Ent/Face/FxObject.h"
#include "OC3Ent/Face/FxNamedObject.h"

int DAT_00C4BD94;
int FUN_00A106D0();
void __fastcall FUN_00A0DB80(int self);
int DAT_00C4BD98;
int FUN_00A10760();
int DAT_00C4BD9C;
int FUN_00A107F0();
int DAT_00C4BDA0;
int FUN_00A12A70();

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
OC3Ent::Face::FxClass* fun_00A10120();
OC3Ent::Face::FxObject* __cdecl ReturnZero();
// Creates class metadata for FxLinearLinkFn.

struct FxName;
void __fastcall FUN_00A0CCF0(FxName**);
namespace OC3Ent { namespace Face {
void FxFree(void*, int);
class FxName { public: ~FxName(); };
struct FxArray {
 void* data; int size; int count;
 ~FxArray() { FxFree(data, size); data = 0; count = 0; size = 0; }
};
struct FxNameArray {
 ::FxName* data; int size; int count;
 ~FxNameArray() { FUN_00A0CCF0(&data); }
};
class FxLinkFn : public FxNamedObject {
 public: FxArray unk08; FxNameArray unk14; virtual ~FxLinkFn();
};
} }
// Destroys the link function and its arrays.

struct UnknownArchive;
struct UnknownObject {
    virtual void v0();
    virtual void v1();
    virtual void v2(int);
};
struct UnknownArchive {
    int unk0;
    int unk4;
    unsigned short FUN_00A0F520(const char*, int, int);
};
struct UnknownParameters {
    void FUN_00A10B90(UnknownArchive*);
};
void __cdecl FUN_00A11620(UnknownArchive*, UnknownObject**);
// Reads link function parameters and releases a legacy object when needed.

namespace OC3Ent { namespace Face {
class FxQuadraticLinkFn {
public:
    ~FxQuadraticLinkFn();
    FxQuadraticLinkFn* vfunction3(unsigned char flags);
};
void FxFree(void* p, int size);
}}

namespace OC3Ent { namespace Face {
class FxSqrtLinkFn {
public:
    ~FxSqrtLinkFn();
    FxSqrtLinkFn* vfunction3(unsigned char flags);
};
void FxFree(void* p, int size);
}}

namespace OC3Ent { namespace Face {
class FxInverseLinkFn {
public:
    ~FxInverseLinkFn();
    FxInverseLinkFn* vfunction3(unsigned char flags);
};
void FxFree(void* p, int size);
}}

// From src/ThirdParty_FaceFX/0x00A102E0_FUN_00A102E0.cpp
// FUNCTION: 0x00A102E0
OC3Ent::Face::FxClass* fun_00A102E0() {
 return new OC3Ent::Face::FxClass("FxLinearLinkFn", 0, (int)(DAT_00C4BD6C ? DAT_00C4BD6C : (DAT_00C4BD6C = fun_00A10120())), 0x3c, ReturnZero);
}

// From src/ThirdParty_FaceFX/0x00A10CA0_FUN_00A10CA0.cpp
// FUNCTION: 0x00A10CA0
OC3Ent::Face::FxLinkFn::~FxLinkFn() {}

// From src/ThirdParty_FaceFX/0x00A11480_FUN_00A11480.cpp
// FUNCTION: 0x00A11480
void FUN_00A11480()
{
  int v = DAT_00C4BD94;
  if (v == 0) {
    v = FUN_00A106D0();
    DAT_00C4BD94 = v;
  }
  FUN_00A0DB80(v);
}

// From src/ThirdParty_FaceFX/0x00A11540_FUN_00A11540.cpp
// FUNCTION: 0x00A11540
void FUN_00A11540()
{
  int v = DAT_00C4BD98;
  if (v == 0) {
    v = FUN_00A10760();
    DAT_00C4BD98 = v;
  }
  FUN_00A0DB80(v);
}

// From src/ThirdParty_FaceFX/0x00A11600_FUN_00A11600.cpp
// FUNCTION: 0x00A11600
void FUN_00A11600()
{
  int v = DAT_00C4BD9C;
  if (v == 0) {
    v = FUN_00A107F0();
    DAT_00C4BD9C = v;
  }
  FUN_00A0DB80(v);
}

// From src/ThirdParty_FaceFX/0x00A118E0_FUN_00A118E0.cpp
// FUNCTION: 0x00A118E0
UnknownArchive* __cdecl FUN_00A118E0(UnknownArchive* archive, UnknownParameters* params)
{
    unsigned short version = archive->FUN_00A0F520("FxLinkFnParameters", 1, 1);
    params->FUN_00A10B90(archive);
    if ((archive->unk4 == 0 || archive->unk4 == 1) && version < 1) {
        UnknownObject* object = 0;
        FUN_00A11620(archive, &object);
        if (object) object->v2(1);
    }
    return archive;
}

// From src/ThirdParty_FaceFX/0x00A11C90_FUN_00A11C90.cpp
// FUNCTION: 0x00A11C90
OC3Ent::Face::FxQuadraticLinkFn* OC3Ent::Face::FxQuadraticLinkFn::vfunction3(unsigned char flags)
{
    this->~FxQuadraticLinkFn();
    if ((flags & 1) != 0)
        OC3Ent::Face::FxFree(this, 0x3c);
    return this;
}

// From src/ThirdParty_FaceFX/0x00A11E70_FUN_00A11E70.cpp
// FUNCTION: 0x00A11E70
OC3Ent::Face::FxSqrtLinkFn* OC3Ent::Face::FxSqrtLinkFn::vfunction3(unsigned char flags)
{
    this->~FxSqrtLinkFn();
    if ((flags & 1) != 0)
        OC3Ent::Face::FxFree(this, 0x3c);
    return this;
}

// From src/ThirdParty_FaceFX/0x00A11FF0_FUN_00A11FF0.cpp
// FUNCTION: 0x00A11FF0
OC3Ent::Face::FxInverseLinkFn* OC3Ent::Face::FxInverseLinkFn::vfunction3(unsigned char flags) {
    this->~FxInverseLinkFn();
    if ((flags & 1) != 0)
        OC3Ent::Face::FxFree(this, 0x3c);
    return this;
}

// From src/ThirdParty_FaceFX/0x00A12B40_FUN_00A12B40.cpp
// FUNCTION: 0x00A12B40
void FUN_00A12B40()
{
  int v = DAT_00C4BDA0;
  if (v == 0) {
    v = FUN_00A12A70();
    DAT_00C4BDA0 = v;
  }
  FUN_00A0DB80(v);
}
