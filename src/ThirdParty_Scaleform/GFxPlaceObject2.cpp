#include "../../include/GFxPlaceObject2.h"
#include <new>
#include "Graphics/IMemoryFootprint.h"

struct Value { int x; Value() {} Value(int v):x(v){} Value(const Value& v):x(v.x){} };

struct Outer { void FUN_00965110(int, Value); };

struct DataRef { char pad[8]; void (**vt)(); };

struct Data { GRenderer::Cxform cx; GMatrix2D matrix; int a; float b; int c; Value value; short d; char e,f; DataRef* ref; Data() throw() { matrix.SetIdentity(); b=0.0; value.x=0x40000; ref=0; e=0; f=0; c=0; d=0; a=0; } };

struct GFxSprite;



struct GFxSprite : Outer { GFxPlaceObject2* FUN_00967120(Data*,int*,int,Value,int); };

__forceinline void InitializePlacement(GRenderer::Cxform* p) {
 GMatrix2D* m = (GMatrix2D*)(p + 1);
 m->SetIdentity();
 *(volatile int*)((char*)p + 0x44) = 0x40000;
 *(volatile int*)((char*)p + 0x4c) = 0;
 *(volatile float*)((char*)p + 0x3c) = 0.0f;
 *((volatile char*)p + 0x4a) = 0;
 *((volatile char*)p + 0x4b) = 0;
 *(volatile int*)((char*)p + 0x40) = 0;
 *(volatile short*)((char*)p + 0x48) = 0;
 *(volatile int*)((char*)p + 0x38) = 0;
}

namespace Physics {
class JointPrototype : public Graphics::IMemoryFootprint {
public:
    JointPrototype();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~JointPrototype();
    JointPrototype* ScalarDeletingDtor(unsigned flags);
};
}

// From src/ThirdParty_Scaleform/0x0094DAB0_FUN_0094DAB0.cpp
// FUNCTION: 0x0094DAB0
void GFxPlaceObject2::vfunction9(unsigned* param_1)
{
    param_1[0] = field_0x4C;
    param_1[1] = 0x40000;
}

// From src/ThirdParty_Scaleform/0x0094ECC0_FUN_0094ECC0.cpp
// FUNCTION: 0x0094ECC0
void GFxPlaceObject2::FUN_0094ECC0(GFxSprite* sprite,int arg) {
 switch(unk5C) {
 case 0: { Value* v; if(unk4 == 4) v=(Value*)&unk50; else { arg=0x40000; v=(Value*)&arg; } sprite->FUN_00965110(field_0x4C, *v); break; }
 case 1: { Data data; int n=arg; int flags=1; if(unk57) flags|=4; if(unk56) flags|=2; if(unk44) flags|=8; if(unk58.p) flags|=16; if(sprite->FUN_00967120(&data,&n,field_0x4C,Value(0x40000),flags)) FUN_0094D950((int*)&data,(int*)sprite,-1); if(data.ref) { typedef void (__fastcall *Fn)(DataRef*,int); ((Fn)data.ref->vt[1])(data.ref,0); } break; }
 case 2: { Data data; int n=arg; int flags=0; if(unk57) flags|=4; if(unk56) flags|=2; if(unk44) flags|=8; if(unk58.p) flags|=16; GFxPlaceObject2* p=sprite->FUN_00967120(&data,&n,field_0x4C,Value(0x40000),flags); if(p) p->FUN_0094D950((int*)&data,(int*)sprite,n); if(data.ref) { typedef void (__fastcall *Fn)(DataRef*,int); ((Fn)data.ref->vt[1])(data.ref,0); } break; }
 }
}

// From src/ThirdParty_Scaleform/0x00956200_FUN_00956200.cpp
// FUNCTION: 0x00956200
GFxPlaceObject2::GFxPlaceObject2() {
 InitializePlacement(&colorTransform);
 arr.data = 0; arr.size = 0; arr.capacity = 0; unk4 = 0; unk8 = 0; unk5C = 0;
}

// From src/ThirdParty_Scaleform/0x00956260_FUN_00956260.cpp
// FUNCTION: 0x00956260
void GFxPlaceObject2::NoOp_4(void* param)
{
    FUN_0094D950((int*)&colorTransform, (int*)param, -1);
}

// From src/ThirdParty_Scaleform/0x00956280_FUN_00956280.cpp
// FUNCTION: 0x00956280
GFxPlaceObject2::~GFxPlaceObject2() throw() {
 unsigned n = arr.size;
 for (unsigned i=0; i<n; ++i) { Entry* e = arr.data[i]; if (e) { Ref* r=e->ref; if (r) r->vt->release(r, 0); GMemory::Free(e); } }
 arr.clear();
 if (unk8) GMemory::Free(unk8);
}

// From src/ThirdParty_Scaleform/0x009575C0_FUN_009575C0.cpp
// FUNCTION: 0x009575C0
GFxPlaceObject2* GFxPlaceObject2::ScalarDeletingDtor(unsigned flags)
{
    this->GFxPlaceObject2::~GFxPlaceObject2();
    if (flags & 1)
        ::operator delete(this);
    return this;
}


