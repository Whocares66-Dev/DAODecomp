#include "PCH/GraphicsPCH.h"
#include "Graphics/MaterialObjectManager.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "Renderer/VertexStreamList.h"
#include "Eclipse/IGraphicsInternal.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"

// The VC8 SDK and compiler intrinsic headers disagree on these signatures.
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include "GraphicsStructures/SelectionBox.h"
#include "ECBase/ECDynArray.h"
#include <vector>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset

namespace Renderer
{
void *GetViewState();
}

namespace GraphicsStructures
{
struct VertexBlock
{
    int d[25];
};
} // namespace GraphicsStructures

extern Eclipse::IGraphicsInternal *g_graphics;

namespace GraphicsStructures
{
unsigned int GetVertexStride(VertexElement *elements);
}

template __declspec(noinline) void std::vector<Renderer::VertexStreamEntry>::push_back(
    const Renderer::VertexStreamEntry &);

// Integer backing storage retains the original function's non-GS stack frame.
struct LiteralWString
{
    unsigned storage[sizeof(ECBase::ECString) / sizeof(unsigned)];
    __forceinline LiteralWString(const wchar_t *s)
    {
        ((ECBase::ECString *)storage)->ECBase::ECString::ECString(s);
    }
    __forceinline ~LiteralWString()
    {
        ((ECBase::ECString *)storage)->ECBase::ECString::~ECString();
    }
};

// From
// src/Rendering/0x00554D80_GraphicsStructures_SelectionBox_ReleaseGraphics.cpp
// FUNCTION: 0x00554D70 IGameRenderOperation::~IGameRenderOperation
// FUNCTION: 0x00554D80
void GraphicsStructures::SelectionBox::ReleaseGraphics()
{
    Graphics::GraphicsDriver *driver = Graphics::GetSubmitDriver();
    driver->DestroyBatch((Graphics::Batch *)this->drawBatch);
    this->drawBatch = 0;
}

// From src/Rendering/0x00554DA0_GraphicsStructures_SelectionBox_Execute.cpp
// FUNCTION: 0x00554DA0
void GraphicsStructures::SelectionBox::Execute()
{
    if (!this->visible)
    {
        return;
    }
    D3DDriver::D3DGraphicsDriverManager *mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    Graphics::GraphicsDriver *dev = mgr->GetCurrentDriver();
    void *locked = dev->LockBuffer(this->vertexBuffer, 0, 0, 1);
    *(VertexBlock *)locked = *(VertexBlock *)this->vertices;
    dev->UnlockBuffer(this->vertexBuffer);
    static_cast<Graphics::MaterialObjectInstance *>(this->materialInstance)
        ->Render(this->drawBatch, Renderer::GetViewState(), 1);
}

// From
// src/Rendering/0x00554E10_GraphicsStructures_SelectionBox_SelectionBox.cpp
// FUNCTION: 0x00554E10
GraphicsStructures::SelectionBox::~SelectionBox()
{
    g_graphics->RemoveEndFrameTask(this);
    this->ReleaseGraphics();
}

// From src/Rendering/0x00554E80_GraphicsStructures_SelectionBox_SetCorners.cpp
// FUNCTION: 0x00554E80
void GraphicsStructures::SelectionBox::SetCorners(int *topLeft, int *bottomRight)
{
    int x0 = *topLeft;
    double a0 = (double)x0 + (double)x0;
    float fVar1 = (float)(a0 / (float)(unsigned)g_graphics->vf40() - 1.0);
    Eclipse::IGraphicsInternal *dev0 = g_graphics;
    int y0 = *(topLeft + 1);
    float fVar2 = (float)-(((double)y0 + (double)y0) / (float)(unsigned)dev0->GetFrequency() - 1.0);
    int x1 = bottomRight[0];
    double a2 = (double)x1 + (double)x1;
    float fVar3 = (float)(a2 / (float)(unsigned)g_graphics->vf40() - 1.0);
    Eclipse::IGraphicsInternal *dev1 = g_graphics;
    int y1 = bottomRight[1];
    double a3 = (double)y1 + (double)y1;
    float fVar4 = (float)-(a3 / (float)(unsigned)dev1->GetFrequency() - 1.0);

    SelectionBoxVertex *src = this->vertices;
    SelectionBoxVertex *dst = &this->vertices[4];
    src[0].x = fVar1;
    dst[-4].y = fVar2;
    dst[-3].x = fVar3;
    dst[-2].x = fVar3;
    dst[-3].y = fVar2;
    dst[-2].y = fVar4;
    dst[-1].y = fVar4;
    dst[-1].x = fVar1;
    ((Math::VectorUA4f *)&dst->x)->Math::VectorUA4f::VectorUA4f(this->vertices);
    dst->colorBgra[0] = src->colorBgra[0];
    dst->colorBgra[1] = src->colorBgra[1];
    dst->colorBgra[2] = src->colorBgra[2];
    dst->colorBgra[3] = src->colorBgra[3];
}

// From
// src/Rendering/0x00555000_GraphicsStructures_SelectionBox_CreateGraphics.cpp
namespace GraphicsStructures
{
// FUNCTION: 0x00555000
bool SelectionBox::CreateGraphics()
{
    if (this->drawBatch == 0)
    {
        Graphics::MaterialObjectManager *mgr = Graphics::MaterialObjectManager::Get();
        {
            LiteralWString name(L"ScreenSpace");
            this->materialInstance = mgr->CreateInstance((ECBase::ECString *)name.storage);
        }
        if (this->materialInstance != 0)
        {
            VertexElement *ptr = new VertexElement[3];
            if (ptr != 0)
            {
                ptr[0].type = 3;
                ptr[0].usage = 0;
                ptr[0].method = 0;
                ptr[0].offset = 0;
                ptr[0].stream = 0;
                ptr[0].usageIndex = 0;
                ptr[1].type = 4;
                ptr[1].usage = 10;
                ptr[1].method = 0;
                ptr[1].offset = 0x10;
                ptr[1].stream = 0;
                ptr[1].usageIndex = 0;
                ptr[2].stream = -1;
                D3DDriver::D3DGraphicsDriverManager *m = D3DDriver::D3DGraphicsDriverManager::Get();
                Graphics::GraphicsDriver *dev = m->GetCurrentDriver();
                if (dev != 0)
                {
                    this->vertexBuffer = dev->CreateVertexStream(this->vertices, 100, 3, 1, false, false);
                    if (this->vertexBuffer != 0)
                    {
                        volatile Renderer::VertexStreamEntry eStorage;
                        Renderer::VertexStreamEntry &e = const_cast<Renderer::VertexStreamEntry &>(eStorage);
                        e.number = 0;
                        e.byteOffset = 0;
                        eStorage.stride = GraphicsStructures::GetVertexStride(ptr);
                        e.stream = this->vertexBuffer;
                        ECBase::ECDynArray<Renderer::VertexStreamEntry> vec(0);
                        vec.push_back(e);
                        this->drawBatch = dev->CreateBatch(&vec, 5, 4, 0, ptr, 0);
                        if (this->drawBatch == 0)
                        {
                            return false;
                        }
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

} // namespace GraphicsStructures

// From
// src/Rendering/0x005551B0_GraphicsStructures_SelectionBox_SelectionBox.cpp
// FUNCTION: 0x005551B0
GraphicsStructures::SelectionBox::SelectionBox(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
    this->drawBatch = 0;
    this->vertexBuffer = 0;
    this->visible = false;
    this->pending = true;
    g_graphics->AddEndFrameTask(this);
    unsigned char *p = (unsigned char *)&this->vertices[0] + 0x10;
    int i = 5;
    do
    {
        // constructed in place without a null test (the exe has none)
        ((Math::VectorUA4f *)(p - 0x10))
            ->Math::VectorUA4f::VectorUA4f((const void *)&Math::VectorUA4f(0.0f, 0.0f, 1.0f, 1.0f));
        p[0] = b;
        p[1] = g;
        p[2] = r;
        p[3] = a;
        p += 0x14;
        i = i - 1;
    } while (i != 0);
    this->CreateGraphics();
}

// Slot 2: the exe shares this empty body with the other no-argument no-ops (0x005BDCF0).
void GraphicsStructures::SelectionBox::Restore()
{
}
