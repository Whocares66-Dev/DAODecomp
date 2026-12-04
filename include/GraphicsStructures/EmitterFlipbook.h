#pragma once

namespace GraphicsStructures
{
class EmitterFlipbook
{
  public:
    EmitterFlipbook();
    unsigned char flag0;   // +0x0
    unsigned char flag1;   // +0x1
    unsigned char flag2;   // +0x2
    unsigned char flag3;   // +0x3
    float framesPerSecond; // +0x4
    unsigned char flag8;   // +0x8
};
} // namespace GraphicsStructures
