#pragma once

namespace GraphicsStructures
{
class EmitterFlipbook
{
  public:
    EmitterFlipbook();
    unsigned char type;             // +0x0
    unsigned char rows;             // +0x1
    unsigned char columns;          // +0x2
    unsigned char randomStartFrame; // +0x3
    float framesPerSecond;          // +0x4
    unsigned char holdLastFrame;    // +0x8
};
} // namespace GraphicsStructures
