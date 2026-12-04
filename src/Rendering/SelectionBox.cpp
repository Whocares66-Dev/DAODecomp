#include "Graphics/MaterialObjectManager.h"
#include "Graphics/GraphicsDriver.h"
#include "Eclipse/IGraphicsInternal.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"

// The VC8 SDK and compiler intrinsic headers disagree on these signatures.
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include "GraphicsStructures/SelectionBox.h"
#include <vector>
#include "GraphicsStructures/VertexElemEntry.h"
#undef _interlockedbittestandset
#undef _interlockedbittestandreset

class MaterialInstance
{
  public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void Draw(void *batch, void *viewState, int count);
};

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

template <>
void std::vector<GraphicsStructures::VertexElemEntry>::push_back(const GraphicsStructures::VertexElemEntry &);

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
    void **vt = *(void ***)this->materialInstance;
    ((void(__thiscall *)(void *, void *, void *, int))vt[2])(this->materialInstance, this->drawBatch,
                                                             Renderer::GetViewState(), 1);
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
            int *ptr = (int *)new VertexElement[3];
            if (ptr != 0)
            {
                ptr[2] = 3;
                ptr[3] = 0;
                ptr[5] = 0;
                ptr[1] = 0;
                ptr[0] = 0;
                ptr[4] = 0;
                ptr[8] = 4;
                ptr[9] = 10;
                ptr[11] = 0;
                ptr[7] = 0x10;
                ptr[6] = 0;
                ptr[10] = 0;
                ptr[12] = -1;
                D3DDriver::D3DGraphicsDriverManager *m = D3DDriver::D3DGraphicsDriverManager::Get();
                Graphics::GraphicsDriver *dev = m->GetCurrentDriver();
                if (dev != 0)
                {
                    this->vertexBuffer = dev->CreateVertexStream(this->vertices, 100, 3, 1, false, false);
                    if (this->vertexBuffer != 0)
                    {
                        VertexElemEntry e;
                        e.z1 = 0;
                        e.z2 = 0;
                        e.stride = GraphicsStructures::GetVertexStride(reinterpret_cast<VertexElement *>(ptr));
                        e.vb = this->vertexBuffer;
                        std::vector<VertexElemEntry> vec(0);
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
