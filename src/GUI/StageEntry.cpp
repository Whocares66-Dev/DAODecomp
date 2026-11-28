#include "GameModePartyPicker.h"
#include "CCVisualEffect.h"
#include "VfxManager.h"
#include "CCCreature.h"
#include "SmartData/Attribute.h"
#include "Stub.h"
#include "VisualEffectParams.h"

namespace
{
// the effect arguments PlaceEffect builds on the stack (row left unset; FreeBuffer_0xC frees the tint)
class StagePlaceArgs : public VisualEffectParams
{
  public:
    StagePlaceArgs()
    {
        owner = -1;
        scale = 1.0f;
        tint = 0;
    }
    ~StagePlaceArgs()
    {
        reinterpret_cast<Stub *>(this)->FreeBuffer_0xC();
    }
};
} // namespace

// FUNCTION: 0x00765400
void GameModePartyPicker::StageEntry::EndEffect(char immediate)
{
    unsigned int handle = vfxHandle;
    if (handle != 0xffffffff)
    {
        if (state != 1 && state != 7)
        {
            VfxManager::Get()->Remove(handle, false);
            vfxHandle = -1;
            return;
        }
        VfxManager::Get()->StartHeldEffect(handle);
        if (immediate != 0)
        {
            CCVisualEffect *fx = VfxManager::Get()->Find(vfxHandle);
            if (fx != 0)
            {
                fx->AdvancePhase();
            }
        }
    }
}

// FUNCTION: 0x007657C0
bool __stdcall operator<(GameModePartyPicker::StageEntry a, GameModePartyPicker::StageEntry b)
{
    bool r = a.sortKey < b.sortKey;
    return r;
}

// From src/GUI/0x00765F90_GameModePartyPicker_StageEntry_PlaceEffect.cpp
// FUNCTION: 0x00765F90
void GameModePartyPicker::StageEntry::PlaceEffect()
{
    if (vfxHandle == -1)
    {
        if (vfx != 0)
        {
            StagePlaceArgs a;
            a.f0 = vfx;
            a.owner = clone->CGameObject_data.Get();
            vfxHandle = VfxManager::Get()->Place(&a, -1, 1, 0, 0, 0);
        }
    }
}
