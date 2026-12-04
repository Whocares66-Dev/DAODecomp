// The original translation unit of the object 0x0079ACF0..0x0079ADD0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CCTriggerAreaTransition.h"
#include "CCTriggerAudioMusicVolume.h"
#include "CCTriggerAudioVolume.h"
#include "CCTriggerTrap.h"
#include "Math/Vector4f.h"
#include "Math/Vector3f.h"
#include "CCTrigger.h"
#include "Gff4/RootedFile.h"
#include "Gff4/BlockRef.h"
#include <math.h>
#include <xmmintrin.h>
#include <string>
#include <vector>
#include "CCObject.h"
#include "CCArea.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include "CCModule.h"
#include "CScriptEvent.h"
#include "ObjectTimer.h"
#include "Clock.h"
#include "ResRef.h"
#include "CResRef.h"
#include "CResGFF.h"
#include "CExoGFF.h"
#include "Gff4/Template.h"

__forceinline float Abs(float v)
{
    return (float)fabs(v);
}

namespace SaveSchema
{
void __cdecl AddObjectEventScriptField(void *builder, void *arg);

void __cdecl AddCommandListAndActionQueueFields(Gff4::Template *builder, void *arg);

} // namespace SaveSchema

extern const unsigned char DAT_00B593FE;

// The default arguments are distinct temporaries with their own lifetimes (Load
// 0x0079A1D0).

// By-value construction preserves the temporary and its cleanup at the
// assignment.

#include "CCSoundObject.h"
#include "CCTriggerAudioReverb.h"
#include "ECBase/ECString.h"
#include "CCSoundObjectPannable.h"
#include <intrin.h>
#pragma intrinsic(_WriteBarrier)

// An element of the sound list, or the static default past the end.

static __forceinline float LengthXYZ(const Math::Vector4f &v)
{
    return (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

static __forceinline float LengthXYZ(__m128 v)
{
    Math::Vector4f t;
    t.v = v;
    return (float)sqrt(t.x * t.x + t.y * t.y + t.z * t.z);
}

// FUNCTION: 0x0079ACF0
void CCTrigger::RemoveFromArea()
{
    CCArea *area = this->Area();
    if (area != 0)
    {
        unsigned int id = CGameObject_data.Get();
        area->triggerAndAreaOfEffectIds.RemoveValue(id);
        id = CGameObject_data.Get();
        if (area->trapIds.VectorContains(id) == true)
        {
            id = CGameObject_data.Get();
            area->trapIds.RemoveValue(id);
        }
    }
    CCObject::RemoveFromArea();
}

// From src/Audio/0x0079AD70_CCTriggerAudioVolume_RemoveFromArea.cpp
// FUNCTION: 0x0079AD70
void CCTriggerAudioVolume::RemoveFromArea()
{
    CCTrigger::RemoveFromArea();
    unsigned int n = sounds.Size();
    for (unsigned int i = 0; i < n; ++i)
    {
        unsigned int *p;
        if (i >= sounds.Size())
        {
            p = &FixedArray<unsigned int>::s_default;
        }
        else
        {
            p = &sounds.Data()[i];
        }
        CCSoundObject *obj = g_clientExoApp->GetSoundObjectById(*p);
        obj->RemoveFromArea();
    }
}
