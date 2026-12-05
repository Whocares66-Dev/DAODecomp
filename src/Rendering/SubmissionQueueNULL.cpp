// The original translation unit of the object 0x00469510..0x004698E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Renderer/EclipseToolsetUmbraServices.h"

extern "C" void *__cdecl malloc(unsigned int size);

extern "C" void __cdecl free(void *memblock);

extern "C" void __cdecl _invalid_parameter_noinfo();

#include "Renderer/SubmissionQueueNULL.h"
#include "Renderer/EclipseUmbraScene.h"
#include "Renderer/RenderContext.h"
#include "Graphics.h"
#include "Graphics/IRenderableNode.h"
#include "Graphics/MaterialObjectInstance.h"
#include "MaterialObjectRef.h"
#include "Graphics/MaterialSemantic.h"
#include "ECBase/ECDynArray.h"
#include <xmmintrin.h>

extern "C" void _ReadWriteBarrier();

#include "Renderer/SubmissionQueue.h"
#include "Renderer/SubmissionQueueProgram.h"

// From
// src/Tools/0x00469510_Renderer_EclipseToolsetUmbraServices_allocateMemory.cpp
// FUNCTION: 0x00469510
void *Renderer::EclipseToolsetUmbraServices::allocateMemory(unsigned int size)
{
    return malloc(size);
}

// From
// src/Tools/0x00469520_Renderer_EclipseToolsetUmbraServices_deallocateMemory.cpp
// FUNCTION: 0x00469520
void Renderer::EclipseToolsetUmbraServices::deallocateMemory(void *block)
{
    free(block);
}

Renderer::EclipseToolsetUmbraServices *MakeEclipseToolsetUmbraServices()
{
    return new Renderer::EclipseToolsetUmbraServices;
}

// From src/Rendering/0x00469530_Renderer_SubmissionQueueNULL_Render.cpp
// FUNCTION: 0x00469530
void Renderer::SubmissionQueueNULL::Render(void *drawContext)
{
    for (unsigned int i = 0; i < items.size();)
    {
        Graphics::IRenderableNode *item = items[i];
        Graphics::MaterialObjectInstance *obj =
            static_cast<Graphics::MaterialObjectInstance *>(item->GetMaterialInstance());
        if (obj != 0)
        {
            RenderContext *ctx = static_cast<RenderContext *>(drawContext);
            ctx->currentNode = item;
            const __m128 *model = reinterpret_cast<const __m128 *>(item->GetModelWorldMatrix());
            ctx->objectMatrix[0] = model[0];
            ctx->objectMatrix[1] = model[1];
            ctx->objectMatrix[2] = model[2];
            ctx->objectMatrix[3] = model[3];
            const __m128 *world = reinterpret_cast<const __m128 *>(item->GetWorldMatrix());
            ctx->partMatrix[0] = world[0];
            ctx->partMatrix[1] = world[1];
            ctx->partMatrix[2] = world[2];
            ctx->partMatrix[3] = world[3];

            if (f8 != -1)
            {
                void *material;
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
                    material = reinterpret_cast<MaterialObjectRef *>(obj)->FindMaterialById(f10);
                }
                else
                {
                    material = 0;
                    Graphics::MaterialSemantic *semantic = obj->GetSemantic();
                    if (semantic != 0)
                    {
                        unsigned __int64 mask = EclipseUmbraScene::s_nonOpaquePassMask;
                        if ((semantic->GetCategories() & mask) == 0)
                            material = reinterpret_cast<MaterialObjectRef *>(obj)->FindMaterialById(fC);
                    }
                    if (material == 0)
                        material = reinterpret_cast<MaterialObjectRef *>(obj)->FindMaterialById(f8);
                }
                if (material == 0)
                    goto next;
                obj->SetSemanticOverride(material, 1);
            }
            item->Render(drawContext);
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
void Renderer::SubmissionQueue::AddAll(void *items)
{
    AddAllItems(items);
}

// From src/Rendering/0x00469760_Renderer_SubmissionQueueNULL_Remove.cpp
// FUNCTION: 0x00469760
void Renderer::SubmissionQueueNULL::Remove(void *objects)
{
    ECBase::ECDynArray<Graphics::IRenderableNode *> *v =
        static_cast<ECBase::ECDynArray<Graphics::IRenderableNode *> *>(objects);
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
void Renderer::SubmissionQueueNULL::Submit(void *obj)
{
    items.push_back(reinterpret_cast<Graphics::IRenderableNode *const &>(obj));
}

// From src/Rendering/0x00469860_Renderer_SubmissionQueueNULL_Clear.cpp
// FUNCTION: 0x00469860
void Renderer::SubmissionQueueNULL::Clear()
{
    items.Clear(false);
}
