#pragma once
// Renderer::ShaderParameterList: a growable list of Renderer::ShaderParameter.
// Clear 0x0045A410 reads [this+4] (first), [this+8] (last) and passes its own
// address to erase/swap/resize: it is a std::vector<ShaderParameter> (VC8
// layout: allocator pad, first, last, end), so sizeof 0x10. The constructor
// 0x0045A3B0 zeroes first/last/end itself and calls resize 0x0045A2D0 only
// for a count above 0: not std::vector's own sized constructor.
// No virtual functions.
#include "Renderer/ShaderParameter.h"
#include <vector>

namespace Renderer
{
class ShaderParameterList : public std::vector<ShaderParameter>
{
  public:
    ShaderParameterList()
    {
    }
    ~ShaderParameterList();                           // 0x00459E70
    explicit ShaderParameterList(unsigned int count); // 0x0045A3B0, ret 4: resizes to count when it is not 0

    void Clear(bool releaseMemory); // 0x0045A410, ret 4: true erases everything
                                    // and frees the storage, false resizes to 0
};
} // namespace Renderer
