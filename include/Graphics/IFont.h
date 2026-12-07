#pragma once

namespace Renderer
{
class RenderContext;
}
namespace Graphics
{
class IFont
{
  public:
    virtual ~IFont();
    virtual void DrawText(void *, int, int, unsigned int) = 0;
    virtual void LockVertexBuffer() = 0;
    virtual void Flush(Renderer::RenderContext *) = 0;
};
// The owner source emits the separately checked destructor definition.
#ifndef GRAPHICS_IFONT_OUT_OF_LINE_DESTRUCTOR
inline IFont::~IFont()
{
}
#endif
} // namespace Graphics
