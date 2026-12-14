#pragma once

namespace Graphics
{
// Depth surface of a texture render target, D3DGraphicsDriver::CreateTextureRenderTarget (0x008696E0): none, the
// device's current depth-stencil surface (dropped when it is multisampled), or a new depth-stencil surface of the
// requested format that the target owns.
enum RenderTargetDepth
{
    RenderTargetDepthNone = 0,
    RenderTargetDepthDevice = 1,
    RenderTargetDepthOwn = 2
};
} // namespace Graphics
