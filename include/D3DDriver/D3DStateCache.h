#pragma once
#include <windows.h>
#include <d3d9.h>
#include "ECBase/ECDynArray.h"
namespace Graphics { class GraphicsDriver; }
struct IDirect3DVertexShader9;
struct IDirect3DPixelShader9;
namespace D3DDriver
{
struct D3DStateChange
{
    D3DStateChange()
    {
    }
    enum Type
    {
        VertexShader = 0,
        PixelShader = 4,
        RenderState = 8,
        Texture = 9,
        TextureStage = 10,
        Sampler = 11,
        VertexDeclaration = 12,
        StreamSource = 13,
        StreamFrequency = 14,
        Indices = 15,
    };
    Type type;
    int stamp;
    union {
        int index;
        D3DRENDERSTATETYPE renderState;
        IDirect3DVertexShader9 *vertexShader;
        IDirect3DPixelShader9 *pixelShader;
    };
    union {
        D3DTEXTURESTAGESTATETYPE textureStageType;
        D3DSAMPLERSTATETYPE samplerType;
    };
};
struct StreamSlot
{
    IDirect3DVertexBuffer9 *vertexBuffer;
    unsigned int offset;
    unsigned int stride;
};
} // namespace D3DDriver

namespace D3DDriver
{
class D3DDeviceStateBlock
{
  public:
    IDirect3DVertexShader9 *shader;
    BOOL vertexBool[16];
    float vertexFloat[256][4];
    int vertexInt[16][4];
    IDirect3DPixelShader9 *pixel;
    BOOL pixelBool[16];
    float pixelFloat[224][4];
    int pixelInt[16][4];
    int rs[D3DRS_BLENDOPALPHA + 1];
    IDirect3DBaseTexture9 *tex[16];
    int tss[16][D3DTSS_CONSTANT + 1];
    int ss[16][D3DSAMP_DMAPOFFSET + 1];
    IDirect3DVertexDeclaration9 *decl;
    StreamSlot slots[16];
    int freq[16];
    IDirect3DIndexBuffer9 *indices;
    D3DDeviceStateBlock()
    {
        StreamSlot *slot = slots;
        for (int i = 15; i >= 0; --i)
        {
            slot->vertexBuffer = 0;
            slot->offset = 0;
            slot->stride = 0;
            ++slot;
        }
        Reset();
    }
    void Reset(); // 0x0086E490
};
class D3DStateStamps
{
  public:
    int vs, ps;
    int rs[D3DRS_BLENDOPALPHA + 1];     // +0x008
    int tex[16];                        // +0x350
    int tss[16][D3DTSS_CONSTANT + 1];   // +0x390
    int ss[16][D3DSAMP_DMAPOFFSET + 1]; // +0xBD0
    int decl;                           // +0xF50
    int stream[16];                     // +0xF54
    int freq[16];                       // +0xF94
    unsigned int serial;                // +0xFD4
    D3DStateStamps()
    {
        Reset();
    }
    void Reset(); // 0x0086E580
};
class D3DStateCache
{
  public:
    IDirect3DDevice9 *device;
    D3DDeviceStateBlock first, second;
    ECBase::ECDynArray<D3DStateChange> stateChanges;
    D3DStateStamps stamps;
    int changeCounter; // +0x719C
    char pad_71A0[4];
    unsigned int textureStageCount, samplerCount, streamCount;
    ~D3DStateCache();
    void SetDevice(IDirect3DDevice9 *dev, const D3DCAPS9 *caps);
    void SetVertexShaderConstantB(unsigned int start_register, const void *data, unsigned int count, int unused);
    void SetVertexShaderConstantF(unsigned int start_register, const void *data, unsigned int count, int unused);
    void SetVertexShaderConstantI(unsigned int start_register, const void *data, unsigned int count, int unused);
    void SetPixelShaderConstantF(unsigned int start_register, const void *data, unsigned int count, int unused);
    void SetPixelShaderConstantI(unsigned int start_register, const void *data, unsigned int count, int unused);
    D3DStateCache();
    void SetVertexShader(IDirect3DVertexShader9 *vertex_shader, bool force);
    void SetPixelShader(IDirect3DPixelShader9 *pixel_shader, bool force);
    void SetRenderState(D3DRENDERSTATETYPE state, int value, bool force);
    void SetTexture(int stage, IDirect3DBaseTexture9 *texture, bool force);
    void SetTextureStageState(int stage, D3DTEXTURESTAGESTATETYPE type, int value, bool force);
    void SetSamplerState(int sampler, D3DSAMPLERSTATETYPE type, int value, bool force);
    void SetVertexDeclaration(IDirect3DVertexDeclaration9 *declaration, bool force);
    void SetStreamSource(unsigned int stream, IDirect3DVertexBuffer9 *vertexBuffer, unsigned int offset,
                         unsigned int stride, bool force);
    void SetStreamSourceFreq(int stream, int setting, bool force);
    void SetIndices(IDirect3DIndexBuffer9 *index_buffer, bool force);
    void Flush(int unused);
    void UnbindTextures();
    void DrawPrimitive(D3DPRIMITIVETYPE primitiveType, unsigned int startVertex, unsigned int primitiveCount);
    void DrawIndexedPrimitive(D3DPRIMITIVETYPE type, INT baseVertexIndex, UINT minVertexIndex, UINT numVertices,
                              UINT startIndex, UINT primCount);
    void Reset(Graphics::GraphicsDriver *);
    void ApplyRenderState(IDirect3DDevice9 *dev, D3DRENDERSTATETYPE state)
    {
        IDirect3DDevice9_SetRenderState(dev, state, second.rs[state]);
    }
    void ApplyTexture(IDirect3DDevice9 *dev, int stage)
    {
        IDirect3DDevice9_SetTexture(dev, stage, second.tex[stage]);
    }
    void ApplyTextureStageState(IDirect3DDevice9 *dev, int stage, D3DTEXTURESTAGESTATETYPE type)
    {
        IDirect3DDevice9_SetTextureStageState(dev, stage, type, second.tss[stage][type]);
    }
    void ApplySamplerState(IDirect3DDevice9 *dev, int stage, D3DSAMPLERSTATETYPE type)
    {
        IDirect3DDevice9_SetSamplerState(dev, stage, type, second.ss[stage][type]);
    }
    void ApplyStreamSource(IDirect3DDevice9 *dev, int stream)
    {
        StreamSlot &slot = second.slots[stream];
        IDirect3DDevice9_SetStreamSource(dev, stream, slot.vertexBuffer, slot.offset, slot.stride);
    }
    void ApplyStreamSourceFreq(IDirect3DDevice9 *dev, int stream)
    {
        IDirect3DDevice9_SetStreamSourceFreq(dev, stream, second.freq[stream]);
    }
    int GetTextureStage(int stage, D3DTEXTURESTAGESTATETYPE type)
    {
        return second.tss[stage][type];
    }
    void SetTextureStageShadow(int stage, D3DTEXTURESTAGESTATETYPE type, int value)
    {
        first.tss[stage][type] = value;
    }
    const StreamSlot &GetStream(int stream)
    {
        return second.slots[stream];
    }
    void SetStreamShadow(int stream, const StreamSlot &slot)
    {
        first.slots[stream] = slot;
    }
};
} // namespace D3DDriver
