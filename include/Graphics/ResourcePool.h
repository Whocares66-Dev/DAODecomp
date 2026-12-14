#pragma once

namespace Graphics
{
// GraphicsDriver memory pools: the index into D3DGraphicsDriver::s_poolToD3D (0x00B2DC20), which CreateTexture2D and
// CreateTextureCubeMap translate to the D3DPOOL named here.
enum ResourcePool
{
    PoolDefault = 0,
    PoolManaged = 1,
    PoolSystemMem = 2,
    PoolScratch = 3
};
} // namespace Graphics
