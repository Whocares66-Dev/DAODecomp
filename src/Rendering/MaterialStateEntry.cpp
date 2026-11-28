#include "Graphics/MaterialStateEntry.h"

// FUNCTION: 0x004FA860
Graphics::MaterialStateEntry::~MaterialStateEntry()
{
}

// FUNCTION: 0x004FA650
Graphics::MaterialStateEntry::MaterialStateEntry(const MaterialStateEntry &src)
    : samplerStage(src.samplerStage), samplerState(src.samplerState), samplerStateValue(src.samplerStateValue),
      useSamplerName(src.useSamplerName), samplerIndex(src.samplerIndex),
      samplerIndicesByShader(src.samplerIndicesByShader), samplerName(src.samplerName)
{
}
