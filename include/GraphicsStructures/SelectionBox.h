#pragma once
#include "IGameRenderOperation.h"
#include "Math/VectorUA4f.h"

#include <windows.h>
#include <GraphicsStructures/VertexElement.h>

namespace Graphics
{
class VertexRenderStream;
class MaterialObjectInstance;
class Batch;
}
namespace GraphicsStructures
{
struct SelectionBoxVertex
{
    Math::VectorUA4f position;  // +0x00
    unsigned char colorBgra[4]; // +0x10
};

class SelectionBox : public IGameRenderOperation
{
  public:
    virtual ~SelectionBox(); // slot 0, 0x00554FE0
    virtual void Execute();  // override slot 1, matched, 0x00554DA0
    virtual void Restore();  /* override slot 2, not yet matched, named after
                                MinimapRefreshOperation::Restore */
    void ReleaseGraphics();
    void SetCorners(int *topLeft, int *bottomRight);
    bool CreateGraphics();
    SelectionBox(unsigned char r, unsigned char g, unsigned char b, unsigned char a);
    SelectionBoxVertex vertices[5]; // +0x8
    Graphics::MaterialObjectInstance *materialInstance; // +0x6C
    Graphics::Batch *drawBatch;                // +0x70
    Graphics::VertexRenderStream *vertexBuffer; // +0x74
    bool visible;                   // +0x78
    char pad_0079[0x3];             // +0x79 to the end, unproven
};
} // namespace GraphicsStructures
