// The original translation unit of the object 0x00469530..0x004698E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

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

// From src/Rendering/0x00469530_Renderer_SubmissionQueueNULL_Render.cpp
// FUNCTION: 0x00469530
void Renderer::SubmissionQueueNULL::Render(RenderContext *drawContext)
{
    for (unsigned int i = 0; i < items.size();)
    {
        Graphics::IRenderableNode *item = items[i];
        Graphics::MaterialObjectInstance *obj = item->GetMaterialInstance();
        if (obj != 0)
        {
            RenderContext *ctx = drawContext;
            ctx->currentNode = item;
            const Math::Matrix4x4f *model = reinterpret_cast<const Math::Matrix4x4f *>(item->GetModelWorldMatrix());
            ctx->objectMatrix.row[0] = model->row[0];
            ctx->objectMatrix.row[1] = model->row[1];
            ctx->objectMatrix.row[2] = model->row[2];
            ctx->objectMatrix.row[3] = model->row[3];
            const Math::Matrix4x4f *world = reinterpret_cast<const Math::Matrix4x4f *>(item->GetWorldMatrix());
            ctx->partMatrix.row[0] = world->row[0];
            ctx->partMatrix.row[1] = world->row[1];
            ctx->partMatrix.row[2] = world->row[2];
            ctx->partMatrix.row[3] = world->row[3];

            if (f8 != -1)
            {
                Graphics::MaterialSemantic *material;
                union {
                    unsigned __int64 value;
                    struct
                    {
                        unsigned lo, hi;
                    };
                } cats;
                cats.value = obj->GetCategories();
                cats.lo &= f18;
                cats.hi &= f1C;
                if (cats.value != 0)
                {
                    material = obj->FindMaterialById(f10);
                }
                else
                {
                    material = 0;
                    Graphics::MaterialSemantic *semantic = obj->GetSemantic();
                    if (semantic != 0)
                    {
                        unsigned __int64 mask = EclipseUmbraScene::s_nonOpaquePassMask;
                        if ((semantic->GetCategories() & mask) == 0)
                            material = obj->FindMaterialById(fC);
                    }
                    if (material == 0)
                        material = obj->FindMaterialById(f8);
                }
                if (material == 0)
                    goto next;
                obj->SetSemanticOverride(material, 1);
            }
            item->Render(ctx);
        }
    next:
        ++i;
    }
}

// the exe calls push_back out of line (0x0049D170, one folded body for 4-byte
// elements)
// src/Rendering/0x004696B0_Renderer_SubmissionQueueNULL_SubmissionQueueNULL.cpp
// FUNCTION: 0x004696B0
Renderer::SubmissionQueueNULL::~SubmissionQueueNULL()
{
}

// From src/Rendering/0x004696D0_Renderer_SubmissionQueue_AddAll.cpp
// FUNCTION: 0x004696D0
void Renderer::SubmissionQueue::AddAll(ECBase::ECDynArray<Graphics::IRenderableNode *> *items)
{
    std::vector<Graphics::IRenderableNode *> &v = *items;
    unsigned count = v.size();
    Graphics::IRenderableNode **base;
    if (!v.empty())
        base = &v.front();
    else
        base = 0;
    for (unsigned i = 0; i < count; ++i)
    {
        Submit(base[i]);
    }
}

// From src/Rendering/0x00469760_Renderer_SubmissionQueueNULL_Remove.cpp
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

// From
// src/Rendering/0x004697D0_Renderer_SubmissionQueueNULL_SubmissionQueueNULL.cpp
// FUNCTION: 0x004697D0
Renderer::SubmissionQueueNULL::SubmissionQueueNULL() : SubmissionQueue(0), f8(-1), fC(-1), f10(-1), items(0)
{
    unsigned __int64 r = Graphics::ParseMaterialCategory(L"LowLOD");
    f18 = (int)r;
    f1C = (int)(r >> 32);
}

// From src/Rendering/0x00469850_Renderer_SubmissionQueueNULL_Submit.cpp
// FUNCTION: 0x00469850
void Renderer::SubmissionQueueNULL::Submit(Graphics::IRenderableNode *obj)
{
    items.push_back(obj);
}

// From src/Rendering/0x00469860_Renderer_SubmissionQueueNULL_Clear.cpp
// FUNCTION: 0x00469860
void Renderer::SubmissionQueueNULL::Clear()
{
    items.Clear(false);
}
