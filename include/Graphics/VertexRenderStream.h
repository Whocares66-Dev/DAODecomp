#pragma once
#include "Graphics/RenderStream.h"
#include <d3d9.h>

namespace Graphics
{
class VertexRenderStream : public RenderStream
{
  public:
    virtual ~VertexRenderStream() = 0;
    virtual IDirect3DVertexBuffer9 *GetVertexBuffer() = 0; // slot 7
};

inline VertexRenderStream::~VertexRenderStream()
{
}
} // namespace Graphics
