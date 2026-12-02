// The original translation unit of the object 0x004FA270..0x004FA3D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Graphics/MaterialState.h"
#include "Graphics/MaterialVertexShader.h"
#include "Graphics/MaterialStateManager.h"
#include "Graphics/GraphicsDriver.h"
#include "G2DA.h"
#include <vector>

template <> void std::vector<Graphics::DeviceStatePair>::push_back(const Graphics::DeviceStatePair &value);

#include "Graphics/MaterialStateEntry.h"

// FUNCTION: 0x004FA270
Graphics::DeviceStatePair *Graphics::MaterialState::FindDeviceState(int state)
{
    unsigned count = deviceStates.InlineSize();
    DeviceStatePair *base = deviceStates.Begin();
    for (unsigned int i = 0; i < count; ++i)
    {
        if (base[i].first == state)
        {
            return base + i;
        }
    }
    return 0;
}

#include "D3DDriver/D3DGraphicsDriverManager.h"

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

ECBase::ECString *Graphics::MaterialState::GetName()
{
    return &name;
}
