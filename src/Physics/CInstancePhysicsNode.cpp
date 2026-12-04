// The original translation unit of the object 0x0052D5E0..0x0052D6D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#ifndef WIN32
#define WIN32
#endif
#include "CInstancePhysicsNode.h"
#include <windows.h>
#include <fmod.hpp>
#include <fmod_event.hpp>
#include <math.h>
#include <new>
#include "EclipsePrivate/CContentRenderer_FMOD.h"
#include "EclipsePrivate/CContentBank_FMOD.h"
#include "EclipsePrivate/CContent_FMOD.h"
#include "EclipsePrivate/CMusicThemeContent_FMOD.h"
#include "EclipsePrivate/CategoryData.h"
#include "EclipsePrivate/ReverbChannelGroup.h"
#include "ECBase/ECDynArray.h"
#include "Math/Vector3.h"
#include "FMODFileHandle.h"
#include "ECMemory/Pools.h"
#include "ECResMan/ResMan.h"
#include "ECFileAccess/Aliases.h"
#include "ECFileAccess/FileAccess.h"

extern FMOD::System *g_fmodSystem;

extern FMOD::EventSystem *g_fmodEventSystem;

extern unsigned char g_fmodUp;

extern const unsigned char DAT_00AF0460;

extern const unsigned int DAT_00AF0444;

extern const unsigned int DAT_00AF0458;

void *__cdecl GetReverbChannelGroup(unsigned int index);

void __cdecl ReleaseAudioCategoryTable();

bool __cdecl SetReverbChannelGroupPreset(int index, const ECBase::ECString &name, float unused, float time);

namespace EclipsePrivate
{
extern ECBase::ECDynArray<ReverbChannelGroup *> g_reverbChannelGroups;

extern ReverbChannelGroup *g_nullReverbChannelGroup;

static __forceinline ReverbChannelGroup *&ReverbGroupAt(unsigned index)
{
    if (index < g_reverbChannelGroups.InlineSize())
    {
        return g_reverbChannelGroups.CheckedAt(index);
    }
    return g_nullReverbChannelGroup;
}

static __forceinline void ApplyCategory(CategoryData *cat, const float *gain, const float *volume, const float *pitch)
{
    if (gain && cat->duckVolume > *gain)
        cat->duckVolume = *gain;
    if (volume)
        cat->pitch = *volume;
    if (pitch && (float)fabs(cat->duckPitch) < (float)fabs(*pitch))
        cat->duckPitch = *pitch;
}

} // namespace EclipsePrivate

static __forceinline bool ShouldAppendNewline(ECBase::ECString *outText, unsigned lines)
{
    return outText->length() / 100 > lines;
}

static __forceinline bool FmodSucceeded(int result)
{
    return result == FMOD_OK;
}

// From src/Physics/0x0052D5E0_CInstancePhysicsNode_CInstancePhysicsNode.cpp
// FUNCTION: 0x0052D5E0
CInstancePhysicsNode::CInstancePhysicsNode(Physics::ISimulatable *owner, const Math::Vector3f &p, const void *q)
    : unk4(0), owner(owner)
{
    __declspec(align(16)) Math::Vector3f v;
    v.x = p.x;
    v.y = p.y;
    v.z = p.z;
    Math::Matrix4x4f::FromQuaternionTranslation(&worldRows[0], q, &v);
}

// From src/Physics/0x0052D670_CInstancePhysicsNode_GetWorldMatrix.cpp
// FUNCTION: 0x0052D670
void CInstancePhysicsNode::GetWorldMatrix(void *outMatrix)
{
    __m128 *out = (__m128 *)outMatrix;
    out[0] = worldRows[0];
    out[1] = worldRows[1];
    out[2] = worldRows[2];
    out[3] = worldRows[3];
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void CInstancePhysicsNode::MarkPhysicsMoved()
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void CInstancePhysicsNode::Update()
{
}

// folded in the exe with the shared mov eax,[ecx+4] getter (0x00A222A0)
Physics::PhysicsActor *CInstancePhysicsNode::GetPhysicsActor()
{
    return unk4;
}

// the exe folds this trivial body with Stub::GetDword_0x50 (0x00875220)
Physics::ISimulatable *CInstancePhysicsNode::GetOwnerSimulatable()
{
    return owner;
}

// The linker folded this callback into an identical body (0x0052D6C0).
// FUNCTION: 0x0052D6C0
void *F_CALLBACK FMODMemoryAllocCallback(unsigned int size, FMOD_MEMORY_TYPE type)
{
    return ::operator new(size);
}
