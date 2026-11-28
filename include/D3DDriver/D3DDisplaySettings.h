#pragma once
#include <d3d9.h>

namespace D3DDriver
{
// The 0x48-byte display parameter block the D3D driver keeps a copy of
// (D3DGraphicsDriver +0x12C, allocated in the constructor 0x0086BA80 and by
// SetDisplaySettings 0x00869B90).
class D3DDisplaySettings
{
  public:
    void SetFlags(unsigned char r, unsigned char g, unsigned char b, unsigned char a);
    unsigned int adapterOrdinal; // +0x00
    D3DDEVTYPE deviceType;       // +0x04
    HWND deviceWindow;           // +0x08
    DWORD behaviorFlags;         // +0x0C
    int width;                   // +0x10
    int height;                  // +0x14
    char pad_0018[0x18];         // +0x18 unproven
    int windowed;                // +0x30 (ToggleFullscreen flips it)
    char pad_0034[0x5];          // +0x34 unproven
    unsigned char flag39;        // +0x39 own, 1 files
    unsigned char flag3A;        // +0x3A own, 1 files
    unsigned char flag3B;        // +0x3B own, 1 files
    unsigned char flag3C;        // +0x3C own, 1 files
    char pad_003D[0xB];          // +0x3D to the end (0x48)
};
} // namespace D3DDriver
