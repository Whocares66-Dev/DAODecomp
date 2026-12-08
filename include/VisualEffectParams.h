#pragma once
#include "Math/VectorUA4f.h"

#include <new>

class VisualEffectParams
{
  public:
    void ReleaseTint(); // 0x007E9840: frees the tint buffer.
    void SetTint(void *rgba);
    int row;                // +0x0: the vfx_base row
    int owner;              // +0x4
    float scale;            // +0x8
    Math::VectorUA4f *tint; // +0xC
};

// Parameters for one visual effect request: released on scope exit.
class ScopedVisualEffectParams : public VisualEffectParams
{
  public:
    ScopedVisualEffectParams()
    {
        row = 0;
        owner = -1;
        scale = 1.0f;
        tint = 0;
    }
    ~ScopedVisualEffectParams()
    {
        ReleaseTint();
    }
};
