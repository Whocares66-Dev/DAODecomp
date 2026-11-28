#include "Graphics/MaterialStateEntry.h"

template <>
ECBase::PoolCharString &ECBase::PoolCharString::assign(const ECBase::PoolCharString &other,
                                                       ECBase::PoolCharString::size_type offset,
                                                       ECBase::PoolCharString::size_type count);

static __forceinline Graphics::MaterialStateMap &AssignSamplerIndices(Graphics::MaterialStateMap &dest,
                                                                      const Graphics::MaterialStateMap &source)
{
    if (&dest != &source)
    {
        dest.values = source.values;
        dest.unkC = source.unkC;
        dest.unk10 = source.unk10;
    }
    return dest;
}

// FUNCTION: 0x004FA350
Graphics::MaterialStateEntry &Graphics::MaterialStateEntry::operator=(const MaterialStateEntry &other)
{
    samplerStage = other.samplerStage;
    samplerState = other.samplerState;
    samplerStateValue = other.samplerStateValue;
    useSamplerName = other.useSamplerName;
    samplerIndex = other.samplerIndex;
    AssignSamplerIndices(samplerIndicesByShader, other.samplerIndicesByShader);
    samplerName = other.samplerName;
    return *this;
}
