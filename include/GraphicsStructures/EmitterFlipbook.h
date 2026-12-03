#pragma once

namespace GraphicsStructures
{
class EmitterFlipbook
{
  public:
    EmitterFlipbook();
    unsigned char flag0;   // +0x0 own, 1 files
    unsigned char flag1;   // +0x1 own, 1 files
    unsigned char flag2;   // +0x2 own, 1 files
    unsigned char flag3;   // +0x3 own, 1 files
    float framesPerSecond; // +0x4 own, 1 files
    unsigned char flag8;   // +0x8 own, 1 files
};
} // namespace GraphicsStructures
