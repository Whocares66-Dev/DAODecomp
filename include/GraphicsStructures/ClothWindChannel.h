#pragma once

#include <math.h>

namespace GraphicsStructures
{
class ClothWindChannel
{
  public:
    void Advance(float dt, float response, float limit);
    void Reset(float value);
    float target;   // +0x0 own, 4 files
    float value;    // +0x4 own, 3 files
    float lastStep; // +0x8 own, 3 files
    float lastDt;   // +0xC own, 3 files
};
} // namespace GraphicsStructures
