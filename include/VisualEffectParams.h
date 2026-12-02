#pragma once
#include "Math/VectorUA4f.h"

#include <new>

class VisualEffectParams
{
  public:
    void ReleaseTint(); // 0x007E9840: frees the tint buffer.
    void SetTint(void *rgba);
    int f0;                 // +0x0 used, 1 files [thin]; also: int row (used, 1 files), ? row
                            // (used, 2 files)
    int owner;              // +0x4 used, 2 files; also: int f1 (used, 1 files), ObjectId owner
                            // (structs.csv, 1 files)
    float scale;            // +0x8 used, 3 files; also: float f2 (used, 1 files)
    Math::VectorUA4f *tint; // +0xC own, 1 files; also: void* tint (used, 2
                            // files), int f3 (used, 1 files)
};
