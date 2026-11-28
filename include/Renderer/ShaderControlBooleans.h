#pragma once

namespace Renderer
{
class ShaderControlBooleans
{
  public:
    void GetData(void **outData, unsigned int *outSize);
    void SetBoolean(unsigned int index, bool asFloat, bool value);
    char pad_0000[0x14];    // +0x0 unproven
    unsigned int values[6]; // +0x14 own, 2 files; also: uint32_t[6] values
                            // (structs.csv, 1 files)
};
} // namespace Renderer
