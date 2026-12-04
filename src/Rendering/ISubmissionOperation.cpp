#include <algorithm>
#include "Renderer/ISubmissionOperation.h"
#include "Renderer/SOSemanticOverride.h"
#include "ECBase/ECString.h"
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
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/IRenderableNode.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "MaterialObjectRef.h"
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

namespace Graphics
{
class RenderObject
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual MaterialObjectInstance *GetMaterialObjectInstance();
};
} // namespace Graphics

namespace Renderer
{
class RenderObject
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual MaterialObjectRef *GetMaterialObjectRef();
};
} // namespace Renderer

struct Matrix44
{
    float m[4][4];
};

class IRenderable
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual Matrix44 *GetTransform();
};

void __cdecl _invalid_parameter_noinfo();

class EyeTarget
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void SetEye(Vector3 *eye);
};

namespace Renderer
{
class ISortable
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual Graphics::MaterialObjectInstance *GetMaterial();
};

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

// From
// src/Rendering/0x0046F0E0_Renderer_ISubmissionOperation_ISubmissionOperation.cpp
// FUNCTION: 0x0046F0E0
Renderer::ISubmissionOperation::ISubmissionOperation(void *arg)
{
    ownerStage = 0;
    stagePhase = arg;
}

// From
// src/Rendering/0x0046F100_Renderer_ISubmissionOperation_ISubmissionOperation.cpp
// FUNCTION: 0x0046F100 Renderer::ISubmissionOperation::~ISubmissionOperation

// From
// src/Rendering/0x0046F130_Renderer_SOSemanticOverride_SOSemanticOverride.cpp
// FUNCTION: 0x0046F130
Renderer::SOSemanticOverride::SOSemanticOverride(wchar_t *semantic) : ISubmissionOperation((void *)1)
{
    overrideMaterial = 0;
    semanticSlot = -1;
    ECBase::ECString name(semantic);
    semanticId = Graphics::MaterialSemantic::NameToId(name);
}

// From src/Rendering/0x0046F1E0_Renderer_SOSemanticOverride_ExecuteOnObject.cpp
// FUNCTION: 0x0046F1E0
void Renderer::SOSemanticOverride::ExecuteOnObject(void *object)
{
    MaterialObjectRef *r = ((::Renderer::RenderObject *)object)->GetMaterialObjectRef();
    if (r != 0)
    {
        typedef int (MaterialObjectRef::*SlotQuery)();
        SlotQuery query = reinterpret_cast<SlotQuery>(&MaterialObjectRef::CallShaderSlot3);
        int slot = (r->*query)();
        int cur = this->semanticSlot;
        if (cur == -1 || cur != slot)
        {
            this->semanticSlot = slot;
            this->overrideMaterial = (int)r->FindMaterialById(this->semanticId);
        }
        void *m = (void *)this->overrideMaterial;
        if (m != 0)
        {
            ((Graphics::MaterialObjectInstance *)r)->SetSemanticOverride(m, 1);
        }
    }
}

// From
// src/Rendering/0x0046F250_Renderer_SOMaterialObjectInstanceOverride_SOMaterialObjectInstanceOverride.cpp
// FUNCTION: 0x0046F250
Renderer::SOMaterialObjectInstanceOverride::SOMaterialObjectInstanceOverride(const ECBase::ECString *materialObject,
                                                                             const ECBase::ECString *unused,
                                                                             const ECBase::ECString *semantic)
    : ISubmissionOperation((void *)1)
{
    int zero = 0;
    this->instanceOverride = (void *)zero;
    ECBase::ECString s1(*materialObject);
    ECBase::ECString s2(*unused);
    Graphics::MaterialObjectManager *mgr = Graphics::MaterialObjectManager::Get();
    void *inst = mgr->CreateInstance(&s1);
    this->instanceOverride = inst;
    if (inst == (void *)zero)
    {
        this->enabled = zero != 0;
    }
    else
    {
        this->enabled = true;
        if (semantic != 0)
        {
            ECBase::ECString s3(*semantic);
            ((MaterialObjectRef *)this->instanceOverride)->SelectSemantic(&s3);
        }
    }
}

// From
// src/Rendering/0x0046F360_Renderer_SOMaterialObjectInstanceOverride_ExecuteOnObject.cpp
// FUNCTION: 0x0046F360
void Renderer::SOMaterialObjectInstanceOverride::ExecuteOnObject(void *object)
{
    Graphics::MaterialObjectInstance *inst = ((Graphics::RenderObject *)object)->GetMaterialObjectInstance();
    if (this->enabled && inst != 0)
    {
        inst->SetInstanceOverride(this->instanceOverride, 1);
    }
}

// From
// src/Rendering/0x0046F390_Renderer_SOMaterialObjectInstanceOverride_SOMaterialObjectInstanceOverride.cpp
// FUNCTION: 0x0046F390
Renderer::SOMaterialObjectInstanceOverride::~SOMaterialObjectInstanceOverride()
{
    delete this->subOperation;
    this->subOperation = 0;
}

// From
// src/Rendering/0x0046F420_Renderer_SOFBEffectEventTrigger_SOFBEffectEventTrigger.cpp
// FUNCTION: 0x0046F420
Renderer::SOFBEffectEventTrigger::SOFBEffectEventTrigger(int kind, int event) : ISubmissionOperation((void *)kind)
{
    this->eventId = event;
}

// From src/Rendering/0x0046F440_Renderer_SOFBEffectEventTrigger_Execute.cpp
// FUNCTION: 0x0046F440
void Renderer::SOFBEffectEventTrigger::Execute(void *objects)
{
    ::Renderer::FrameBufferEffects::TriggerEvent(this->eventId);
}

// From src/Rendering/0x0046F450_Renderer_SODistanceSort_SODistanceSort.cpp
// FUNCTION: 0x0046F450
Renderer::SODistanceSort::SODistanceSort(int farthest) : ISubmissionOperation(0)
{
    this->farthest = farthest;
}

// From
// src/Rendering/0x0046F470_Renderer_SODistanceSort_DistanceSquaredToEye.cpp
// FUNCTION: 0x0046F470
float __cdecl Renderer::SODistanceSort::DistanceSquaredToEye(void *object)
{
    IRenderable *r = (IRenderable *)object;
    Matrix44 *t = r->GetTransform();
    __declspec(align(16)) Vector3 pos;
    pos.x = t->m[0][3];
    pos.y = t->m[1][3];
    pos.z = t->m[2][3];
    float dx = s_eyePosition.x - pos.x;
    float dy = s_eyePosition.y - pos.y;
    float dz = s_eyePosition.z - pos.z;
    float dist = dx * dx + dy * dy + dz * dz;
    return dist;
}

// From src/Rendering/0x0046F4F0_Renderer_SOMaterialSort_SOMaterialSort.cpp
// FUNCTION: 0x0046F4F0
Renderer::SOMaterialSort::SOMaterialSort() : ISubmissionOperation(0)
{
}

// From
// src/Rendering/0x0046F510_Renderer_SOSMStartPartition_SOSMStartPartition.cpp
// FUNCTION: 0x0046F510
Renderer::SOSMStartPartition::SOSMStartPartition(int partition) : ISubmissionOperation(0)
{
    this->partition = partition;
}

// From src/Rendering/0x0046F530_Renderer_SOSMStartPartition_Execute.cpp
// FUNCTION: 0x0046F530
void Renderer::SOSMStartPartition::Execute(void *objects)
{
    ::Renderer::ShadowMaps::StartPartition(this->partition);
}

// From
// src/Rendering/0x0046F540_Renderer_SOSMStopPartition_SOSMStopPartition.cpp
// FUNCTION: 0x0046F540
Renderer::SOSMStopPartition::SOSMStopPartition() : ISubmissionOperation((void *)2)
{
}

// From src/Rendering/0x0046F560_Renderer_SOSMStopPartition_Execute.cpp
// FUNCTION: 0x0046F560
void Renderer::SOSMStopPartition::Execute(void *objects)
{
    ::Renderer::ShadowMaps::StopPartition();
}

// From
// src/Rendering/0x0046F570_Renderer_SOSMRenderFadedSpeedTrees_SOSMRenderFadedSpeedTrees.cpp
// FUNCTION: 0x0046F570
Renderer::SOSMRenderFadedSpeedTrees::SOSMRenderFadedSpeedTrees() : ISubmissionOperation((void *)2)
{
}

// From src/Rendering/0x0046F590_Renderer_SOSMRenderFadedSpeedTrees_Execute.cpp
// FUNCTION: 0x0046F590
void Renderer::SOSMRenderFadedSpeedTrees::Execute(void *objects)
{
    SpeedTree::DrawFadedInstances(GetViewState());
}

// From
// src/Rendering/0x0046F5A0_Renderer_SOSMBlurPartition_SOSMBlurPartition.cpp
// FUNCTION: 0x0046F5A0
Renderer::SOSMBlurPartition::SOSMBlurPartition(int partition) : ISubmissionOperation((void *)0)
{
    this->partition = partition;
}

// From src/Rendering/0x0046F5C0_Renderer_SOSMBlurPartition_Execute.cpp
// FUNCTION: 0x0046F5C0
void Renderer::SOSMBlurPartition::Execute(void *objects)
{
    ::Renderer::ShadowMaps::BlurPartition(this->partition);
}

// From
// src/Rendering/0x0046F5E0_Renderer_SOSMBindBackbuffer_SOSMBindBackbuffer.cpp
// FUNCTION: 0x0046F5E0
Renderer::SOSMBindBackbuffer::SOSMBindBackbuffer() : ISubmissionOperation((void *)2)
{
}

// From src/Rendering/0x0046F600_Renderer_SOSMBindBackbuffer_Execute.cpp
// FUNCTION: 0x0046F600
void Renderer::SOSMBindBackbuffer::Execute(void *objects)
{
    ::Renderer::ShadowMaps::BindBackbuffer();
}

// From
// src/Rendering/0x0046F610_Renderer_SOSMResetInvisibles_SOSMResetInvisibles.cpp
// FUNCTION: 0x0046F610
Renderer::SOSMResetInvisibles::SOSMResetInvisibles() : ISubmissionOperation((void *)1)
{
}

// From
// src/Rendering/0x0046F630_Renderer_SOSMResetInvisibles_ExecuteOnObject.cpp
// FUNCTION: 0x0046F630
void Renderer::SOSMResetInvisibles::ExecuteOnObject(void *object)
{
    Graphics::IRenderableNode *node = (Graphics::IRenderableNode *)object;
    unsigned oldFlags = node->flags;
    node->flags = oldFlags & 0xfffeffff;
    if (node->flags != oldFlags)
    {
        node->SyncUmbraProperties(oldFlags);
    }
    node->stamp = -1;
}

// From src/Rendering/0x0046F760_Renderer_SOMaterialSort_Less.cpp
// FUNCTION: 0x0046F760
bool Renderer::SOMaterialSort::Less::operator()(SQObject *a, SQObject *b) const
{
    Graphics::MaterialObjectInstance *x = ((ISortable *)a)->GetMaterial();
    Graphics::MaterialObjectInstance *y = ((ISortable *)b)->GetMaterial();
    void *pvVar1;
    void *pvVar2;
    Graphics::MaterialSemantic *s;
    if (x->inst44 != 0)
    {
        pvVar1 = x->inst44->ResolveShader();
    }
    else
    {
        s = x->semanticOverride.first;
        if (s == 0)
        {
            s = x->semantic;
        }
        pvVar1 = (void *)s->GetTechnique();
    }
    if (y->inst44 != 0)
    {
        pvVar2 = y->inst44->ResolveShader();
    }
    else
    {
        s = y->semanticOverride.first;
        if (s == 0)
        {
            s = y->semantic;
        }
        pvVar2 = (void *)s->GetTechnique();
    }
    int d = (int)pvVar1 - (int)pvVar2;
    if (d == 0)
    {
        int iVar3 = (int)x->GetMaterialObjectHandle()->Get();
        int iVar4 = (int)y->GetMaterialObjectHandle()->Get();
        int d2 = iVar3 - iVar4;
        if (d2 == 0)
        {
            return (int)a < (int)b;
        }
        return d2 < 0;
    }
    return d < 0;
}

// From src/Rendering/0x004716A0_Renderer_SOFBEffectStage_SOFBEffectStage.cpp
// FUNCTION: 0x004716A0
Renderer::SOFBEffectStage::SOFBEffectStage(wchar_t *effect, wchar_t *stage) : ISubmissionOperation(0)
{
    eventGroup = 0;
    eventGroup10 = 0;
    enabled = false;
    FrameBufferEffects fbe(1);
    wchar_t *s = effect;
    bool found = s && stage && fbe.LoadAndAdd(&EffectName(s), true) >= 1;
    if (found)
    {
        FrameBufferEffect *g = fbe.Find(reinterpret_cast<ECBase::ECString *>(&EffectName(s)));
        if (g)
        {
            FrameBufferEffect *remove = g;
            fbe.effects.RemoveValue(remove);
            eventGroup = g;
            g->BroadcastEvent(0);
            FrameBufferStage *p = eventGroup->FindStage(reinterpret_cast<const ECBase::ECString &>(EffectName(stage)));
            if (p)
            {
                eventGroup10 = p;
                enabled = true;
            }
            else
            {
                delete eventGroup;
                eventGroup = 0;
            }
        }
    }
}

// From src/Rendering/0x00471830_Renderer_SOFBEffectStage_Execute.cpp
// FUNCTION: 0x00471830
void Renderer::SOFBEffectStage::Execute(void *objects)
{
    if (this->enabled != 0)
    {
        this->eventGroup10->RunOwnEvent();
    }
}

// From src/Rendering/0x00471850_Renderer_SOFBEffectStage_SOFBEffectStage.cpp
// FUNCTION: 0x00471850
Renderer::SOFBEffectStage::~SOFBEffectStage()
{
    if (this->eventGroup)
    {
        delete this->eventGroup;
        this->eventGroup = 0;
    }
}

// From src/Rendering/0x004718E0_Renderer_ISubmissionOperation_Create.cpp
// FUNCTION: 0x004718E0
Renderer::ISubmissionOperation *Renderer::ISubmissionOperation::Create(int type, void *a, void *b, void *c)
{

    ISubmissionOperation *result = 0;
    int const &operation = type;
    switch (operation)
    {
    case 3:
        result = new SOSemanticOverride((wchar_t *)a);
        break;
    case 4:
        result = new SOMaterialObjectInstanceOverride((const ECBase::ECString *)a, (const ECBase::ECString *)b,
                                                      (const ECBase::ECString *)c);
        break;
    case 5:
        result = new SOFBEffectEventTrigger((int)a, (int)b);
        break;
    case 6:
        result = new SOFBEffectStage((wchar_t *)a, (wchar_t *)b);
        break;
    case 0:
        result = new SODistanceSort(0);
        break;
    case 1:
        result = new SODistanceSort(1);
        break;
    case 2:
        result = new SOMaterialSort();
        break;
    case 7:
        result = new SOSMStartPartition((int)a);
        break;
    case 8:
        result = new SOSMStopPartition();
        break;
    case 9:
        result = new SOSMBlurPartition((int)a);
        break;
    case 0xa:
        result = new SOSMBindBackbuffer();
        break;
    case 0xb:
        result = new SOSMResetInvisibles();
        break;
    case 0xc:
        result = new SOSMRenderFadedSpeedTrees();
        break;
    }
    return result;
}

// SOFBEffectStage.h limits inline depth for the rest of the unit; the sorts the original compiled here expand fully.
#pragma inline_depth()
template void std::_Sort(Graphics::IRenderableNode **, Graphics::IRenderableNode **, int,
                         Renderer::CameraDistanceGreater);
template void std::_Sort(Renderer::SQObject **, Renderer::SQObject **, int, Renderer::SOMaterialSort::Less);

// FUNCTION: 0x00471E30 std::_Sort<Graphics::IRenderableNode * *,int,Renderer::CameraDistanceGreater>

// FUNCTION: 0x00471F20 std::_Sort<Renderer::SQObject * *,int,Renderer::SOMaterialSort::Less>

// From src/Rendering/0x00472060_Renderer_SODistanceSort_SortFarthestFirst.cpp
// FUNCTION: 0x00472060
void Renderer::SODistanceSort::SortFarthestFirst(CameraDistanceGreater &pred)
{
    Graphics::IRenderableNode **last = (Graphics::IRenderableNode **)stagePhase;
    if ((Graphics::IRenderableNode **)ownerStage > last)
    {
        _invalid_parameter_noinfo();
    }
    Graphics::IRenderableNode **first = (Graphics::IRenderableNode **)ownerStage;
    if (first > (Graphics::IRenderableNode **)stagePhase)
    {
        _invalid_parameter_noinfo();
    }
    CameraDistanceGreater tmp = pred;
    std::_Sort(first, last, (int)((char *)last - (char *)first) >> 2, tmp);
}

// From src/Rendering/0x004721C0_Renderer_SODistanceSort_Execute.cpp
// FUNCTION: 0x004721C0
void Renderer::SODistanceSort::Execute(void *nodes)
{
    EyeTarget *t = (EyeTarget *)(g_graphics->GetCurrentScene()->GetCamera());
    t->SetEye(&s_eyePosition);
    switch (this->farthest)
    {
    case 0: {
        CameraDistanceLess pred;
        pred.dummy = 0;
        ((SQObjectVector *)nodes)->SortNearestFirst(pred);
        break;
    }
    case 1: {
        CameraDistanceGreater pred;
        pred.dummy = 0;
        ((SODistanceSort *)nodes)->SortFarthestFirst(pred);
        break;
    }
    }
}

// From src/Rendering/0x00472230_Renderer_SOMaterialSort_Execute.cpp
// FUNCTION: 0x00472230
void Renderer::SOMaterialSort::Execute(void *nodes)
{
    ::Renderer::SOMaterialSortNodes *n = (::Renderer::SOMaterialSortNodes *)nodes;
    union {
        unsigned char c;
        int i;
    } flag;
    ::Renderer::SQObject **last;
    ::Renderer::SQObject **first;
    flag.c = 0;
    last = n->last;
    if (n->first > last)
    {
        _invalid_parameter_noinfo();
    }
    first = n->first;
    if (first > n->last)
    {
        _invalid_parameter_noinfo();
    }
    std::_Sort(first, last, ((int)last - (int)first) >> 2, reinterpret_cast< ::Renderer::SOMaterialSort::Less &>(flag));
}

// FUNCTION: 0x0046E640
int Renderer::SOFBEffectEventTrigger::Get()
{
    return 5;
}

// FUNCTION: 0x0046F5D0
int Renderer::SOSMBlurPartition::Get()
{
    return 9;
}

// FUNCTION: 0x004CE240
int Renderer::SOSemanticOverride::Get()
{
    return 3;
}

Vector3 Renderer::SODistanceSort::s_eyePosition;

// the exe folds this trivial body with Stub::ReturnTwo (0x004CCAE0)
int Renderer::SOMaterialSort::Get()
{
    return 2;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Renderer::ISubmissionOperation::Execute(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Renderer::ISubmissionOperation::ExecuteOnObject(void *)
{
}

// the exe folds this trivial body with bytes b806000000c3 (0x00550030)
int Renderer::SOFBEffectStage::Get()
{
    return 6;
}

// the exe folds this trivial body with bytes b80a000000c3 (0x00564940)
int Renderer::SOSMBindBackbuffer::Get()
{
    return 10;
}

// the exe folds this trivial body with bytes b80d000000c3 (0x008CED90)
int Renderer::ISubmissionOperation::Get()
{
    return 13;
}

// the exe folds this trivial body with bytes b80c000000c3 (0x0096FF80)
int Renderer::SOSMRenderFadedSpeedTrees::Get()
{
    return 12;
}

// folded in the exe with SmartData::Attribute::Get (0x0053CC40)
int Renderer::SODistanceSort::Get()
{
    return farthest;
}
