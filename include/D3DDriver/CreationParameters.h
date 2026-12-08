#pragma once
#include <d3d9.h>

namespace D3DDriver
{
// 0x48 bytes: what ResetDevice creates the device from; the driver keeps a copy of it
// (D3DGraphicsDriver +0x12C, allocated in the constructor 0x0086BA80 and by
// SetDisplaySettings 0x00869B90).
struct CreationParameters
{
    unsigned int adapter;
    D3DDEVTYPE type;
    D3DFORMAT adapterFormat;
    DWORD behavior;
    D3DPRESENT_PARAMETERS pp;
};
} // namespace D3DDriver
