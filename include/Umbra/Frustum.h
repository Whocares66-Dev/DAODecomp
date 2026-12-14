#pragma once
// sizeof 0x1C; 0 virtual slots of its own, 0 overrides.
#include <stddef.h>

namespace Umbra
{
struct Frustum
{
    Frustum() throw(); // 0x00A1C690 (imported)
    float left;        // +0x0
    float right;       // +0x4
    float top;         // +0x8
    float bottom;      // +0xC
    float nearPlane;   // +0x10
    float farPlane;    // +0x14
    int ortho;         // +0x18
};
} // namespace Umbra
