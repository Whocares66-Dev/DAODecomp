#pragma once
#include "ECBase/ECDynArray.h"
namespace D3DDriver
{
// Constant-table member descriptor; PackData proves a 0x1C-byte stride.
struct ShaderMember
{
    int packing;
    unsigned registerIndex, registerCount;
    unsigned rows, columns, elements;
    unsigned bytes;
};
} // namespace D3DDriver

namespace ECBase
{
template <> inline void ECDynArrayResizeDefault(std::vector<D3DDriver::ShaderMember> &v, unsigned int n)
{
    static_cast<ECDynArray<D3DDriver::ShaderMember> &>(v).Resize(n);
}
} // namespace ECBase
