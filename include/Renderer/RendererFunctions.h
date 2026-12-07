#pragma once

// Free functions defined in Renderer.cpp, declared here once for all users.
namespace Graphics
{
class GraphicsDriver;
} // namespace Graphics
struct HWND__;
namespace Renderer
{
class Renderer;
} // namespace Renderer

namespace Renderer
{
void SetMultisampleRequest(int);
} // namespace Renderer

namespace Renderer
{
Renderer * CreateRenderer(::Graphics::GraphicsDriver *, ::HWND__ *, void *, int, int, int, int, int, int, int, bool);
} // namespace Renderer

namespace Renderer
{
Renderer * CreateOverlayRenderer(Renderer *);
} // namespace Renderer
