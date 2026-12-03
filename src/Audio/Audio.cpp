#include <math.h>
#include "CClientExoApp.h"
#include "SoundManager.h"

namespace Audio
{
float __stdcall VolumeSliderToDecibels(float slider);
} // namespace Audio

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

#include "CCCreature.h"

namespace Audio
{
unsigned char __cdecl ShouldPlayMovementSound(CCCreature *creature);
}

// From src/Audio/0x005B6110_Audio_DecibelsToGain.cpp
// FUNCTION: 0x005B6110
float SoundManager::DecibelsToGain(float decibels)
{
    float t = decibels / 20.0;
    float g = (float)pow(10.0, (double)t);
    *(volatile float *)&g = g;
    if (DAT_00AE7110 >= g)
    {
        volatile float z = 0.0f;
        return z;
    }
    if (g > 1.0f)
    {
        volatile float o = 1.0f;
        return o;
    }
    return g;
}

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
