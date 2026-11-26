#include "gfx/GRefCount.h"
#include "GFxResource.h"  // verified class header (tools/adopt.py)
#include "gfx/GFxLoader.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxLoaderImpl.h"

struct Stream { char pad0[0x15]; char unk15; char pad16[0x12]; int unk28, unk2C, unk30; unsigned char* unk34; void FUN_00915C40(int); };

struct ResourceId { unsigned value; ResourceId(unsigned v) : value(v) {} };
class ResourceTableOwner { public: void FUN_0091BB70(ResourceId, GFxResource*); };
struct Loader { char pad0[0x1c]; char unk1C[0xc]; ResourceTableOwner* unk28; int unk2C; Stream unk30; char pad68[0x27c]; int unk2E4; char pad2E8[0x28]; Stream* unk310; };
class GFxButtonCharacterDef : public GFxResource { public: char pad[0x28]; GFxButtonCharacterDef() throw(); void FUN_0096FAC0(Loader*, int); void* operator new(unsigned n) { return GMemory::Alloc(n); } };
void FUN_009105E0(char*, const char*, ...);
// Reads a button character ID, loads its definition, and registers the resource.

struct Obj;
struct ObjOps {
    void* unk0;
    void (__fastcall *func)(Obj* self, int arg);
};
struct Obj {
    int unk0;
    int unk4;
    ObjOps* ops;
};

struct Holder {
    int kind;
    union {
        GFxResource* res;
        Obj* obj;
    };
};

// Releases the held resource according to the kind tag.

// From src/ThirdParty_Scaleform/0x00910D30_FUN_00910D30.cpp
// FUNCTION: 0x00910D30
void __stdcall FUN_00910D30(Loader* loader, int* arg) {
 Stream* stream = loader->unk310;
 if (!stream) stream = &loader->unk30;
 stream->unk15 = 0;
 if (stream->unk2C - stream->unk28 < 2) stream->FUN_00915C40(2);
 int pos = stream->unk28;
 unsigned short id = (stream->unk34[pos+1] << 8) | stream->unk34[pos];
 stream->unk28 = pos + 2;
 FUN_009105E0(loader->unk1C, "  button GFxCharacter loader: CharId = %d\n", id);
 GFxButtonCharacterDef* def = new GFxButtonCharacterDef;
 def->FUN_0096FAC0(loader, *arg);
 if (!loader->unk2E4) loader->unk28->FUN_0091BB70(id, def);
 if (def) def->Release();
}

// From src/ThirdParty_Scaleform/0x009131C0_FUN_009131C0.cpp
// FUNCTION: 0x009131C0
void __fastcall FUN_009131C0(Holder* h)
{
    if (h->kind == 1) {
        h->res->Release();
        return;
    }
    if (h->kind >= 2) {
        h->obj->ops->func(h->obj, 0);
    }
}

// From src/ThirdParty_Scaleform/0x00913D00_FUN_00913D00.cpp
// FUNCTION: 0x00913D00
GFxSWFProcessInfo::GFxSWFProcessInfo() throw() : Stream(0, 0, 0)
{
}
