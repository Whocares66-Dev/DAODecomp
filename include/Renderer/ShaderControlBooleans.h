#pragma once

namespace Renderer
{
class ShaderControlBooleans
{
  public:
    void GetData(void **outData, unsigned int *outSize);
    void SetBoolean(unsigned int index, bool asFloat, bool value);
    char pad_0000[0x14];    // +0x0 unproven
    unsigned int values[6]; // +0x14
};
} // namespace Renderer
