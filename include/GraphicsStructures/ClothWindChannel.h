#pragma once

#include <math.h>

namespace GraphicsStructures
{
class ClothWindChannel
{
  public:
    ClothWindChannel();
    void Advance(float dt, float response, float limit);
    void Reset(float value);
    float target;   // +0x0
    float value;    // +0x4
    float lastStep; // +0x8
    float lastDt;   // +0xC
};
} // namespace GraphicsStructures
