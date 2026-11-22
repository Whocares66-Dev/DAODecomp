#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)

struct State { int unk0, unk4, unk8; };
void __fastcall FUN_00980BF0(State*);
void __fastcall FUN_00924F90(void*);
void __fastcall FUN_00926390(void*);
namespace GMemory { void __stdcall Free(void*); }
struct GASObject : GRefCountBaseImpl, GASObjectInterface {
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual bool vf13(GASEnvironment*, char*, GASValue*);
    virtual void vf15();
    int unk18;
    State unk1C;
    void* unk28;
    int unk2C;
    virtual ~GASObject() throw() {
        void* p = unk28;
        if (p) { FUN_00926390(p); GMemory::Free(p); }
        FUN_00980BF0(&unk1C);
        FUN_00924F90(&unk18);
    }
};
struct GASBitmapData {
    GASObject object;
    GFxResource* resource;
    ~GASBitmapData() throw();
};
// Releases the resource and destroys its object bases.
// FUNCTION: 0x009A52F0
GASBitmapData::~GASBitmapData() throw() {
    if (resource) resource->Release();
}

