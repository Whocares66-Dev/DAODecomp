#pragma once
#include "gfx/GFxTaskManager.h"
#include <windows.h>
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
class GFxLoader;
// The task's load-state owner and reference-counted blocks: their true names
// are unknown (no library name), so they are nested here instead of sharing a
// global name with GFxLoadProcess.h's Owner or GFxFontManager.h's Ref.
class GFxLoadVarsTask : public GFxTask
{
  public:
    struct Owner;
    struct OwnerVTable
    {
        void(__thiscall *addRef)(Owner *);
    };
    struct Owner
    {
        int unk0, unk4;
        OwnerVTable *unk8;
    };
    struct Ref
    {
        int unk0, unk4;
        LONG count;
        char data[1];
    };
    union {
        Owner *unk18;
        GFxLoader *loader;
    };
    Ref *unk1C;
    Ref *unk20;
    int *unk24;
    int unk28;
    LONG unk2C;
    bool unk30;
    GFxLoadVarsTask(Owner *, Ref **, Ref **) throw();
    virtual ~GFxLoadVarsTask() throw();
    virtual void Execute(); // 0x00952330
    virtual void OnAbandon(bool)
    {
    }
};
