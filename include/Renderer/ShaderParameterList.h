#pragma once
// Renderer::ShaderParameterList: a growable list of Renderer::ShaderParameter.
// Clear 0x0045A410 reads [this+4] (first), [this+8] (last) and passes the
// vector's own address to erase/swap/resize: a std::vector<ShaderParameter> at
// +0 (VC8 layout: allocator pad, first, last, end), so sizeof 0x10; no
// allocation or neighbouring member proves it. No virtual functions.
#include "Renderer/ShaderParameter.h"
#include <vector>

namespace Renderer
{
class ShaderParameterList
{
  public:
    void Clear(bool releaseMemory); // 0x0045A410, ret 4: true erases everything
                                    // and frees the storage, false resizes to 0

    std::vector<ShaderParameter> items; // +0x00
};
} // namespace Renderer
