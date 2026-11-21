#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"  // verified class header (tools/adopt.py)

struct GASObjectInterface { virtual ~GASObjectInterface() throw(); int pad; };

struct State { int unk0, unk4, unk8; };
void __fastcall FUN_00980BF0(State*);
void __fastcall FUN_00924F90(void*);
void __fastcall FUN_00926390(void*);
namespace GMemory { void __stdcall Free(void*); }
struct GASObject : GRefCountBaseImpl, GASObjectInterface {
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

