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
    int type;
    union {
        int a;
        int value;
    };
    union {
        int b;
        int state;
        int stage;
        IDirect3DVertexShader9 *ptr;
        IDirect3DPixelShader9 *pixelShader;
    };
    int c;
};
struct StreamSlot
{
    union {
        IDirect3DVertexBuffer9 *vb;
        void *vertexBuffer;
        int a;
    };
    union {
        unsigned int offset;
        int b;
    };
    union {
        unsigned int stride;
        int c;
    };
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
    int rs[210];
    IDirect3DBaseTexture9 *tex[16];
    int tss[528];
    int ss[224];
    IDirect3DVertexDeclaration9 *decl;
    StreamSlot slots[16];
    int freq[16];
    IDirect3DIndexBuffer9 *indices;
    D3DDeviceStateBlock()
    {
        Reset();
    }
    void Reset(); // 0x0086E490
    __forceinline D3DDeviceStateBlock(int)
    {
        int *p = &slots[0].a;
        for (int i = 15; i >= 0; --i)
        {
            p[0] = 0;
            p[1] = 0;
            p[2] = 0;
            p += 3;
        }
        Reset();
    }
};
class D3DStateStamps
{
  public:
    int vs, ps, rs[210], tex[16], tss[528], ss[224], decl, stream[32];
    unsigned int serial;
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
    int counter719c;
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
    void SetRenderState(int state, int value, bool force);
    void SetTexture(int stage, IDirect3DBaseTexture9 *texture, bool force);
    void SetTextureStageState(int stage, int type, int value, bool force);
    void SetSamplerState(int sampler, int type, int value, bool force);
    void SetVertexDeclaration(IDirect3DVertexDeclaration9 *declaration, bool force);
    void SetStreamSource(unsigned int stream, void *vertex_buffer, int offset, int stride, bool force);
    void SetStreamSourceFreq(int stream, int setting, bool force);
    void SetIndices(IDirect3DIndexBuffer9 *index_buffer, bool force);
    void Flush(int unused);
    void UnbindTextures();
    void DrawPrimitive(int primitiveType, unsigned int startVertex, unsigned int primitiveCount);
    void DrawIndexedPrimitive(D3DPRIMITIVETYPE type, INT baseVertexIndex, UINT minVertexIndex, UINT numVertices,
                              UINT startIndex, UINT primCount);
    void Reset(Graphics::GraphicsDriver *);
    __forceinline void ApplyRenderState(IDirect3DDevice9 *dev, int state)
    {
        IDirect3DDevice9_SetRenderState(dev, (D3DRENDERSTATETYPE)state, second.rs[state]);
    }
    __forceinline void ApplyTexture(IDirect3DDevice9 *dev, int stage)
    {
        IDirect3DDevice9_SetTexture(dev, stage, second.tex[stage]);
    }
    __forceinline void ApplyTextureStageState(IDirect3DDevice9 *dev, int stage, int type)
    {
        IDirect3DDevice9_SetTextureStageState(dev, stage, (D3DTEXTURESTAGESTATETYPE)type,
                                              second.tss[stage * 33 + type]);
    }
    __forceinline void ApplySamplerState(IDirect3DDevice9 *dev, int stage, int type)
    {
        IDirect3DDevice9_SetSamplerState(dev, stage, (D3DSAMPLERSTATETYPE)type, second.ss[stage * 14 + type]);
    }
    __forceinline void ApplyStreamSource(IDirect3DDevice9 *dev, int stream)
    {
        StreamSlot &slot = second.slots[stream];
        IDirect3DDevice9_SetStreamSource(dev, stream, slot.vb, slot.offset, slot.stride);
    }
    __forceinline void ApplyStreamSourceFreq(IDirect3DDevice9 *dev, int stream)
    {
        IDirect3DDevice9_SetStreamSourceFreq(dev, stream, second.freq[stream]);
    }
    __forceinline int GetTextureStage(int stage, int type)
    {
        return second.tss[stage * 33 + type];
    }
    __forceinline void SetTextureStageShadow(int stage, int type, int value)
    {
        first.tss[stage * 33 + type] = value;
    }
    __forceinline const StreamSlot &GetStream(int stream)
    {
        return second.slots[stream];
    }
    __forceinline void SetStreamShadow(int stream, const StreamSlot &slot)
    {
        first.slots[stream] = slot;
    }
};
} // namespace D3DDriver
