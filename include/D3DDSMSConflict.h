#pragma once
#include <d3d9.h>
#include <stddef.h>

// A depth-stencil format and a multisample type that cannot be used together
// (CD3DEnumeration::BuildDSMSConflictList).
struct D3DDSMSConflict
{
    D3DFORMAT DSFormat;         // +0x0
    D3DMULTISAMPLE_TYPE MSType; // +0x4
    ~D3DDSMSConflict()
    {
    }
};
typedef char D3DDSMSConflict_size[sizeof(D3DDSMSConflict) == 0x8 ? 1 : -1];
