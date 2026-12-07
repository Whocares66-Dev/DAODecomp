#pragma once

// Free functions defined in ShadowMaps.cpp, declared here once for all users.
namespace Renderer
{
namespace ShadowMaps
{
void SetEnabled(unsigned char);
} // namespace ShadowMaps
} // namespace Renderer

namespace Renderer
{
namespace ShadowMaps
{
void SetDetailLevel(int);
} // namespace ShadowMaps
} // namespace Renderer

namespace Renderer
{
namespace ShadowMaps
{
unsigned int GetPartitionMask(int);
} // namespace ShadowMaps
} // namespace Renderer

namespace Renderer
{
namespace ShadowMaps
{
void * GetCurrentPartition();
} // namespace ShadowMaps
} // namespace Renderer

namespace Renderer
{
namespace ShadowMaps
{
void * GetNearPartition();
} // namespace ShadowMaps
} // namespace Renderer

namespace Renderer
{
namespace ShadowMaps
{
void * GetFarPartition();
} // namespace ShadowMaps
} // namespace Renderer

namespace Renderer
{
namespace ShadowMaps
{
void StopPartition();
} // namespace ShadowMaps
} // namespace Renderer

namespace Renderer
{
namespace ShadowMaps
{
void BindBackbuffer();
} // namespace ShadowMaps
} // namespace Renderer
