#include <windows.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
class GMemory { public: static void __stdcall Free(void*); };
class GRefCountBaseImpl { public: int unk4, unk8, unkC; virtual ~GRefCountBaseImpl() throw(); };
struct Ref { void FUN_00924950(); };
struct RefCounted { int unk0, unk4; volatile LONG unk8; };
struct Embedded { int unk0[4]; void FUN_0099E960(); };
class GFxFontManager : public GRefCountBaseImpl {
public:
    Embedded unk10;
    Ref* unk20;
    RefCounted* unk24;
    int unk28, unk2C;
    Ref* unk30;
    virtual ~GFxFontManager() throw();
};
// Releases owned references and destroys the embedded object.
// FUNCTION: 0x0099FE30
GFxFontManager::~GFxFontManager() throw() {
    _ReadWriteBarrier();
    if (unk30) unk30->FUN_00924950();
    RefCounted* p = unk24;
    if (InterlockedExchangeAdd(&p->unk8, -1) - 1 == 0) GMemory::Free(p);
    if (unk20) unk20->FUN_00924950();
    unk10.FUN_0099E960();
}


