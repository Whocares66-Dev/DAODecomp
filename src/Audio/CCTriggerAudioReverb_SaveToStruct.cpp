// The original translation unit of the object 0x0079A450..0x0079A480 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CCTriggerAudioMusicVolume.h"
#include "CCSoundObject.h"
#include "CCTriggerAudioVolume.h"
#include "CClientExoApp.h"
#include "CResGFF.h"
#include "Gff4/Template.h"
#include "CCTriggerAudioReverb.h"
#include "ECBase/ECString.h"
#include "Gff4/BlockRef.h"
#include "CCSoundObjectPannable.h"
#include "Math/Vector4f.h"
#include "Gff4/RootedFile.h"
#include <xmmintrin.h>
#include <math.h>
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

// From src/Audio/0x0079A450_CCTriggerAudioReverb_SaveToStruct.cpp
// FUNCTION: 0x0079A450
void CCTriggerAudioReverb::SaveToStruct(void *blockRef)
{
    CCTrigger::SaveToStruct(blockRef);
    ((Gff4::BlockRef *)blockRef)->SetStringById(0x3eec, &this->reverbString);
}
