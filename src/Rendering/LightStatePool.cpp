#include "ChunkPool.h"
#include "Renderer/LightState.h"
#include "GraphicsStructures/ObjectParams.h"

#include <stddef.h>

template __declspec(noinline) __declspec(nothrow) void std::vector<Renderer::LightState *>::_Tidy();
template __declspec(noinline) void std::vector<Renderer::LightState *>::resize(size_type);
template __declspec(noinline) std::vector<void *>::size_type std::vector<void *>::size() const;

namespace
{
typedef ChunkPool<Renderer::LightState> StdLayoutClass0;
typedef char StdOffset0_items[offsetof(StdLayoutClass0, chunks) == 0x0 ? 1 : -1];
typedef char StdOffset0_freeList[offsetof(StdLayoutClass0, records) == 0x10 ? 1 : -1];
typedef char StdOffset0_unk20[offsetof(StdLayoutClass0, usedCount) == 0x20 ? 1 : -1];
typedef char StdOffset0_mutex[offsetof(StdLayoutClass0, mutex) == 0x24 ? 1 : -1];
} // namespace

// From src/Rendering/0x00574EF0_Renderer_LightStatePool_ReleaseAll.cpp
namespace Renderer
{
} // namespace Renderer

// The lightmap atlas array's vector destructor: out of line, called from
// ObjectParams' destructor (which only declares this specialization).
// FUNCTION: 0x00575740 std::vector<MeshLightmapRecord>::~vector
template __declspec(noinline) std::vector<MeshLightmapRecord>::~vector();
