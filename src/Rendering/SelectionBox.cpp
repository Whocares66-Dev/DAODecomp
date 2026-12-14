#include "PCH/GraphicsPCH.h"
#include "Graphics/LockFlags.h"
#include "Graphics/ResourceUsage.h"
#include "Graphics/MaterialObjectManager.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/VertexRenderStream.h"
#include "Renderer/VertexStreamList.h"
#include "Eclipse/IGraphicsInternal.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"

#include "GraphicsStructures/SelectionBox.h"
#include "ECBase/ECDynArray.h"
#include <vector>
#include "Renderer/EclipseUmbraCommander.h"

extern Eclipse::IGraphicsInternal *g_graphics;

// FrameBufferEffects.cpp instantiates the stream-list append (0x0087EBD0).
extern template void std::vector<Renderer::VertexStreamEntry>::push_back(const Renderer::VertexStreamEntry &);

// From
// src/Rendering/0x00554D80_GraphicsStructures_SelectionBox_ReleaseGraphics.cpp
// FUNCTION: 0x00554D70 IGameRenderOperation::~IGameRenderOperation
// FUNCTION: 0x00554D80
void GraphicsStructures::SelectionBox::ReleaseGraphics()
{
    Graphics::GraphicsDriver *driver = Graphics::GetSubmitDriver();
    driver->DestroyBatch(this->drawBatch);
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
    void *locked = dev->LockBuffer(this->vertexBuffer, 0, 0, Graphics::LockDiscard);
    memcpy(locked, this->vertices, sizeof this->vertices);
    dev->UnlockBuffer(this->vertexBuffer);
    this->materialInstance->Render(this->drawBatch, Renderer::GetViewState(), 1);
}

// From
// src/Rendering/0x00554E10_GraphicsStructures_SelectionBox_SelectionBox.cpp
// FUNCTION: 0x00554E10
GraphicsStructures::SelectionBox::~SelectionBox()
{
    g_graphics->RemoveEndFrameTask(this);
    this->ReleaseGraphics();
}

// The viewport getters return int, but SetCorners converts their results as unsigned dimensions.
static inline double ScaleViewportPixel(int pixel, unsigned extent)
{
    const float dimension = extent;
    return 2.0 * pixel / dimension;
}

// From src/Rendering/0x00554E80_GraphicsStructures_SelectionBox_SetCorners.cpp
// FUNCTION: 0x00554E80
void GraphicsStructures::SelectionBox::SetCorners(int *topLeft, int *bottomRight)
{
    const int x0 = topLeft[0];
    const float left = ScaleViewportPixel(x0, g_graphics->vf40()) - 1.0;
    Eclipse::IGraphicsInternal *graphics = g_graphics;
    const int y0 = topLeft[1];
    const float top = -(ScaleViewportPixel(y0, graphics->GetFrequency()) - 1.0);

    const int x1 = bottomRight[0];
    const float right = ScaleViewportPixel(x1, g_graphics->vf40()) - 1.0;
    graphics = g_graphics;
    const int y1 = bottomRight[1];
    const float bottom = -(ScaleViewportPixel(y1, graphics->GetFrequency()) - 1.0);

    vertices[0].position.x = left;
    vertices[0].position.y = top;
    vertices[1].position.x = right;
    vertices[2].position.x = right;
    vertices[1].position.y = top;
    vertices[2].position.y = bottom;
    vertices[3].position.y = bottom;
    vertices[3].position.x = left;
    vertices[4] = vertices[0];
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
        this->materialInstance = mgr->CreateInstance(L"ScreenSpace");
        if (this->materialInstance != 0)
        {
            VertexElement *elements = new VertexElement[3];
            if (elements != 0)
            {
                elements[0].type = D3DDECLTYPE_FLOAT4;
                elements[0].usage = D3DDECLUSAGE_POSITION;
                elements[0].method = D3DDECLMETHOD_DEFAULT;
                elements[0].offset = offsetof(SelectionBoxVertex, position);
                elements[0].stream = 0;
                elements[0].usageIndex = 0;
                elements[1].type = D3DDECLTYPE_D3DCOLOR;
                elements[1].usage = D3DDECLUSAGE_COLOR;
                elements[1].method = D3DDECLMETHOD_DEFAULT;
                elements[1].offset = offsetof(SelectionBoxVertex, colorBgra);
                elements[1].stream = 0;
                elements[1].usageIndex = 0;
                elements[2].stream = -1;
                D3DDriver::D3DGraphicsDriverManager *m = D3DDriver::D3DGraphicsDriverManager::Get();
                Graphics::GraphicsDriver *dev = m->GetCurrentDriver();
                if (dev != 0)
                {
                    this->vertexBuffer =
                        dev->CreateVertexStream(this->vertices, sizeof(vertices),
                                                Graphics::UsageDynamic | Graphics::UsageWriteOnly, 1, false, false);
                    if (this->vertexBuffer != 0)
                    {
                        Renderer::VertexStreamEntry entry;
                        entry.number = 0;
                        entry.byteOffset = 0;
                        entry.stride = GraphicsStructures::GetVertexStride(elements);
                        entry.stream = this->vertexBuffer;
                        ECBase::ECDynArray<Renderer::VertexStreamEntry> streams(0);
                        streams.push_back(entry);
                        this->drawBatch = dev->CreateBatch(&streams, 5, 4, 0, elements, 0);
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
    for (int i = 0; i < 5; ++i)
    {
        vertices[i].position = Math::VectorUA4f(0.0f, 0.0f, 1.0f, 1.0f);
        vertices[i].colorBgra[0] = b;
        vertices[i].colorBgra[1] = g;
        vertices[i].colorBgra[2] = r;
        vertices[i].colorBgra[3] = a;
    }
    this->CreateGraphics();
}

// Slot 2: the exe shares this empty body with the other no-argument no-ops (0x005BDCF0).
void GraphicsStructures::SelectionBox::Restore()
{
}
