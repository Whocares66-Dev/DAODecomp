#include "PCH/CorePCH.h"
#include <string.h>
#include "ECBase/ECDynArray.h"
#include "TexManager/TexturePool.h"
#include "D3DDriver/ShaderMember.h"
#include "Eclipse/GroupedInputMappings.h"

// Bucket B (/Z7) ECDynArray constructors (0x00872870..0x008940D0).

using namespace ECBase;

// the same body, folded (TexturePool 0x00849xxx, Bucket B)
template ECDynArray<TexManager::PoolEntry>::ECDynArray(unsigned int);

namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<D3DDriver::ShaderMember> &v, unsigned int n)
{
    v.resize(n);
}

} // namespace ECBase
template ECDynArray<D3DDriver::ShaderMember>::ECDynArray(unsigned int);

// 0x008940D0 (Bucket B: unfolds from Bucket A 0x0079DEA0 ECDynArray<KeptEffect>)
template ECDynArray<Eclipse::GroupedInputMappings::Mapping>::ECDynArray(unsigned int);

// FUNCTION: 0x00872870 ECBase::ECDynArray<D3DDriver::ShaderMember>::ECDynArray
template __declspec(noinline) void std::vector<D3DDriver::ShaderMember>::resize(size_type);
