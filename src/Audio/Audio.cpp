// The original translation unit of the object 0x007C4A80..0x007C4B80 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include <math.h>
#include "CClientExoApp.h"
#include "SoundManager.h"
#include "CCCreature.h"

namespace Audio
{
float __stdcall VolumeSliderToDecibels(float slider);

}

extern const float DAT_00AE7110;

class Sub70
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual int vf64();
};

namespace Audio
{
unsigned char __cdecl ShouldPlayMovementSound(CCCreature *creature);

}

#include "Graphics/IRenderableNode.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Math/VectorUA4f.h"
#include "ECBase/ECString.h"
#include <windows.h>
#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"
#include "AnimBaseWield.h"
#include "EffectGUIInfo.h"
#include "Ability.h"
#include "CCObject.h"
#include "CCArea.h"
#include "EC/ChunkManager.h"
#include "Math/Vector4f.h"
#include "SubActions.h"
#include "CAppearance.h"
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "TintBlock.h"
#include <xmmintrin.h>

class CCParty;

// From src/Audio/0x007C4A80_Audio_ShouldPlayMovementSound.cpp
// FUNCTION: 0x007C4A80
unsigned char __cdecl Audio::ShouldPlayMovementSound(CCCreature *creature)
{
    int iVar1;

    if (creature->movementSoundMaterial == 0xd0ed12a || creature->movementSoundMaterial == -0x31f5ac98)
    {
        iVar1 = reinterpret_cast<Sub70 *>(static_cast<SEffectsHolder *>(creature))->vf64();
        if (iVar1 == 3)
        {
            if (g_clientExoApp == 0 || (g_clientExoApp->GetGameMode() != 5 && g_clientExoApp->GetGameMode() != 4))
            {
                return 0;
            }
        }
    }
    return 1;
}

// From src/Game/0x007C4AE0_IsObjectNearCameraFocus.cpp
// FUNCTION: 0x007C4AE0
bool __cdecl IsObjectNearCameraFocus(CCObject *obj)
{
    bool result = false;
    if (obj->visible == result)
    {
        goto done;
    }
    if (obj->GetCreature() != 0 && obj->GetCreature()->modelOnScreen == result)
    {
        goto done;
    }
    {
        CCArea *area = g_clientExoApp->GetControlledCreatureArea();
        if (area != 0 && area->chunkManager_658 != 0)
        {
            struct FocusPoint
            {
                float x, y, z, w;
            } v;
            *(__m128 *)&v = area->chunkManager_658->streamPoint.v;
            float d = Math::Vector4f::DistanceSquaredXY((float *)&v, &obj->position.x);
            result = d < 2500.0f;
        }
    }
done:
    return result;
}
