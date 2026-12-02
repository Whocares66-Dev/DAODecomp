// The original translation unit of the object 0x0086F4B0..0x0086FE10 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "D3DDriver/D3DDeviceStateCache.h"

// From
// src/Rendering/0x0086F4B0_D3DDriver_D3DDeviceStateCache_DrawPrimitiveUP.cpp

#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DStateCache.h"

void __cdecl _invalid_parameter_noinfo();

#include <stddef.h>

namespace
{
typedef D3DDriver::D3DStateCache StdLayoutClass0;

typedef char StdOffset0_unk0[offsetof(StdLayoutClass0, device) == 0x0 ? 1 : -1];

typedef char StdOffset0_first[offsetof(StdLayoutClass0, first) == 0x4 ? 1 : -1];

typedef char StdOffset0_second[offsetof(StdLayoutClass0, second) == 0x30DC ? 1 : -1];

typedef char StdOffset0_stateChanges[offsetof(StdLayoutClass0, stateChanges) == 0x61B4 ? 1 : -1];

typedef char StdOffset0_stamps[offsetof(StdLayoutClass0, stamps) == 0x61C4 ? 1 : -1];

typedef char StdOffset0_counter719c[offsetof(StdLayoutClass0, counter719c) == 0x719C ? 1 : -1];

typedef char StdOffset0_pad_71A0[offsetof(StdLayoutClass0, pad_71A0) == 0x71A0 ? 1 : -1];

typedef char StdOffset0_textureStageCount[offsetof(StdLayoutClass0, textureStageCount) == 0x71A4 ? 1 : -1];

typedef char StdOffset0_samplerCount[offsetof(StdLayoutClass0, samplerCount) == 0x71A8 ? 1 : -1];

typedef char StdOffset0_streamCount[offsetof(StdLayoutClass0, streamCount) == 0x71AC ? 1 : -1];

} // namespace

// FUNCTION: 0x0086F4B0
void D3DDriver::D3DDeviceStateCache::DrawPrimitiveUP(unsigned int primitiveType, unsigned int primitiveCount,
                                                     void *vertexData, unsigned int stride)
{
    this->Flush(0);
    device->DrawPrimitiveUP((D3DPRIMITIVETYPE)primitiveType, primitiveCount, vertexData, stride);
}

// FUNCTION: 0x0086F4E0
void D3DDriver::D3DDeviceStateCache::DrawIndexedPrimitiveUP(unsigned int primitiveType, unsigned int minVertexIndex,
                                                            unsigned int numVertices, unsigned int primitiveCount,
                                                            void *indexData, unsigned int indexFormat, void *vertexData,
                                                            unsigned int stride)
{
    this->Flush(0);
    device->DrawIndexedPrimitiveUP((D3DPRIMITIVETYPE)primitiveType, minVertexIndex, numVertices, primitiveCount,
                                   indexData, (D3DFORMAT)indexFormat, vertexData, stride);
    this->SetStreamSource(0, first.slots[0].vertexBuffer, first.slots[0].offset, first.slots[0].stride, true);
}

// From src/Rendering/0x0086F550_D3DDriver_D3DStateCache_Reset.cpp
// FUNCTION: 0x0086F550
void D3DDriver::D3DStateCache::Reset(void *param)
{
    float zero = 0.0f, one = 1.0f, sixtyfour = 64.0f;
    SetVertexShader(0, true);
    SetPixelShader(0, true);
    SetRenderState(7, 1, true);
    SetRenderState(8, 3, true);
    SetRenderState(9, 2, true);
    SetRenderState(0xe, 1, true);
    SetRenderState(0xf, 0, true);
    SetRenderState(0x10, 1, true);
    SetRenderState(0x13, 2, true);
    SetRenderState(0x14, 1, true);
    SetRenderState(0x16, 3, true);
    SetRenderState(0x17, 4, true);
    SetRenderState(0x18, 0, true);
    SetRenderState(0x19, 8, true);
    SetRenderState(0x1a, 0, true);
    SetRenderState(0x1b, 0, true);
    SetRenderState(0x1c, 0, true);
    SetRenderState(0x1d, 0, true);
    SetRenderState(0x22, 0, true);
    SetRenderState(0x23, 0, true);
    SetRenderState(0x24, *(int *)&zero, true);
    SetRenderState(0x25, *(int *)&one, true);
    SetRenderState(0x26, *(int *)&zero, true);
    SetRenderState(0x30, 0, true);
    SetRenderState(0x34, 0, true);
    SetRenderState(0x35, 1, true);
    SetRenderState(0x36, 1, true);
    SetRenderState(0x37, 1, true);
    SetRenderState(0x38, 8, true);
    SetRenderState(0x39, 0, true);
    SetRenderState(0x3a, -1, true);
    SetRenderState(0x3b, -1, true);
    SetRenderState(0x3c, -1, true);
    SetRenderState(0x80, 0, true);
    SetRenderState(0x81, 0, true);
    SetRenderState(0x82, 0, true);
    SetRenderState(0x83, 0, true);
    SetRenderState(0x84, 0, true);
    SetRenderState(0x85, 0, true);
    SetRenderState(0x86, 0, true);
    SetRenderState(0x87, 0, true);
    SetRenderState(0x88, 1, true);
    SetRenderState(0x89, 1, true);
    SetRenderState(0x8b, 0, true);
    SetRenderState(0x8c, 0, true);
    SetRenderState(0x8d, 1, true);
    SetRenderState(0x8e, 1, true);
    SetRenderState(0x8f, 0, true);
    SetRenderState(0x91, 1, true);
    SetRenderState(0x92, 2, true);
    SetRenderState(0x93, 0, true);
    SetRenderState(0x94, 0, true);
    SetRenderState(0x97, 0, true);
    SetRenderState(0x98, 0, true);
    SetRenderState(0x9a, *(int *)&sixtyfour, true);
    SetRenderState(0x9b, *(int *)&one, true);
    SetRenderState(0x9c, 0, true);
    SetRenderState(0x9d, 0, true);
    SetRenderState(0x9e, *(int *)&zero, true);
    SetRenderState(0x9f, *(int *)&zero, true);
    SetRenderState(0xa0, *(int *)&zero, true);
    SetRenderState(0xa1, 1, true);
    SetRenderState(0xa2, -1, true);
    SetRenderState(0xa3, 0, true);
    SetRenderState(0xa5, 0, true);
    SetRenderState(0xa6, *(int *)&sixtyfour, true);
    SetRenderState(0xa7, 0, true);
    SetRenderState(0xa8, 0xf, true);
    SetRenderState(0xaa, *(int *)&zero, true);
    SetRenderState(0xab, 1, true);
    SetRenderState(0xac, 3, true);
    SetRenderState(0xad, 1, true);
    SetRenderState(0xae, 0, true);
    SetRenderState(0xaf, 0, true);
    SetRenderState(0xb0, 0, true);
    SetRenderState(0xb2, *(int *)&one, true);
    SetRenderState(0xb3, *(int *)&one, true);
    SetRenderState(0xb4, *(int *)&zero, true);
    SetRenderState(0xb5, *(int *)&zero, true);
    SetRenderState(0xb6, *(int *)&one, true);
    SetRenderState(0xb7, *(int *)&zero, true);
    SetRenderState(0xb8, 0, true);
    SetRenderState(0xb9, 0, true);
    SetRenderState(0xba, 1, true);
    SetRenderState(0xbb, 1, true);
    SetRenderState(0xbc, 1, true);
    SetRenderState(0xbd, 8, true);
    SetRenderState(0xbe, 0xf, true);
    SetRenderState(0xbf, 0xf, true);
    SetRenderState(0xc0, 0xf, true);
    SetRenderState(0xc1, -1, true);
    SetRenderState(0xc2, 0, true);
    SetRenderState(0xc3, 0, true);
    SetRenderState(0xc6, 0, true);
    SetRenderState(199, 0, true);
    SetRenderState(200, 0, true);
    SetRenderState(0xc9, 0, true);
    SetRenderState(0xca, 0, true);
    SetRenderState(0xcb, 0, true);
    SetRenderState(0xcc, 0, true);
    SetRenderState(0xcd, 0, true);
    SetRenderState(0xce, 0, true);
    SetRenderState(0xcf, 2, true);
    SetRenderState(0xd0, 1, true);
    SetRenderState(0xd1, 1, true);
    unsigned int i;
    for (i = 0; i < samplerCount; ++i)
        SetTexture(i, 0, true);
    for (i = 0; i < textureStageCount; ++i)
    {
        SetTextureStageState(i, 1, 1, true);
        SetTextureStageState(i, 2, 2, true);
        SetTextureStageState(i, 3, 1, true);
        SetTextureStageState(i, 4, 1, true);
        SetTextureStageState(i, 5, 2, true);
        SetTextureStageState(i, 6, 1, true);
        SetTextureStageState(i, 7, *(int *)&zero, true);
        SetTextureStageState(i, 8, *(int *)&zero, true);
        SetTextureStageState(i, 9, *(int *)&zero, true);
        SetTextureStageState(i, 10, *(int *)&zero, true);
        SetTextureStageState(i, 0xb, i, true);
        SetTextureStageState(i, 0x16, *(int *)&zero, true);
        SetTextureStageState(i, 0x17, *(int *)&zero, true);
        SetTextureStageState(i, 0x18, 0, true);
        SetTextureStageState(i, 0x1a, 1, true);
        SetTextureStageState(i, 0x1b, 1, true);
        SetTextureStageState(i, 0x1c, 1, true);
        SetTextureStageState(i, 0x20, 0, true);
    }
    for (i = 0; i < samplerCount; ++i)
    {
        SetSamplerState(i, 1, 1, true);
        SetSamplerState(i, 2, 1, true);
        SetSamplerState(i, 3, 1, true);
        SetSamplerState(i, 4, 0, true);
        SetSamplerState(i, 5, 1, true);
        SetSamplerState(i, 6, 1, true);
        SetSamplerState(i, 7, 0, true);
        SetSamplerState(i, 8, 0, true);
        SetSamplerState(i, 9, 0, true);
        SetSamplerState(i, 10, static_cast<Graphics::GraphicsDriver *>(param)->GetMaxAnisotropy(), true);
        SetSamplerState(i, 11, 0, true);
        SetSamplerState(i, 12, 0, true);
        SetSamplerState(i, 13, 0, true);
    }
    SetVertexDeclaration(0, true);
    for (i = 0; i < streamCount; ++i)
    {
        SetStreamSource(i, 0, 0, 0, true);
        SetStreamSourceFreq(i, 1, true);
    }
    SetIndices(0, true);
    Flush(1);
}
