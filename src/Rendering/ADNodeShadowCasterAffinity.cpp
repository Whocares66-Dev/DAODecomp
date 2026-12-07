// The original translation unit of the object 0x0046E290..0x0046E9F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "ECBase/ECString.h"
#include "Graphics/IRenderableNode.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialSemantic.h"
#include "MaterialObjectRef.h"
#include "Renderer/ADAlways.h"
#include "Renderer/ADAttributeAffinity.h"
#include "Renderer/ADClassAffinity.h"
#include "Renderer/ADIncludesSemanticAffinity.h"
#include "Renderer/ADMaterialNameAffinity.h"
#include "Renderer/ADMultiPassAffinity.h"
#include "Renderer/ADNoShadowCastAffinity.h"
#include "Renderer/ADNodeInvisibleShadowCasterAffinity.h"
#include "Renderer/ADNodeShadowCasterAffinity.h"
#include "Renderer/ADSemanticNameAffinity.h"
#include "Renderer/SOFBEffectEventTrigger.h"
#include "Renderer/SubmissionQueueProgram.h"
#include <new>

namespace Renderer
{
namespace ShadowMaps
{
unsigned int __cdecl GetPartitionMask(int index);
}
} // namespace Renderer

// FUNCTION: 0x0046E290
bool Renderer::ADClassAffinity::Matches(Graphics::IRenderableNode *node)
{
    Graphics::MaterialObjectInstance *m =
        (Graphics::MaterialObjectInstance *)node->GetMaterialInstance();
    if (m != 0)
    {
        if ((m->GetCategories() & mask) != 0)
            return true;
    }
    return false;
}

// FUNCTION: 0x0046E2C0
void Renderer::ADClassAffinity::Merge(IAffinityDirective *other)
{
    if (other->GetKind() == 1)
    {
        maskLow |= static_cast<ADClassAffinity *>(other)->maskLow;
        maskHigh |= static_cast<ADClassAffinity *>(other)->maskHigh;
    }
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
int Renderer::ADClassAffinity::GetKind()
{
    return 1;
}

bool Renderer::ADClassAffinity::vf08()
{
    return true;
}

// FUNCTION: 0x0046E2F0
void Renderer::ADAttributeAffinity::Merge(IAffinityDirective *other)
{
    if (other->GetKind() == 2)
    {
        attributeMask |= static_cast<ADAttributeAffinity *>(other)->attributeMask;
    }
}

void Renderer::IAffinityDirective::Merge(IAffinityDirective *)
{
}

bool Renderer::ADAttributeAffinity::vf08()
{
    return true;
}

// FUNCTION: 0x0046E320
bool Renderer::ADMaterialNameAffinity::Matches(Graphics::IRenderableNode *node)
{
    char r = ((ECBase::ECString *)static_cast<MaterialObjectRef *>(node->GetMaterialInstance())->GetName())
                 ->EqualsNoCase(name);
    if (r == 1)
        return true;
    return false;
}

// FUNCTION: 0x0046E350
bool Renderer::ADSemanticNameAffinity::Matches(Graphics::IRenderableNode *node)
{
    Graphics::MaterialObjectInstance *m =
        (Graphics::MaterialObjectInstance *)node->GetMaterialInstance();
    if (m->GetSemantic()->GetId() == unk4)
        return true;
    return false;
}

// FUNCTION: 0x0046E380
bool Renderer::ADIncludesSemanticAffinity::Matches(Graphics::IRenderableNode *node)
{
    bool result = false;
    MaterialObjectRef *ref = static_cast<MaterialObjectRef *>(node->GetMaterialInstance());
    if (ref != 0)
    {
        typedef int (MaterialObjectRef::*SlotQuery)();
        SlotQuery query = reinterpret_cast<SlotQuery>(&MaterialObjectRef::CallShaderSlot3);
        int v = (ref->*query)();
        if (v != cachedSlot)
        {
            cachedSlot = v;
            cachedResult = ((Graphics::MaterialObjectInstance *)ref)->HasSemanticAffinity(affinity);
        }
        result = cachedResult;
    }
    return result;
}

int Renderer::ADMaterialNameAffinity::GetKind()
{
    return 3;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Renderer::ADMaterialNameAffinity::Merge(IAffinityDirective *)
{
}

// FUNCTION: 0x0046E3D0
void Renderer::ADNodeShadowCasterAffinity::Merge(IAffinityDirective *other)
{
    if (other->GetKind() == 7)
        partitionMask |= static_cast<ADNodeShadowCasterAffinity *>(other)->partitionMask;
}

// FUNCTION: 0x0046E400 Renderer::IAffinityDirective::~IAffinityDirective
// FUNCTION: 0x0046E410
Renderer::ADMaterialNameAffinity::ADMaterialNameAffinity(const wchar_t *n)
{
    name.Assign(n);
}

// FUNCTION: 0x0046E480
Renderer::ADMaterialNameAffinity::~ADMaterialNameAffinity()
{
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool Renderer::ADMaterialNameAffinity::vf08()
{
    return false;
}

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

// FUNCTION: 0x0046E650
bool Renderer::ADNoShadowCastAffinity::Matches(Graphics::IRenderableNode *node)
{
    return !node->slot08();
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

// FUNCTION: 0x0046E670
bool Renderer::ADMultiPassAffinity::Matches(Graphics::IRenderableNode *node)
{
    char c = node->IsMultiPass();
    return c == multiPass;
}

inline Renderer::ADMultiPassAffinity::ADMultiPassAffinity()
{
}

// FUNCTION: 0x0046E690
Renderer::ADNodeShadowCasterAffinity::ADNodeShadowCasterAffinity(int partition)
{
    partitionMask = ShadowMaps::GetPartitionMask(partition);
}

// FUNCTION: 0x0046E6F0
bool Renderer::ADNodeShadowCasterAffinity::Matches(Graphics::IRenderableNode *node)
{
    if (partitionMask & node->data.partitionMask)
        return true;
    return false;
}

namespace Renderer
{
// FUNCTION: 0x0046E720
ADNodeInvisibleShadowCasterAffinity::ADNodeInvisibleShadowCasterAffinity(int partition)
    : ADNodeShadowCasterAffinity(partition)
{
}
} // namespace Renderer

// FUNCTION: 0x0046E750
bool Renderer::ADNodeInvisibleShadowCasterAffinity::Matches(Graphics::IRenderableNode *node)
{
    if (partitionMask & node->data.partitionMask)
    {
        if (node->flags & 0x10000)
            return true;
    }
    return false;
}

int Renderer::ADMultiPassAffinity::GetKind()
{
    return 9;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool Renderer::ADNodeShadowCasterAffinity::vf08()
{
    return true;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool Renderer::ADNodeInvisibleShadowCasterAffinity::vf08()
{
    return false;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Renderer::ADNodeInvisibleShadowCasterAffinity::Merge(IAffinityDirective *)
{
}

namespace Renderer
{
__forceinline void InitializeAffinity(ADClassAffinity *p, int a, int b)
{
    new (p) ADClassAffinity;
    p->maskLow = b;
    p->maskHigh = a;
}

__forceinline void InitializeAffinity(ADAttributeAffinity *p, int a)
{
    new (p) ADAttributeAffinity;
    p->attributeMask = a;
}

__forceinline void InitializeAffinity(ADMultiPassAffinity *p, unsigned char b)
{
    new (p) ADMultiPassAffinity;
    p->multiPass = b;
}

// FUNCTION: 0x0046E770
void *__cdecl CreateAffinityDirective(int type, void *arg)
{
    switch (type)
    {
    case 0:
        return new ADAlways();
    case 1: {
        ADClassAffinity *p = (ADClassAffinity *)::operator new(sizeof(ADClassAffinity));
        if (p)
        {
            InitializeAffinity(p, ((const int *)arg)[1], ((const int *)arg)[0]);
            return p;
        }
        break;
    }
    case 2: {
        ADAttributeAffinity *p = (ADAttributeAffinity *)::operator new(sizeof(ADAttributeAffinity));
        if (p)
        {
            InitializeAffinity(p, ((const int *)arg)[0]);
            return p;
        }
        break;
    }
    case 3:
        return new ADMaterialNameAffinity((const wchar_t *)arg);
    case 4:
        return new ADSemanticNameAffinity((const wchar_t *)arg);
    case 5:
        return new ADIncludesSemanticAffinity((const wchar_t *)arg);
    case 6:
        return new ADNoShadowCastAffinity();
    case 7:
        return new ADNodeShadowCasterAffinity(*(const int *)arg);
    case 8:
        return new ADNodeInvisibleShadowCasterAffinity(*(const int *)arg);
    case 9: {
        ADMultiPassAffinity *p = (ADMultiPassAffinity *)::operator new(sizeof(ADMultiPassAffinity));
        if (p)
        {
            InitializeAffinity(p, *(const unsigned char *)arg);
            return p;
        }
        break;
    }
    }
    return 0;
}
} // namespace Renderer

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool Renderer::ADMultiPassAffinity::vf08()
{
    return false;
}
