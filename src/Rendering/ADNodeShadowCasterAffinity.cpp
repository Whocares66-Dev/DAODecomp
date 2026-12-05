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

class ADMultiPassNode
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
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual char vslot15();
};

struct ADNodeShadowCasterNode
{
    int vtable;
    unsigned partitionMask;
};

struct ADNodeInvisibleShadowCasterNode
{
    int vtable;
    unsigned partitionMask;
    int pad8[7];
    unsigned flags24;
};

// FUNCTION: 0x0046E290
bool Renderer::ADClassAffinity::Matches(void *node)
{
    Graphics::MaterialObjectInstance *m =
        (Graphics::MaterialObjectInstance *)((Graphics::IRenderableNode *)node)->GetMaterialInstance();
    if (m != 0)
    {
        if ((m->GetCategories() & mask) != 0)
            return true;
    }
    return false;
}

// FUNCTION: 0x0046E2C0
void Renderer::ADClassAffinity::Merge(void *other)
{
    IAffinityDirective *p = (IAffinityDirective *)other;
    if (p->GetKind() == 1)
    {
        maskLow |= ((ADClassAffinity *)other)->maskLow;
        maskHigh |= ((ADClassAffinity *)other)->maskHigh;
    }
}

Renderer::ADClassAffinity *CreateADClassAffinityForVerification()
{
    return new Renderer::ADClassAffinity;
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
void Renderer::ADAttributeAffinity::Merge(void *other)
{
    IAffinityDirective *p = (IAffinityDirective *)other;
    if (p->GetKind() == 2)
    {
        attributeMask |= ((ADAttributeAffinity *)other)->attributeMask;
    }
}

Renderer::ADAttributeAffinity *CreateADAttributeAffinityForVerification();

void Renderer::IAffinityDirective::Merge(void *)
{
}

bool Renderer::ADAttributeAffinity::vf08()
{
    return true;
}

// FUNCTION: 0x0046E320
bool Renderer::ADMaterialNameAffinity::Matches(void *node)
{
    char r = ((ECBase::ECString *)((ADNodeBase *)node)->GetMaterial()->GetName())->EqualsNoCase(name);
    if (r == 1)
        return true;
    return false;
}

// FUNCTION: 0x0046E350
bool Renderer::ADSemanticNameAffinity::Matches(void *node)
{
    Graphics::MaterialObjectInstance *m =
        (Graphics::MaterialObjectInstance *)((Graphics::IRenderableNode *)node)->GetMaterialInstance();
    if (m->GetSemantic()->GetId() == unk4)
        return true;
    return false;
}

// FUNCTION: 0x0046E380
bool Renderer::ADIncludesSemanticAffinity::Matches(void *node)
{
    bool result = false;
    MaterialObjectRef *ref = ((ADNodeBase *)node)->GetMaterial();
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
void Renderer::ADMaterialNameAffinity::Merge(void *)
{
}

// FUNCTION: 0x0046E3D0
void Renderer::ADNodeShadowCasterAffinity::Merge(void *other)
{
    IAffinityDirective *o = (IAffinityDirective *)other;
    if (o->GetKind() == 7)
        partitionMask |= ((ADNodeShadowCasterAffinity *)other)->partitionMask;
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

// FUNCTION: 0x0046E670
bool Renderer::ADMultiPassAffinity::Matches(void *node)
{
    char c = ((ADMultiPassNode *)node)->vslot15();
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
bool Renderer::ADNodeShadowCasterAffinity::Matches(void *node)
{
    if (partitionMask & ((ADNodeShadowCasterNode *)node)->partitionMask)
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
bool Renderer::ADNodeInvisibleShadowCasterAffinity::Matches(void *node)
{
    if (partitionMask & ((ADNodeInvisibleShadowCasterNode *)node)->partitionMask)
    {
        if (((ADNodeInvisibleShadowCasterNode *)node)->flags24 & 0x10000)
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
void Renderer::ADNodeInvisibleShadowCasterAffinity::Merge(void *)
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

unsigned Renderer::SubmissionQueueProgram::s_nextSerial;

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool Renderer::ADMultiPassAffinity::vf08()
{
    return false;
}
