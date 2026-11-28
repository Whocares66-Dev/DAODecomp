#pragma once

#if defined(NX_PHYSICS_NXPHYSICS)
// NxPhysics.h needs the SDK declaration, including the SDK's inline methods.
#include <../../Foundation/include/NxMat34.h>
#elif !defined(NX_FOUNDATION_NxMat34T)
#include <string.h>

class NxMat34
{
  public:
    NxMat34 &operator=(const NxMat34 &src);
    float m[9]; // +0x0 used, 1 files [thin]; also: NxMatrix33 M (used, 1 files),
                // ? m (used, 2 files), ? d (used, 2 files)
    float t[3]; // +0x24 used, 2 files
};
#endif
