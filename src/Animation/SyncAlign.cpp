// The original translation unit of the object 0x0069F810..0x0069F930 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include <math.h>
#include <xmmintrin.h>
#include "SyncAlign.h"
#include "CCCreature.h"
#include "CAppearance.h"
#include "CClientExoApp.h"
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "CRules.h"
#include "GraphicsStructures/Object.h"
#include "Graphics/IBaseObject.h"
#include "ECBase/ECString.h"
#include "GraphicsStructures/ObjectNode.h"

__forceinline void *operator new(unsigned int, Quaternion *p)
{
    return p;
}

extern CRules *g_rules;

namespace Math
{
float __cdecl HomogeneousLength(float *);

}

static __forceinline const ECBase::ECString *AddressOf(const ECBase::ECString &s)
{
    return &s;
}

static __forceinline GraphicsStructures::Object *GraphicsObjectOf(CCCreature *creature)
{
    Graphics::IBaseObject *c = creature->GetAnimation()->modelLods->currentModel;
    return c != 0 ? (GraphicsStructures::Object *)((char *)c - 8) : 0;
}

static __forceinline RootMotion *GetRootMotion(AnimBase *anim)
{
    return &anim->rootMotion;
}

static __forceinline void RebaseRootMotion(CCCreature *creature, Math::Vector4f *a, Math::Vector4f *b)
{
    GetRootMotion(creature->GetAnimation())->Rebase(a, b);
}

static __forceinline void CopyVector(Math::Vector4f &dst, const Math::Vector4f &src)
{
    if (&dst != &src)
        dst = src;
}

static __forceinline void SetIdentity(Math::Vector4f &value)
{
    value.x = 0.0f;
    value.y = 0.0f;
    value.z = 0.0f;
    value.w = 1.0f;
}

namespace ECMemory
{
void Free(void *p);

}

#include "CreaturePool.h"
#include "ECMemory/ECMemory.h"
#include "ECMemory/Pools.h"
#include <new>
#include "ScriptVariableNames.h"
#include "ClampedUnitFloat.h"
#include "Rect.h"

// From src/Animation/0x0069F810_SyncAlign_IsRatePositive.cpp
// FUNCTION: 0x0069F810
bool SyncAlign::IsRatePositive()
{
    if (record != 0)
    {
        return record->rate > 9.999999974752427e-07f ? 1 : 0;
    }
    return false;
}

// From src/Animation/0x0069F840_SyncAlign_IsRateNegative.cpp
// FUNCTION: 0x0069F840
bool SyncAlign::IsRateNegative()
{
    if (record != 0)
    {
        return record->rate < -9.999999974752427e-07f ? 1 : 0;
    }
    return false;
}

float SyncAlign::s_dwarfOffset = 1.0f;

// From src/World/0x0069F870_CreaturePool_CreaturePool_conststd_wstring.cpp
// FUNCTION: 0x0069F870
CreaturePool::CreaturePool(const ECBase::ECString &name)
{
    nameMember = name;
    flag1C = true;
}

// From src/Core/0x0053DEF0_RandomUnitFloat.cpp
// Candidate for 0x0053DEF0 RandomUnitFloat. Check: python tools/daocheck.py
// <this file>

extern unsigned int g_randomState;

// From src/Core/0x007CD860_GetDoubleAtOffset.cpp
// Candidate for 0x007CD860 GetDoubleAtOffset. Check: python tools/daocheck.py
// <this file> Put the declarations it needs above (classes, callees, globals),
// then the function.

// FUNCTION: 0x0069F8D0
void ClampedUnitFloat::SetValue(float value)
{
    if (value != 0.0f && value != 1.0f)
    {
        interrupted = 0;
    }
    float r;
    if (value > 0.0f && value < 1.0f)
        r = value;
    else if (!(value > 0.0f))
        r = 0.0f;
    else
        r = 1.0f;
    progress.Set(r);
}
