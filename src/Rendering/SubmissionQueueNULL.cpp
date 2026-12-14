// The original translation unit of the object 0x00469530..0x004698E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Renderer/SubmissionQueueNULL.h"
#include "Renderer/EclipseUmbraScene.h"
#include "Renderer/RenderContext.h"
#include "Graphics.h"
#include "Graphics/IRenderableNode.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialSemantic.h"
#include "ECBase/ECDynArray.h"
#include <xmmintrin.h>
#include "Renderer/SubmissionQueue.h"
#include "Renderer/SubmissionQueueProgram.h"

// FUNCTION: 0x00469530
void Renderer::SubmissionQueueNULL::Render(RenderContext *drawContext)
{
    for (unsigned int i = 0; i < items.size(); ++i)
    {
        Graphics::IRenderableNode *item = items[i];
        Graphics::MaterialObjectInstance *obj = item->GetMaterialInstance();
        if (obj != 0)
        {
            RenderContext *ctx = drawContext;
            ctx->currentNode = item;
            const Math::Matrix4x4f *model = item->GetModelWorldMatrix();
            ctx->objectMatrix.row[0] = model->row[0];
            ctx->objectMatrix.row[1] = model->row[1];
            ctx->objectMatrix.row[2] = model->row[2];
            ctx->objectMatrix.row[3] = model->row[3];
            const Math::Matrix4x4f *world = item->GetWorldMatrix();
            ctx->partMatrix.row[0] = world->row[0];
            ctx->partMatrix.row[1] = world->row[1];
            ctx->partMatrix.row[2] = world->row[2];
            ctx->partMatrix.row[3] = world->row[3];

            if (depthWriteId != -1)
            {
                Graphics::MaterialSemantic *material;
                if ((obj->GetCategories() & lowLodMask) != 0)
                {
                    material = obj->FindMaterialById(depthWriteLowLodId);
                }
                else
                {
                    material = 0;
                    Graphics::MaterialSemantic *semantic = obj->GetSemantic();
                    if (semantic != 0)
                    {
                        unsigned __int64 mask = EclipseUmbraScene::s_nonOpaquePassMask;
                        if ((semantic->GetCategories() & mask) == 0)
                            material = obj->FindMaterialById(opaqueDepthWriteId);
                    }
                    if (material == 0)
                        material = obj->FindMaterialById(depthWriteId);
                }
                if (material == 0)
                    continue;
                obj->SetSemanticOverride(material, 1);
            }
            item->Render(ctx);
        }
    }
}

// the exe calls push_back out of line (0x0049D170, one folded body for 4-byte
// elements)
// FUNCTION: 0x004696B0
Renderer::SubmissionQueueNULL::~SubmissionQueueNULL()
{
}

// FUNCTION: 0x004696D0
void Renderer::SubmissionQueue::AddAll(ECBase::ECDynArray<Graphics::IRenderableNode *> *items)
{
    unsigned count = items->size();
    Graphics::IRenderableNode **base = items->Begin();
    for (unsigned i = 0; i < count; ++i)
    {
        Submit(base[i]);
    }
}

// FUNCTION: 0x00469760
void Renderer::SubmissionQueueNULL::Remove(ECBase::ECDynArray<Graphics::IRenderableNode *> *v)
{
    unsigned int n = v->InlineSize();
    Graphics::IRenderableNode **value = v->Begin();
    if (n > 0)
    {
        do
        {
            items.RemoveValue(*value);
            value = value + 1;
            n = n - 1;
        } while (n != 0);
    }
}

// FUNCTION: 0x004697D0
Renderer::SubmissionQueueNULL::SubmissionQueueNULL()
    : SubmissionQueue(0), depthWriteId(-1), opaqueDepthWriteId(-1), depthWriteLowLodId(-1), items(0)
{
    lowLodMask = Graphics::ParseMaterialCategory(L"LowLOD");
}

// FUNCTION: 0x00469850
void Renderer::SubmissionQueueNULL::Submit(Graphics::IRenderableNode *obj)
{
    items.push_back(obj);
}

// FUNCTION: 0x00469860
void Renderer::SubmissionQueueNULL::Clear()
{
    items.Clear(false);
}
