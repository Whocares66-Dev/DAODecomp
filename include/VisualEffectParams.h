#pragma once
#include "Math/VectorUA4f.h"

#include <new>

class VisualEffectParams
{
  public:
    void ReleaseTint(); // 0x007E9840: frees the tint buffer.
    void SetTint(void *rgba);
    int f0;                 // +0x0
    int owner;              // +0x4
    float scale;            // +0x8
    Math::VectorUA4f *tint; // +0xC
};
