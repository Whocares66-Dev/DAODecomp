#pragma once
#include "Math/VectorUA4f.h"

#include <new>

class VisualEffectParams
{
  public:
    // Placement fills row and owner before submitting the request.
    VisualEffectParams() : scale(1.0f), tint(0)
    {
    }
    VisualEffectParams(int effectRow, int ownerId) : row(effectRow), owner(ownerId), scale(1.0f), tint(0)
    {
    }
    ~VisualEffectParams(); // 0x007E9840

    void SetTint(const Math::VectorUA4f *rgba); // 0x007E9B50
    int row;                                    // +0x0: the vfx_base row
    int owner;                                  // +0x4
    float scale;                                // +0x8
    Math::VectorUA4f *tint;                     // +0xC
};
