// The original translation unit of the object 0x0046F080..0x00472490 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include <algorithm>
#include <stdarg.h>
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
#include "Graphics/ICamera.h"
#include "Graphics/IRenderableNode.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "MaterialObjectRef.h"
#include "SpeedTree/DrawFadedInstances.h"
#include "Renderer/ShadowMaps.h"
#include <stddef.h>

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

#include "Renderer/SSShadowsEnabled.h"

namespace Renderer
{
namespace ShadowMaps
{
bool IsEnabled();

}

} // namespace Renderer

#include "Renderer/SubmissionStage.h"
#include "Renderer/SubmissionClass.h"
#include "Renderer/RenderContext.h"
#include "Renderer/IAffinityDirective.h"
#include "Renderer/ISubmissionSwitch.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialTechnique.h"
#include "SmartData/Attribute.h"
#include "VC8StringOperations.h"
#include "dao_vc8_intrin.h"
#include "ECBase/ECDynArrayOps.h"
#pragma intrinsic(_ReadWriteBarrier)

template __declspec(noinline) bool std::vector<void *>::empty() const;

template <class T> static __forceinline T *VecBegin(ECBase::ECDynArray<T> &v)
{
    if (!v.empty())
        return &v.front();
    return 0;
}

template <class T> static __forceinline T *CheckedData(ECBase::ECDynArray<T> &items)
{
    T *first = items.RawFirst();
    if (!first || static_cast<unsigned>(items.RawLast() - first) <= 0)
        return 0;
    if (!(first <= items.RawLast()))
        _invalid_parameter_noinfo();
    if (!(first < items.RawLast()))
        _invalid_parameter_noinfo();
    return first;
}

static __forceinline Graphics::MaterialTechnique *GetTechnique(Graphics::MaterialObjectInstance *material)
{
    if (material->inst44)
        return static_cast<Graphics::MaterialTechnique *>(material->inst44->ResolveShader());
    if (material->semanticOverride.first)
        return material->semanticOverride.first->GetTechnique();
    return material->semantic->GetTechnique();
}

static __forceinline void GetPassesData(ECBase::ECDynArray<Graphics::MaterialPass *> *passes,
                                        Graphics::MaterialPass **&data)
{
    data = VecBegin(*passes);
}

static __forceinline void CopyMatrix(__m128 (&dst)[4], const float *src)
{
    const __m128 *rows = reinterpret_cast<const __m128 *>(src);
    dst[0] = rows[0];
    dst[1] = rows[1];
    dst[2] = rows[2];
    dst[3] = rows[3];
}

#include "Renderer/SSFBEffectsEnabled.h"

extern bool g_frameEffectsEnabled;

namespace Graphics
{
__forceinline bool AdvanceShaderInstance(MaterialObjectInstance *&p)
{
    MaterialObjectInstance *n = p->inst44;
    if (!n)
        return false;
    p = n;
    return true;
}

} // namespace Graphics

// From src/Rendering/0x0046F080_Renderer_SubmissionClass_SetKeepCopy.cpp
// FUNCTION: 0x0046F080
void Renderer::SubmissionClass::SetKeepCopy(bool keep)
{
    if (keep)
    {
        unk6C = unk6C | 8;
        return;
    }
    unk6C = unk6C & 0xfffffff7;
}

// From src/Rendering/0x0046F0A0_Renderer_SubmissionClass_KeepsCopy.cpp
// FUNCTION: 0x0046F0A0
bool Renderer::SubmissionClass::KeepsCopy() const
{
    bool b = (unsigned char)(unk6C >> 3) & (unsigned char)1;
    return b;
}

// From src/Rendering/0x0046F0B0_Renderer_SubmissionClass_SetForceDraw.cpp
// FUNCTION: 0x0046F0B0
void Renderer::SubmissionClass::SetForceDraw(bool force)
{
    if (force)
    {
        unk6C |= 0x20;
        return;
    }
    unk6C &= ~0x20u;
}

// From src/Rendering/0x0046F0D0_Renderer_SubmissionClass_HasIncludes.cpp
// FUNCTION: 0x0046F0D0
bool Renderer::SubmissionClass::HasIncludes()
{
    unsigned char r = (unsigned char)(unk6C >> 4) & (unsigned char)1;
    return r;
}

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

// From src/Rendering/0x0046F110_Renderer_SubmissionClass_SetCondition.cpp
// FUNCTION: 0x0046F110
void Renderer::SubmissionClass::SetCondition(SubmissionCondition *cond)
{
    if (condition != 0)
    {
        condition->Release(1);
    }
    condition = cond;
    cond->owner = this;
}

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
    MaterialObjectRef *r = (MaterialObjectRef *)((Graphics::IRenderableNode *)object)->GetMaterialInstance();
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
Renderer::SOMaterialObjectInstanceOverride::SOMaterialObjectInstanceOverride(const wchar_t *materialObject,
                                                                             const wchar_t *unused,
                                                                             const wchar_t *semantic)
    : ISubmissionOperation((void *)1)
{
    int zero = 0;
    this->instanceOverride = (void *)zero;
    ECBase::ECString s1(materialObject);
    ECBase::ECString s2(unused);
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
            ECBase::ECString s3(semantic);
            ((MaterialObjectRef *)this->instanceOverride)->SelectSemantic(&s3);
        }
    }
}

// From
// src/Rendering/0x0046F360_Renderer_SOMaterialObjectInstanceOverride_ExecuteOnObject.cpp
// FUNCTION: 0x0046F360
void Renderer::SOMaterialObjectInstanceOverride::ExecuteOnObject(void *object)
{
    Graphics::MaterialObjectInstance *inst =
        (Graphics::MaterialObjectInstance *)((Graphics::IRenderableNode *)object)->GetMaterialInstance();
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
    Graphics::IRenderableNode *r = (Graphics::IRenderableNode *)object;
    float *t = r->GetWorldMatrix();
    __declspec(align(16)) Vector3 pos;
    pos.x = t[3];
    pos.y = t[7];
    pos.z = t[11];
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

// FUNCTION: 0x0046F5D0
int Renderer::SOSMBlurPartition::Get()
{
    return 9;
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

// From src/Rendering/0x0046F660_Renderer_SSShadowsEnabled_IsEnabled.cpp
// FUNCTION: 0x0046F660
bool Renderer::SSShadowsEnabled::IsEnabled()
{
    return ::Renderer::ShadowMaps::IsEnabled();
}

// From src/Rendering/0x0046F670_Renderer_SSFBEffectsEnabled_IsEnabled.cpp
// FUNCTION: 0x0046F670
bool Renderer::SSFBEffectsEnabled::IsEnabled()
{
    return g_frameEffectsEnabled;
}

// From src/Rendering/0x0046F680_Renderer_ISubmissionSwitch_Create.cpp
// FUNCTION: 0x0046F680
void *Renderer::ISubmissionSwitch::Create(int type)
{
    ISubmissionSwitch *result = 0;
    switch (type)
    {
    case 0:
        result = new SSShadowsEnabled();
        break;
    case 1:
        result = new SSFBEffectsEnabled();
        break;
    }
    return result;
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
bool Renderer::ISubmissionSwitch::IsEnabled()
{
    return true;
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
int Renderer::SSFBEffectsEnabled::vf08()
{
    return 1;
}

// FUNCTION: 0x0046F6D0
void *Graphics::MaterialObjectInstance::ResolveShader()
{
    MaterialObjectInstance *p = this;
    while (AdvanceShaderInstance(p))
    {
    }
    if (p->semanticOverride.first)
        return (void *)p->semanticOverride.first->GetTechnique();
    return (void *)p->semantic->GetTechnique();
}

// From
// src/Rendering/0x0046F700_Renderer_SubmissionClass_GetFirstObjectMaterial.cpp
// FUNCTION: 0x0046F700
bool Renderer::SubmissionClass::GetFirstObjectMaterial(void **out)
{
    ECBase::ECDynArray<void *> *v = static_cast<ECBase::ECDynArray<void *> *>(&objects);
    if (!v->empty())
    {
        void **p;
        int n = 0;
        if (v->RawFirst() == 0 || (n = ((int)v->RawLast() - (int)v->RawFirst()) >> 2) == 0)
        {
            p = (void **)&ECBase::ECDynArray<Graphics::IRenderableNode *>::s_default;
        }
        else
        {
            if (!((unsigned int)n > 0u))
            {
                _invalid_parameter_noinfo();
            }
            p = v->RawFirst();
        }
        Graphics::IRenderableNode *o = (Graphics::IRenderableNode *)*p;
        void *m = o->GetMaterialInstance();
        if (m != 0)
        {
            void *r = ((SmartData::Attribute<void *> *)m)->Get();
            *out = r;
            return r != 0;
        }
    }
    return false;
}

Renderer::SSShadowsEnabled *CreateSSShadowsEnabledForVerification()
{
    return new Renderer::SSShadowsEnabled;
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
int Renderer::SSShadowsEnabled::vf08()
{
    return 0;
}

// From src/Rendering/0x0046F760_Renderer_SOMaterialSort_Less.cpp
// FUNCTION: 0x0046F760
bool Renderer::SOMaterialSort::Less::operator()(SQObject *a, SQObject *b) const
{
    Graphics::MaterialObjectInstance *x =
        (Graphics::MaterialObjectInstance *)((Graphics::IRenderableNode *)a)->GetMaterialInstance();
    Graphics::MaterialObjectInstance *y =
        (Graphics::MaterialObjectInstance *)((Graphics::IRenderableNode *)b)->GetMaterialInstance();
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

// FUNCTION: 0x00470920
bool Renderer::SubmissionStage::AcceptsNode(void *item)
{
    if (static_cast<Graphics::IRenderableNode *>(item)->GetMaterialInstance())
    {
        IAffinityDirective **first = VecBegin(items0);
        unsigned count = items0.size();
        for (unsigned i = 0; i < count; ++i)
        {
            if (first[i]->Matches(item))
                return true;
        }
    }
    return false;
}

// FUNCTION: 0x004709B0
void Renderer::SubmissionStage::SubmitDefault(RenderContext *ctx)
{
    unsigned int n20 = items20.size();
    unsigned int n40 = items40.size();
    unsigned int n10 = items10.size();

    ISubmissionOperation **p20 = VecBegin(items20);
    ISubmissionOperation **p40 = VecBegin(items40);
    ISubmissionOperation **p30 = VecBegin(items30);
    Graphics::IRenderableNode **p10 = VecBegin(items10);

    for (unsigned int i = 0; i < n20; ++i)
    {
        p20[i]->Execute(&items10);
    }

    for (unsigned int i = 0; i < n10; ++i)
    {
        Graphics::IRenderableNode *node = p10[i];
        for (unsigned int j = 0; j < n40; ++j)
        {
            p40[j]->ExecuteOnObject(node);
        }
        ctx->currentNode = node;
        CopyMatrix(ctx->objectMatrix, node->GetModelWorldMatrix());
        CopyMatrix(ctx->partMatrix, node->GetWorldMatrix());
        node->Render(ctx);
    }

    unsigned int n30 = items30.size();
    for (unsigned int i = 0; i < n30; ++i)
    {
        p30[i]->Execute(&items10);
    }
}

// FUNCTION: 0x00470C00
void Renderer::SubmissionStage::SubmitMultipass(RenderContext *ctx)
{
    unsigned int preCount = items20.size();
    ECBase::ECDynArray<Graphics::IRenderableNode *> *list = &items10;
    unsigned int objCount = list->size();
    ISubmissionOperation **preOps = VecBegin(items20);
    ISubmissionOperation **postOps = VecBegin(items30);
    Graphics::IRenderableNode **objects = VecBegin(*list);

    for (unsigned int i = 0; i < preCount; ++i)
        preOps[i]->Execute(list);

    {
        void *material;
        if (reinterpret_cast<SubmissionClass *>(this)->GetFirstObjectMaterial(&material))
        {
            for (unsigned int i = 0; i < objCount; ++i)
                objects[i]->UpdateBonePalette();

            unsigned int passCount = 0;
            Graphics::MaterialPass **passes = 0;
            if (material != 0)
            {
                Graphics::MaterialTechnique *tech = static_cast<Graphics::MaterialSemantic *>(material)->GetTechnique();
                ECBase::ECDynArray<Graphics::MaterialPass *> *passList = tech->GetPasses();
                Graphics::MaterialPass **p = VecBegin(*passList);
                passes = p;
                passCount = passList->size();
            }

            for (unsigned int passIdx = 0; passIdx < passCount; ++passIdx)
            {
                Graphics::MaterialPass *pass = passes[passIdx];
                for (unsigned int i = 0; i < objCount; ++i)
                {
                    ctx->currentNode = objects[i];
                    CopyMatrix(ctx->objectMatrix, objects[i]->GetModelWorldMatrix());
                    CopyMatrix(ctx->partMatrix, objects[i]->GetWorldMatrix());
                    objects[i]->RenderPasses(ctx, pass, reinterpret_cast<void *>(passIdx));
                }
            }
        }
    }

    unsigned int postCount = items30.size();
    for (unsigned int i = 0; i < postCount; ++i)
        postOps[i]->Execute(list);
}

// FUNCTION: 0x00470EB0
void Renderer::SubmissionStage::SubmitBatched(RenderContext *ctx)
{
    using Graphics::MaterialObjectInstance;
    using Graphics::MaterialPass;
    using Graphics::MaterialTechnique;

    unsigned nodeCount = items10.size();
    if (!nodeCount)
        return;

    unsigned preDirectiveCount = items20.size();
    __declspec(align(8)) ECBase::ECDynArray<Graphics::IRenderableNode *> *list = &items10;
    ISubmissionOperation **preDirectives = VecBegin(items20);
    ISubmissionOperation **postDirectives = VecBegin(items30);
    Graphics::IRenderableNode **nodes = VecBegin(*list);
    unsigned nodeIndex;
    for (nodeIndex = 0; nodeIndex < preDirectiveCount; ++nodeIndex)
        preDirectives[nodeIndex]->Execute(list);

    nodeIndex = 0;
    unsigned batchStart = 0;
    Graphics::IRenderableNode *node = nodes[0];
    MaterialObjectInstance *material = static_cast<MaterialObjectInstance *>(node->GetMaterialInstance());
    MaterialTechnique *technique = GetTechnique(material);
    unsigned char canBatch = technique->canBatch;
    ECBase::ECDynArray<MaterialPass *> *passes = technique->GetPasses();
    MaterialPass **passData;
    GetPassesData(passes, passData);
    unsigned passCount = passes->size();
    unsigned passIndex = 0;
    MaterialPass *pass = *passData;

    if (nodeIndex < nodeCount)
    {
        do
        {
            if (!passIndex)
                node->UpdateBonePalette();
            ctx->currentNode = node;
            CopyMatrix(ctx->objectMatrix, node->GetModelWorldMatrix());
            CopyMatrix(ctx->partMatrix, node->GetWorldMatrix());
            node->RenderPasses(ctx, pass, reinterpret_cast<void *>(passIndex));

            unsigned nextIndex = nodeIndex + 1;
            bool lastNode = nextIndex == nodeCount;
            MaterialTechnique *nextTechnique;
            if (!lastNode)
            {
                unsigned index = static_cast<const volatile unsigned &>(nodeIndex);
                node = nodes[index + 1];
                material = static_cast<MaterialObjectInstance *>(node->GetMaterialInstance());
                if (material->inst44)
                {
                    nextTechnique = static_cast<MaterialTechnique *>(material->inst44->ResolveShader());
                    goto checkBatch;
                }
            }
            if (lastNode)
            {
                node = 0;
                nextTechnique = 0;
            checkBatch:
                if (canBatch && nextTechnique == technique)
                {
                    nodeIndex = nextIndex;
                    continue;
                }
            }
            else
            {
                if (material->semanticOverride.first)
                {
                    nextTechnique = material->semanticOverride.first->GetTechnique();
                    _ReadWriteBarrier();
                }
                else
                {
                    nextTechnique = material->semantic->GetTechnique();
                }
                if (canBatch && nextTechnique == technique)
                {
                    nodeIndex = nextIndex;
                    continue;
                }
            }
            ++passIndex;
            if (passIndex < passCount)
            {
                pass = passData[passIndex];
                node = nodes[batchStart];
                nodeIndex = batchStart;
            }
            else
            {
                if (lastNode)
                    break;
                technique = nextTechnique;
                canBatch = technique->canBatch;
                batchStart = nextIndex;
                nodeIndex = nextIndex;
                passes = technique->GetPasses();
                GetPassesData(passes, passData);
                passCount = passes->size();
                pass = *passData;
                passIndex = 0;
            }
        } while (static_cast<const volatile unsigned &>(nodeIndex) < nodeCount);
    }

    unsigned postDirectiveCount = items30.size();
    for (nodeIndex = 0; nodeIndex < postDirectiveCount; ++nodeIndex)
        postDirectives[nodeIndex]->Execute(list);
}

// FUNCTION: 0x00471270
void Renderer::SubmissionStage::SubmitDisabled()
{
    unsigned n24 = items20.size();
    unsigned n44 = items40.size();
    unsigned n14 = items10.size();
    ISubmissionOperation **b24 = VecBegin(items20);
    ISubmissionOperation **b44 = VecBegin(items40);
    ISubmissionOperation **b34 = VecBegin(items30);
    Graphics::IRenderableNode **b14 = VecBegin(items10);
    for (unsigned i = 0; i < n24; ++i)
        b24[i]->Execute(&items10);
    for (unsigned i = 0; i < n14; ++i)
    {
        Graphics::IRenderableNode *node = b14[i];
        for (unsigned j = 0; j < n44; ++j)
            b44[j]->ExecuteOnObject(node);
    }
    unsigned n34 = items30.size();
    for (unsigned i = 0; i < n34; ++i)
        b34[i]->Execute(&items10);
}

// FUNCTION: 0x00471440
void Renderer::SubmissionStage::SubmitPass(RenderContext *ctx)
{
    unsigned count20;
    count20 = items20.size();
    __declspec(align(8)) ECBase::ECDynArray<Graphics::IRenderableNode *> *v0 = &items10;
    unsigned count10 = v0->size();
    ISubmissionOperation **f20 = CheckedData(items20);
    ISubmissionOperation **f30 = CheckedData(items30);
    Graphics::IRenderableNode **f10 = CheckedData(*v0);
    SubmissionStage *self = this;

    unsigned i = 0;
    if (i < count20)
    {
        do
        {
            f20[i]->Execute(v0);
            i++;
        } while (i < (unsigned)count20);
    }

    i = 0;
    if (i < count10)
    {
        do
        {
            f10[i]->UpdateBonePalette();
            i++;
        } while (i < (unsigned)count10);
    }

    i = 0;
    if (i < count10)
    {
        do
        {
            Graphics::IRenderableNode *item = f10[i];
            SmartData::Attribute<Graphics::MaterialSemantic *> *attr =
                static_cast<SmartData::Attribute<Graphics::MaterialSemantic *> *>(item->GetMaterialInstance());
            if (attr != 0)
            {
                Graphics::MaterialSemantic *ms = attr->Get();
                Graphics::MaterialTechnique *tech = ms->GetTechnique();
                void *pass = tech->GetPass(self->passIndex);
                ctx->currentNode = f10[i];
                CopyMatrix(ctx->objectMatrix, f10[i]->GetModelWorldMatrix());
                CopyMatrix(ctx->partMatrix, f10[i]->GetWorldMatrix());
                f10[i]->RenderPasses(ctx, pass, reinterpret_cast<void *>(self->passIndex));
            }
            i++;
        } while (i < (unsigned)count10);
    }

    unsigned count30 = self->items30.size();

    i = 0;
    if (i < (unsigned)count30)
    {
        do
        {
            f30[i]->Execute(v0);
            i++;
        } while (i < (unsigned)count30);
    }
}

// FUNCTION: 0x00471670
bool Renderer::SubmissionStage::RemoveNode(void *item)
{
    Graphics::IRenderableNode *const &node = reinterpret_cast<Graphics::IRenderableNode *const &>(item);
    if (items10.VectorContains(node))
    {
        items10.RemoveValue(node);
        return true;
    }
    return false;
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
        FrameBufferEffect *g = fbe.Find(&EffectName(s));
        if (g)
        {
            FrameBufferEffect *remove = g;
            fbe.effects.RemoveValue(remove);
            eventGroup = g;
            g->BroadcastEvent(0);
            FrameBufferStage *p = eventGroup->FindStage(EffectName(stage));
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
inline void Renderer::SOFBEffectStage::Execute(void *objects)
{
    if (this->enabled != 0)
    {
        this->eventGroup10->RunOwnEvent();
    }
}

// From src/Rendering/0x00471850_Renderer_SOFBEffectStage_SOFBEffectStage.cpp
// FUNCTION: 0x00471850
inline Renderer::SOFBEffectStage::~SOFBEffectStage()
{
    if (this->eventGroup)
    {
        delete this->eventGroup;
        this->eventGroup = 0;
    }
}

// From src/Rendering/0x004718E0_Renderer_ISubmissionOperation_Create.cpp
// FUNCTION: 0x004718E0
Renderer::ISubmissionOperation *__cdecl Renderer::ISubmissionOperation::Create(int type, ...)
{
    va_list args;
    va_start(args, type);
    ISubmissionOperation *result = 0;
    int const &operation = type;
    switch (operation)
    {
    case 3: {
        wchar_t *a = va_arg(args, wchar_t *);
        result = new SOSemanticOverride(a);
        break;
    }
    case 4: {
        const wchar_t *a = va_arg(args, const wchar_t *);
        const wchar_t *b = va_arg(args, const wchar_t *);
        const wchar_t *c = va_arg(args, const wchar_t *);
        result = new SOMaterialObjectInstanceOverride(a, b, c);
        break;
    }
    case 5: {
        int a = va_arg(args, int);
        int b = va_arg(args, int);
        result = new SOFBEffectEventTrigger(a, b);
        break;
    }
    case 6: {
        wchar_t *a = va_arg(args, wchar_t *);
        wchar_t *b = va_arg(args, wchar_t *);
        result = new SOFBEffectStage(a, b);
        break;
    }
    case 0:
        result = new SODistanceSort(0);
        break;
    case 1:
        result = new SODistanceSort(1);
        break;
    case 2:
        result = new SOMaterialSort();
        break;
    case 7: {
        int a = va_arg(args, int);
        result = new SOSMStartPartition(a);
        break;
    }
    case 8:
        result = new SOSMStopPartition();
        break;
    case 9: {
        int a = va_arg(args, int);
        result = new SOSMBlurPartition(a);
        break;
    }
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
    va_end(args);
    return result;
}

// FUNCTION: 0x00471CB0
void Renderer::SubmissionStage::Submit(void *context)
{
    RenderContext *ctx = static_cast<RenderContext *>(context);
    if (submissionSwitch == 0 || submissionSwitch->IsEnabled())
    {
        switch (renderMode)
        {
        case 0:
            SubmitMultipass(ctx);
            return;
        case 3:
            SubmitBatched(ctx);
            return;
        case 1:
            SubmitDisabled();
            return;
        case 2:
            SubmitPass(ctx);
            return;
        default:
            SubmitDefault(ctx);
        }
    }
}

// FUNCTION: 0x00471E30 std::_Sort<Graphics::IRenderableNode * *,int,Renderer::CameraDistanceGreater>

// FUNCTION: 0x00471F20 std::_Sort<Renderer::SQObject * *,int,Renderer::SOMaterialSort::Less>

// From src/Rendering/0x00472010_Renderer_SQObjectVector_SortNearestFirst.cpp
// FUNCTION: 0x00472010
void Renderer::SQObjectVector::SortNearestFirst(const ::Renderer::CameraDistanceLess &pred)
{
    Graphics::IRenderableNode **last = end;
    if (begin > last)
    {
        _invalid_parameter_noinfo();
    }
    Graphics::IRenderableNode **first = begin;
    if (first > end)
    {
        _invalid_parameter_noinfo();
    }
    ::Renderer::CameraDistanceLess p = pred;
    std::_Sort<Graphics::IRenderableNode **, int, ::Renderer::CameraDistanceLess>(first, last,
                                                                                  ((int)last - (int)first) >> 2, p);
}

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

// FUNCTION: 0x004720B0
void Renderer::SubmissionStage::ClearQueue()
{
    items10.Clear(false);
}

// FUNCTION: 0x004720C0
void Renderer::SubmissionStage::MergeAffinityDirective(IAffinityDirective *directive)
{
    int key = directive->GetKind();
    unsigned n = items0.size();
    IAffinityDirective **b = items0.size() ? &*items0.begin() : 0;
    unsigned i;
    for (i = 0; i < n; ++i)
    {
        if (b[i]->GetKind() == key)
        {
            b[i]->Merge(directive);
            delete directive;
            return;
        }
    }
    items0.push_back(directive);
}

// From src/Rendering/0x004721C0_Renderer_SODistanceSort_Execute.cpp
// FUNCTION: 0x004721C0
void Renderer::SODistanceSort::Execute(void *nodes)
{
    Graphics::ICamera *t = (Graphics::ICamera *)(g_graphics->GetCurrentScene()->GetCamera());
    t->GetPosition(&s_eyePosition.x);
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
        ::Renderer::SOMaterialSort::Less less;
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
    std::_Sort(first, last, ((int)last - (int)first) >> 2, flag.less);
}

// FUNCTION: 0x00472280
Renderer::SubmissionStage::SubmissionStage()
{
    stageFlags = 0;
    renderMode = 4;
    submissionSwitch = 0;
    passIndex = 0;
}

// FUNCTION: 0x00472320
void Renderer::SubmissionStage::DestroyContents()
{
    items10.Clear(true);
    items0.DeleteAll(true);
    items20.DeleteAll(true);
    items40.DeleteAll(true);
    items30.DeleteAll(true);
    if (submissionSwitch != 0)
    {
        delete submissionSwitch;
        submissionSwitch = 0;
    }
}

// FUNCTION: 0x00472370
void Renderer::SubmissionStage::AddOperation(unsigned int op)
{
    ISubmissionOperation *p = reinterpret_cast<ISubmissionOperation *>(static_cast<const volatile unsigned int &>(op));
    ISubmissionOperation *const &operation = reinterpret_cast<ISubmissionOperation *const &>(op);
    int owner = reinterpret_cast<int>(this);
    switch (reinterpret_cast<int>(p->stagePhase))
    {
    case 0:
        items20.push_back(operation);
        p->ownerStage = owner;
        return;
    case 1:
        items40.push_back(operation);
        p->ownerStage = owner;
        return;
    case 2:
        items30.push_back(operation);
        p->ownerStage = owner;
        return;
    }
}

#pragma inline_depth(0)

// FUNCTION: 0x004723D0
void Renderer::SubmissionStage::AddAffinityDirective(AffinityDirective *directive)
{
    IAffinityDirective *entry = reinterpret_cast<IAffinityDirective *>(directive);
    if (entry != 0)
    {
        stageFlags |= 0x10;
        if (entry->vf08())
            MergeAffinityDirective(entry);
        else
            items0.push_back(reinterpret_cast<IAffinityDirective *&>(directive));
    }
}

#pragma inline_depth()

// FUNCTION: 0x00472410
Renderer::SubmissionStage::~SubmissionStage()
{
    DestroyContents();
}

void Renderer::SubmissionStage::SetRenderMode(int mode)
{
    renderMode = mode;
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
