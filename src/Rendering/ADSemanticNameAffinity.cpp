// The original translation unit of the object 0x0046E500..0x0046E670 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Renderer/ADSemanticNameAffinity.h"
#include "Graphics/IRenderableNode.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialSemantic.h"
#include "ECBase/ECString.h"
#include "Renderer/ADIncludesSemanticAffinity.h"
#include "MaterialObjectRef.h"

class ADNodeBase
{
  public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual MaterialObjectRef *GetMaterial();
};

#include <algorithm>
#include <stdarg.h>
#include "Renderer/ISubmissionOperation.h"
#include "Renderer/SOSemanticOverride.h"
#include "Renderer/SOMaterialSort.h"
#include "Renderer/SOSMStartPartition.h"
#include "Renderer/SOSMStopPartition.h"
#include "Renderer/SOSMRenderFadedSpeedTrees.h"
#include "Renderer/SOSMBlurPartition.h"
#include "Renderer/SOSMBindBackbuffer.h"
#include "Renderer/SOSMResetInvisibles.h"
#include "Renderer/SOMaterialObjectInstanceOverride.h"
#include "Renderer/SOFBEffectEventTrigger.h"
#include "Renderer/SOFBEffectStage.h"
#include "Renderer/SODistanceSort.h"
#include "Graphics/ICamera.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "SpeedTree/DrawFadedInstances.h"
#include "Renderer/ShadowMaps.h"
#include <stddef.h>
// SOFBEffectStage.h and SODistanceSort.h set inline_depth(1) and auto_inline(off)
// for other units; restore defaults here so compiler-generated deleting destructors
// fold with ISubmissionOperation's (0x0046F230).
#pragma inline_depth()
#pragma auto_inline(on)

class EffectName : public ECBase::ECString
{
  public:
    __forceinline EffectName(const wchar_t *s) : ECBase::ECString(s)
    {
    }
};

void __cdecl _invalid_parameter_noinfo();

namespace Renderer
{
struct SOMaterialSortNodes
{
    int unk0;
    SQObject **first;
    SQObject **last;
};

void *GetViewState();

} // namespace Renderer

namespace
{
typedef Renderer::SOMaterialObjectInstanceOverride StdLayoutClass0;

typedef char StdOffset0_instanceOverride[offsetof(StdLayoutClass0, instanceOverride) == 0xC ? 1 : -1];

typedef char StdOffset0_enabled[offsetof(StdLayoutClass0, enabled) == 0x10 ? 1 : -1];

} // namespace

#include "Renderer/ADNoShadowCastAffinity.h"

class ADNoShadowCastNode
{
  public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual bool vslot8();
};

// From
// src/Rendering/0x0046E500_Renderer_ADSemanticNameAffinity_ADSemanticNameAffinity.cpp
// FUNCTION: 0x0046E500
Renderer::ADSemanticNameAffinity::ADSemanticNameAffinity(const wchar_t *name)
{
    ECBase::ECString local(name);
    unk4 = Graphics::MaterialSemantic::NameToId(local);
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool Renderer::ADSemanticNameAffinity::vf08()
{
    return false;
}

// From
// src/Rendering/0x0046E5A0_Renderer_ADIncludesSemanticAffinity_ADIncludesSemanticAffinity.cpp
// FUNCTION: 0x0046E5A0
Renderer::ADIncludesSemanticAffinity::ADIncludesSemanticAffinity(const wchar_t *name)
    : cachedSlot(-1), cachedResult(false)
{
    ECBase::ECString s(name);
    affinity = Graphics::MaterialSemantic::NameToId(s);
}

int Renderer::ADIncludesSemanticAffinity::GetKind()
{
    return 5;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool Renderer::ADIncludesSemanticAffinity::vf08()
{
    return false;
}

// FUNCTION: 0x0046E640
int Renderer::SOFBEffectEventTrigger::Get()
{
    return 5;
}

// From src/Rendering/0x0046E650_Renderer_ADNoShadowCastAffinity_Matches.cpp
// FUNCTION: 0x0046E650
bool Renderer::ADNoShadowCastAffinity::Matches(void *node)
{
    return !((ADNoShadowCastNode *)node)->vslot8();
}

Renderer::ADNoShadowCastAffinity *CreateADNoShadowCastAffinityForVerification()
{
    return new Renderer::ADNoShadowCastAffinity;
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
int Renderer::ADNoShadowCastAffinity::GetKind()
{
    return 6;
}

bool Renderer::ADNoShadowCastAffinity::vf08()
{
    return true;
}
