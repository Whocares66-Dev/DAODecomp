// The original translation unit of the object 0x0079B550..0x0079B6B0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Gff4/BlockRef.h"
#include "CCTriggerAudioVolume.h"
#include "CCSoundObject.h"
#include "CCSoundObjectPannable.h"
#include "CClientExoApp.h"
#include "CResGFF.h"
#include "Math/Vector4f.h"
#include "Gff4/Template.h"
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

// FUNCTION: 0x0079B550
CCTriggerAudioVolume::CCTriggerAudioVolume() : boundingRadius(0.0f), sounds(0)
{
    unk534 = 4.0f;
}

// FUNCTION: 0x0079B5F0
int CCTriggerAudioVolume::GetDataClass()
{
    return s_dataClass;
}
