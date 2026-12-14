#pragma once

// GraphicsDriver resource flags, translated to D3DUSAGE bits by ToUsage.
namespace Graphics
{
enum ResourceUsage
{
    UsageDynamic = 1,
    UsageWriteOnly = 2,
    UsageGenerateMipmaps = 4,
    UsageRenderTarget = 8
};
} // namespace Graphics
