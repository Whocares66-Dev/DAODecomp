#pragma once
namespace TexManager
{
class TextureShape
{
  public:
    bool operator<(const TextureShape &other) const; // 0x00847870

    int width;  // +0x0
    int height; // +0x4
    int levels; // +0x8
    int format; // +0xC
    int pool;   // +0x10
};
} // namespace TexManager
