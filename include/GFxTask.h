#pragma once
#include "GFxResource.h"
#include <windows.h>
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
#include "gfx/GFxTaskManager.h"
#include "GFxLoadVarsTask.h"

// The fields (+0x18..) of the tasks whose destructor bodies are 0x0094DFB0,
// 0x0094F640 and 0x0094F9B0 (their classes have no library name yet): the real
// GFxTask (gfx/GFxTaskManager.h) ends at +0x18. The helper types are nested
// here (unnamed in the library; top-level they clashed with other headers'
// Ref/Object/Owner).
class GFxTaskExt : public GFxTask
{
  public:
    struct Ref
    {
        int unk0, unk4;
        union {
            LONG count;
            volatile LONG unk8;
        };
    };
    struct Callback
    {
        void(__fastcall *unk0)(void *, int);
        void(__fastcall *unk4)(void *, int);
    };
    struct Object
    {
        int unk0, unk4;
        Callback *unk8;
    };
    struct Owner;
    struct OwnerVTable
    {
        void(__fastcall *unk0)(Owner *, int);
        void(__fastcall *release)(Owner *, int);
    };
    struct Owner
    {
        int unk0, unk4;
        OwnerVTable *unk8;
    };
    static __forceinline LONG Dec(Ref *r)
    {
        return InterlockedExchangeAdd(&r->count, -1) - 1;
    }
    virtual void Execute() = 0;
    virtual void OnAbandon(bool);
    Object *unk18;
    Ref *unk1C;
    Ref *unk20;
    union {
        Ref *unk24;
        Object *unk24Object;
    };
    Ref *unk28;
    GFxResource *unk2C;
    void FUN_0094DFB0();
    void FUN_0094F640();
    void FUN_0094F9B0();
};
