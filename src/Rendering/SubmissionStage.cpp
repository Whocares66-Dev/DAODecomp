#include "Renderer/SubmissionStage.h"
#include "Renderer/SubmissionClass.h"
#include "Renderer/RenderContext.h"
#include "Renderer/IAffinityDirective.h"
#include "Renderer/ISubmissionOperation.h"
#include "Renderer/ISubmissionSwitch.h"
#include "Graphics/IRenderableNode.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialTechnique.h"
#include "SmartData/Attribute.h"
#include "VC8StringOperations.h"
#include "dao_vc8_intrin.h"

#pragma intrinsic(_ReadWriteBarrier)

template __declspec(noinline) bool std::vector<void *>::empty() const;
template __declspec(noinline) void std::vector<Renderer::IAffinityDirective *>::_Tidy() throw();
template __declspec(noinline) void std::vector<Graphics::IRenderableNode *>::_Tidy() throw();
template __declspec(noinline) void std::vector<Renderer::ISubmissionOperation *>::_Tidy() throw();

template <> inline ECBase::ECDynArray<Renderer::IAffinityDirective *>::~ECDynArray()
{
}
template <> inline ECBase::ECDynArray<Graphics::IRenderableNode *>::~ECDynArray()
{
}
template <> inline ECBase::ECDynArray<Renderer::ISubmissionOperation *>::~ECDynArray()
{
}

inline __declspec(noinline) bool Renderer::SubmissionClass::GetFirstObjectMaterial(void **out)
{
    ECBase::ECDynArray<void *> *v = reinterpret_cast<ECBase::ECDynArray<void *> *>(&objects);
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
        Graphics::IRenderableNode *o = static_cast<Graphics::IRenderableNode *>(*p);
        void *m = o->GetMaterialInstance();
        if (m != 0)
        {
            void *r = static_cast<SmartData::Attribute<void *> *>(m)->Get();
            *out = r;
            return r != 0;
        }
    }
    return false;
}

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
        return reinterpret_cast<Graphics::MaterialTechnique *>(material->semanticOverride.first->GetTechnique());
    return reinterpret_cast<Graphics::MaterialTechnique *>(material->semantic->GetTechnique());
}

static __forceinline void GetPassesData(ECBase::ECDynArray<Graphics::MaterialPass *> *passes,
                                        Graphics::MaterialPass **&data)
{
    data = VecBegin(*passes);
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
        ctx->probe = reinterpret_cast<ProbeSource *>(node);
        const __m128 *m40 = reinterpret_cast<const __m128 *>(node->GetModelWorldMatrix());
        ctx->objectMatrix[0] = m40[0];
        ctx->objectMatrix[1] = m40[1];
        ctx->objectMatrix[2] = m40[2];
        ctx->objectMatrix[3] = m40[3];
        const __m128 *m80 = reinterpret_cast<const __m128 *>(node->GetWorldMatrix());
        ctx->partMatrix[0] = m80[0];
        ctx->partMatrix[1] = m80[1];
        ctx->partMatrix[2] = m80[2];
        ctx->partMatrix[3] = m80[3];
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
                Graphics::MaterialTechnique *tech = reinterpret_cast<Graphics::MaterialTechnique *>(
                    reinterpret_cast<Graphics::MaterialSemantic *>(material)->GetTechnique());
                ECBase::ECDynArray<Graphics::MaterialPass *> *passList = tech->GetPasses();
                Graphics::MaterialPass **p = passList->Begin();
                passes = p;
                passCount = passList->size();
            }

            for (unsigned int passIdx = 0; passIdx < passCount; ++passIdx)
            {
                Graphics::MaterialPass *pass = passes[passIdx];
                for (unsigned int i = 0; i < objCount; ++i)
                {
                    ctx->probe = reinterpret_cast<ProbeSource *>(objects[i]);
                    __m128 *m1 = reinterpret_cast<__m128 *>(objects[i]->GetModelWorldMatrix());
                    ctx->objectMatrix[0] = m1[0];
                    ctx->objectMatrix[1] = m1[1];
                    ctx->objectMatrix[2] = m1[2];
                    ctx->objectMatrix[3] = m1[3];
                    __m128 *m2 = reinterpret_cast<__m128 *>(objects[i]->GetWorldMatrix());
                    ctx->partMatrix[0] = m2[0];
                    ctx->partMatrix[1] = m2[1];
                    ctx->partMatrix[2] = m2[2];
                    ctx->partMatrix[3] = m2[3];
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
            ctx->probe = reinterpret_cast<ProbeSource *>(node);
            const __m128 *firstMatrix = reinterpret_cast<const __m128 *>(node->GetModelWorldMatrix());
            ctx->objectMatrix[0] = firstMatrix[0];
            ctx->objectMatrix[1] = firstMatrix[1];
            ctx->objectMatrix[2] = firstMatrix[2];
            ctx->objectMatrix[3] = firstMatrix[3];
            const __m128 *secondMatrix = reinterpret_cast<const __m128 *>(node->GetWorldMatrix());
            ctx->partMatrix[0] = secondMatrix[0];
            ctx->partMatrix[1] = secondMatrix[1];
            ctx->partMatrix[2] = secondMatrix[2];
            ctx->partMatrix[3] = secondMatrix[3];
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
                    nextTechnique =
                        reinterpret_cast<MaterialTechnique *>(material->semanticOverride.first->GetTechnique());
                    _ReadWriteBarrier();
                }
                else
                {
                    nextTechnique = reinterpret_cast<MaterialTechnique *>(material->semantic->GetTechnique());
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
                Graphics::MaterialTechnique *tech = reinterpret_cast<Graphics::MaterialTechnique *>(ms->GetTechnique());
                void *pass = tech->GetPass(self->passIndex);
                ctx->probe = reinterpret_cast<ProbeSource *>(f10[i]);
                const __m128 *src = reinterpret_cast<const __m128 *>(f10[i]->GetModelWorldMatrix());
                ctx->objectMatrix[0] = src[0];
                ctx->objectMatrix[1] = src[1];
                ctx->objectMatrix[2] = src[2];
                ctx->objectMatrix[3] = src[3];
                src = reinterpret_cast<const __m128 *>(f10[i]->GetWorldMatrix());
                ctx->partMatrix[0] = src[0];
                ctx->partMatrix[1] = src[1];
                ctx->partMatrix[2] = src[2];
                ctx->partMatrix[3] = src[3];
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
    switch (reinterpret_cast<int>(p->unk8))
    {
    case 0:
        items20.push_back(operation);
        p->unk4 = reinterpret_cast<int>(this);
        return;
    case 1:
        items40.push_back(operation);
        p->unk4 = reinterpret_cast<int>(this);
        return;
    case 2:
        items30.push_back(operation);
        p->unk4 = reinterpret_cast<int>(this);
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
        // This call uses the result of affinity directive slot 2.
        typedef bool(__thiscall * CanMerge)(IAffinityDirective *);
        if ((*reinterpret_cast<CanMerge **>(entry))[2](entry))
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

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
#include "ECBase/ECDynArrayOps.h"
