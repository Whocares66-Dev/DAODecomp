#include "ECBase/ECDynArray.h"
#include <d3d9.h>
#include "D3DDriver/D3DVertexStreamDriver.h"  // verified class header (tools/adopt.py)

extern "C" void __cdecl _invalid_parameter_noinfo();


#include "D3DDriver/D3DBatch.h"


__forceinline IDirect3DVertexBuffer9* GetNativeVertexBuffer(D3DDriver::D3DVertexStreamDriver* stream)
{
    typedef IDirect3DVertexBuffer9* (__thiscall *Getter)(D3DDriver::D3DVertexStreamDriver*);
    return reinterpret_cast<Getter>((*reinterpret_cast<void***>(stream))[7])(stream);
}

// FUNCTION: 0x008709B0
IDirect3DVertexBuffer9* D3DDriver::D3DBatch::GetVertexStreamBuffer(unsigned index)
{
    return GetNativeVertexBuffer((*vertexStreams.GetOrDefault(index)));
}
