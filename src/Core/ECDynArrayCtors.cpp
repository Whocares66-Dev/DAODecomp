#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "D3DDriver/ShaderMember.h"

// Bucket B (/Z7) ECDynArray constructor (0x00872870).

using namespace ECBase;

namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<D3DDriver::ShaderMember> &v, unsigned int n)
{
    v.resize(n);
}

} // namespace ECBase
template ECDynArray<D3DDriver::ShaderMember>::ECDynArray(unsigned int);

// FUNCTION: 0x00872870 ECBase::ECDynArray<D3DDriver::ShaderMember>::ECDynArray
template __declspec(noinline) void std::vector<D3DDriver::ShaderMember>::resize(size_type);
