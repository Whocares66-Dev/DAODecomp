#pragma once

// Free functions defined in Graphics_ProvideMatrixParameter.cpp, declared here once for all users.
namespace Graphics
{
class MaterialParam;
} // namespace Graphics
namespace Graphics
{
class MaterialParameterBlock;
} // namespace Graphics
namespace Renderer
{
class RenderContext;
} // namespace Renderer

namespace Graphics
{
bool ProvideShaderParameter(MaterialParam *, ::Renderer::RenderContext *, MaterialParameterBlock *);
} // namespace Graphics
