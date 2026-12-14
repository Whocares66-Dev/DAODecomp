#pragma once

namespace ECBase
{
class ECString;
}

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
    virtual void DrawText(const ECBase::ECString *, int, int, const float *) = 0;
    virtual void LockVertexBuffer() = 0;
    virtual void Flush(Renderer::RenderContext *) = 0;
};
inline IFont::~IFont()
{
}
} // namespace Graphics
