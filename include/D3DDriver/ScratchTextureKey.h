#pragma once
#include <d3d9.h>

namespace D3DDriver
{
class ScratchTextureKey
{
  public:
    bool operator<(const ScratchTextureKey &o) const;
    int width;  // +0x0
    int height; // +0x4
    D3DFORMAT format; // +0x8
};
} // namespace D3DDriver
