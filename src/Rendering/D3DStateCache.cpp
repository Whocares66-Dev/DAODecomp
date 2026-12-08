#include "PCH/GraphicsPCH.h"
#include "D3DDriver/D3DDeviceStateCache.h"
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DStateCache.h"
#include <stddef.h>
struct IDirect3DPixelShader9;
struct IDirect3DVertexShader9;
struct IDirect3DBaseTexture9;
struct IDirect3DVertexDeclaration9;
struct IDirect3DIndexBuffer9;

void __cdecl _invalid_parameter_noinfo();

static inline D3DDriver::D3DStateChange DefaultStateChange(const D3DDriver::D3DStateChange &value)
{
    return value;
}

// FUNCTION: 0x00AD3C10 `dynamic initializer for 'ECBase::ECDynArray<D3DDriver::D3DStateChange>::s_default''
template <>
D3DDriver::D3DStateChange ECBase::ECDynArray<D3DDriver::D3DStateChange>::s_default =
    DefaultStateChange(D3DDriver::D3DStateChange());

// This element type's copy of the folded body at 0x0087EA20.
template <> void ECBase::ECDynArray<D3DDriver::D3DStateChange>::ReserveIfAboveSize(unsigned int n)
{
    if (n > this->InlineSize())
    {
        this->reserve(n);
    }
}

// FUNCTION: 0x0086E490
void D3DDriver::D3DDeviceStateBlock::Reset()
{
    shader = 0;
    memset(vertexBool, 0, sizeof(vertexBool));
    memset(vertexFloat, 0, sizeof(vertexFloat));
    memset(vertexInt, 0, sizeof(vertexInt));
    pixel = 0;
    memset(pixelBool, 0, sizeof(pixelBool));
    memset(pixelFloat, 0, sizeof(pixelFloat));
    memset(pixelInt, 0, sizeof(pixelInt));
    memset(rs, 0, sizeof(rs));
    memset(tex, 0, sizeof(tex));
    memset(tss, 0, sizeof(tss));
    memset(ss, 0, sizeof(ss));
    decl = 0;
    memset(freq, 0, sizeof(freq));
    indices = 0;
}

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
// FUNCTION: 0x0086E580
void D3DDriver::D3DStateStamps::Reset()
{
    vs = 0;
    ps = 0;
    memset(rs, 0, sizeof(rs));
    memset(tex, 0, sizeof(tex));
    memset(tss, 0, sizeof(tss));
    memset(ss, 0, sizeof(ss));
    decl = 0;
    memset(stream, 0, sizeof(stream) / 2);
    memset(stream + 16, 0, sizeof(stream) / 2);
    serial = 0;
}

// From src/Rendering/0x0086E610_D3DDriver_D3DStateCache_SetDevice.cpp
// FUNCTION: 0x0086E610
void D3DDriver::D3DStateCache::SetDevice(IDirect3DDevice9 *dev, const D3DCAPS9 *caps)
{
    device = dev;
    textureStageCount = 8;
    int s = (D3DSHADER_VERSION_MAJOR(caps->PixelShaderVersion) < 2) ? 4 : 16;
    if (s >= 0x10)
    {
        s = 0x10;
    }
    samplerCount = s;
    unsigned int n = caps->MaxStreams;
    if (n >= 0x10)
    {
        n = 0x10;
    }
    streamCount = (int)n;
}

// From
// src/Rendering/0x0086E660_D3DDriver_D3DStateCache_SetVertexShaderConstantB.cpp
// FUNCTION: 0x0086E660
void D3DDriver::D3DStateCache::SetVertexShaderConstantB(unsigned int start_register, const void *data,
                                                        unsigned int count, int unused)
{
    device->SetVertexShaderConstantB(start_register, static_cast<const BOOL *>(data), count);
}

// From
// src/Rendering/0x0086E690_D3DDriver_D3DStateCache_SetVertexShaderConstantF.cpp
// FUNCTION: 0x0086E690
void D3DDriver::D3DStateCache::SetVertexShaderConstantF(unsigned int start_register, const void *data,
                                                        unsigned int count, int unused)
{
    const float *d = (const float *)data;
    unsigned int c = count;
    IDirect3DDevice9 *dev = device;
    dev->SetVertexShaderConstantF(start_register, d, c);
}

// From
// src/Rendering/0x0086E6C0_D3DDriver_D3DStateCache_SetVertexShaderConstantI.cpp
// FUNCTION: 0x0086E6C0
void D3DDriver::D3DStateCache::SetVertexShaderConstantI(unsigned int start_register, const void *data,
                                                        unsigned int count, int unused)
{
    device->SetVertexShaderConstantI(start_register, static_cast<const int *>(data), count);
}

// From
// src/Rendering/0x0086E6F0_D3DDriver_D3DStateCache_SetPixelShaderConstantF.cpp
// FUNCTION: 0x0086E6F0
void D3DDriver::D3DStateCache::SetPixelShaderConstantF(unsigned int start_register, const void *data,
                                                       unsigned int count, int unused)
{
    const float *d = (const float *)data;
    unsigned int c = count;
    IDirect3DDevice9 *dev = device;
    dev->SetPixelShaderConstantF(start_register, d, c);
}

// From
// src/Rendering/0x0086E720_D3DDriver_D3DStateCache_SetPixelShaderConstantI.cpp
// FUNCTION: 0x0086E720
void D3DDriver::D3DStateCache::SetPixelShaderConstantI(unsigned int start_register, const void *data,
                                                       unsigned int count, int unused)
{
    device->SetPixelShaderConstantI(start_register, static_cast<const int *>(data), count);
}

// FUNCTION: 0x0086E8E0 std::vector<D3DDriver::D3DStateChange>::resize
template __declspec(noinline) void std::vector<D3DDriver::D3DStateChange>::resize(size_type);

// From src/Rendering/0x0086E920_D3DDriver_D3DStateCache_D3DStateCache.cpp
// FUNCTION: 0x0086E920
D3DDriver::D3DStateCache::D3DStateCache() : device(0), first(0), second(0), stateChanges(0)
{
    counter719c = 0;
    stateChanges.ReserveIfAboveSize(0x400);
}

// From src/Rendering/0x0086E9E0_D3DDriver_D3DStateCache_SetVertexShader.cpp
// FUNCTION: 0x0086E9E0
void D3DDriver::D3DStateCache::SetVertexShader(IDirect3DVertexShader9 *vertex_shader, bool force)
{
    if (force || second.shader != vertex_shader)
    {
        second.shader = vertex_shader;
        if (!force && first.shader == vertex_shader)
        {
            stamps.vs = 0;
            return;
        }
        counter719c = counter719c + 1;
        ECBase::ECDynArray<D3DStateChange> *sc = &stateChanges;
        int v = counter719c;
        stamps.vs = v;
        int n = sc->size();
        sc->resize(n + 1);
        D3DStateChange *p = &sc->Back();
        p->value = v;
        p->type = 0;
        p->ptr = vertex_shader;
    }
}

// From src/Rendering/0x0086EA70_D3DDriver_D3DStateCache_SetPixelShader.cpp
// FUNCTION: 0x0086EA70
void D3DDriver::D3DStateCache::SetPixelShader(IDirect3DPixelShader9 *pixel_shader, bool force)
{
    if (force || second.pixel != pixel_shader)
    {
        second.pixel = pixel_shader;
        if (!force && first.pixel == pixel_shader)
        {
            stamps.ps = 0;
            return;
        }
        counter719c = counter719c + 1;
        int v = counter719c;
        stamps.ps = v;
        ECBase::ECDynArray<D3DStateChange> *vec = &stateChanges;
        int n = vec->size();
        vec->resize(n + 1);
        D3DStateChange *p = &vec->Back();
        p->a = v;
        p->type = 4;
        p->pixelShader = static_cast<IDirect3DPixelShader9 *>(pixel_shader);
    }
}

// From src/Rendering/0x0086EB00_D3DDriver_D3DStateCache_SetRenderState.cpp
// FUNCTION: 0x0086EB00
void D3DDriver::D3DStateCache::SetRenderState(int state, int value, bool force)
{
    int s = state;
    if (force || second.rs[s] != value)
    {
        second.rs[s] = value;
        if (!force && first.rs[s] == value)
        {
            stamps.rs[s] = 0;
            return;
        }
        counter719c = counter719c + 1;
        int stamp = counter719c;
        stamps.rs[s] = stamp;
        ECBase::ECDynArray<D3DStateChange> *v = &stateChanges;
        int size = v->size();
        v->resize(size + 1);
        D3DStateChange *p = &v->Back();
        p->value = stamp;
        p->type = 8;
        p->state = s;
    }
}

// From src/Rendering/0x0086EB90_D3DDriver_D3DStateCache_SetTexture.cpp
// FUNCTION: 0x0086EB90
void D3DDriver::D3DStateCache::SetTexture(int stage, IDirect3DBaseTexture9 *texture, bool force)
{
    if (force || second.tex[stage] != texture)
    {
        second.tex[stage] = texture;
        if (!force && first.tex[stage] == texture)
        {
            stamps.tex[stage] = 0;
            return;
        }
        counter719c = counter719c + 1;
        unsigned int v = counter719c;
        stamps.tex[stage] = v;
        ECBase::ECDynArray<D3DStateChange> *vec = &stateChanges;
        int n = vec->size();
        vec->resize(n + 1);
        D3DStateChange *p = &vec->Back();
        p->value = v;
        p->type = 9;
        p->stage = stage;
    }
}

// From
// src/Rendering/0x0086EC20_D3DDriver_D3DStateCache_SetTextureStageState.cpp
// FUNCTION: 0x0086EC20
void D3DDriver::D3DStateCache::SetTextureStageState(int stage, int type, int value, bool force)
{
    if (force || second.tss[stage * 0x21 + type] != value)
    {
        int idx = stage * 0x21 + type;
        second.tss[idx] = value;
        if (!force && first.tss[idx] == value)
        {
            stamps.tss[idx] = 0;
            return;
        }
        counter719c = counter719c + 1;
        int n = counter719c;
        stamps.tss[idx] = n;
        int count = stateChanges.size();
        stateChanges.resize(count + 1);
        D3DStateChange *p = &stateChanges.Back();
        p->a = n;
        p->type = 10;
        p->b = stage;
        p->c = type;
    }
}

// From src/Rendering/0x0086ECD0_D3DDriver_D3DStateCache_SetSamplerState.cpp
// FUNCTION: 0x0086ECD0
void D3DDriver::D3DStateCache::SetSamplerState(int sampler, int type, int value, bool force)
{
    if (force || second.ss[type + sampler * 14] != value)
    {
        second.ss[type + sampler * 14] = value;
        if (!force && first.ss[type + sampler * 14] == value)
        {
            stamps.ss[type + sampler * 14] = 0;
            return;
        }
        int stamp = ++counter719c;
        stamps.ss[type + sampler * 14] = stamp;
        ECBase::ECDynArray<D3DStateChange> &changes = stateChanges;
        int n = changes.size();
        changes.resize(n + 1);
        D3DStateChange *e = &changes.Back();
        e->a = stamp;
        e->type = 0xb;
        e->b = sampler;
        e->c = type;
    }
}

// From
// src/Rendering/0x0086ED90_D3DDriver_D3DStateCache_SetVertexDeclaration.cpp
// FUNCTION: 0x0086ED90
void D3DDriver::D3DStateCache::SetVertexDeclaration(IDirect3DVertexDeclaration9 *declaration, bool force)
{
    if (force || second.decl != declaration)
    {
        second.decl = declaration;
        if (!force && first.decl == declaration)
        {
            stamps.decl = 0;
            return;
        }
        counter719c = counter719c + 1;
        ECBase::ECDynArray<D3DStateChange> *v = &stateChanges;
        int id = counter719c;
        stamps.decl = id;
        int n = v->size();
        v->resize(n + 1);
        D3DStateChange *c = &v->Back();
        c->value = id;
        c->type = 0xc;
    }
}

// From src/Rendering/0x0086EE20_D3DDriver_D3DStateCache_SetStreamSource.cpp
// FUNCTION: 0x0086EE20
void D3DDriver::D3DStateCache::SetStreamSource(unsigned int stream, void *vertex_buffer, int offset, int stride,
                                               bool force)
{
    if (stream < streamCount)
    {
        if (!force && second.slots[stream].vertexBuffer == vertex_buffer)
        {
            StreamSlot *c = &second.slots[stream];
            if (c->offset == offset && c->stride == stride)
            {
                return;
            }
        }
        StreamSlot *c = &second.slots[stream];
        c->vertexBuffer = vertex_buffer;
        c->offset = offset;
        c->stride = stride;
        if (!force)
        {
            StreamSlot *pv = &first.slots[stream];
            if (pv->vertexBuffer == vertex_buffer && pv->offset == offset && pv->stride == stride)
            {
                stamps.stream[stream] = 0;
                return;
            }
        }
        counter719c = counter719c + 1;
        int stamp = counter719c;
        stamps.stream[stream] = stamp;
        ECBase::ECDynArray<D3DStateChange> *vec = &stateChanges;
        int n = vec->size();
        vec->resize(n + 1);
        D3DStateChange *p = &vec->Back();
        p->type = 0xd;
        p->a = stamp;
        p->b = stream;
    }
}

// From src/Rendering/0x0086EF10_D3DDriver_D3DStateCache_SetStreamSourceFreq.cpp
// FUNCTION: 0x0086EF10
void D3DDriver::D3DStateCache::SetStreamSourceFreq(int stream, int setting, bool force)
{
    if (force || second.freq[stream] != setting)
    {
        second.freq[stream] = setting;
        if (!force && first.freq[stream] == setting)
        {
            stamps.stream[stream + 16] = 0;
            return;
        }
        counter719c = counter719c + 1;
        int v = counter719c;
        stamps.stream[stream + 16] = v;
        ECBase::ECDynArray<D3DStateChange> *vec = &stateChanges;
        int n = vec->size();
        vec->resize(n + 1);
        D3DStateChange *p = &vec->Back();
        p->a = v;
        p->type = 0xe;
        p->b = stream;
    }
}

// From src/Rendering/0x0086EFA0_D3DDriver_D3DStateCache_SetIndices.cpp
// FUNCTION: 0x0086EFA0
void D3DDriver::D3DStateCache::SetIndices(IDirect3DIndexBuffer9 *index_buffer, bool force)
{
    if (force || second.indices != index_buffer)
    {
        second.indices = index_buffer;
        if (!force && first.indices == index_buffer)
        {
            stamps.serial = 0;
            return;
        }
        counter719c = counter719c + 1;
        unsigned int n = counter719c;
        stamps.serial = n;
        ECBase::ECDynArray<D3DStateChange> &v = stateChanges;
        int count = v.size();
        v.resize(count + 1);
        D3DStateChange *p = &v.Back();
        p->a = n;
        p->type = 0xf;
    }
}

// From src/Rendering/0x0086F030_D3DDriver_D3DStateCache_Flush.cpp
// FUNCTION: 0x0086F030
void D3DDriver::D3DStateCache::Flush(int unused)
{
    D3DStateChange *p = const_cast<D3DStateChange *>(stateChanges.GetData());
    for (;;)
    {
        ECBase::ECDynArray<D3DStateChange> *vec = &stateChanges;
        D3DStateChange *p2 = vec->size() ? &*(vec->end() - 1) + 1 : 0;
        if (p == p2)
        {
            vec->resize(0);
            counter719c = 0;
            return;
        }
        switch (p->type)
        {
        case 0:
            if (p->a == stamps.vs)
            {
                device->SetVertexShader(second.shader);
                first.shader = second.shader;
                p = p + 1;
                continue;
            }
            break;
        case 4:
            if (p->a == stamps.ps)
            {
                device->SetPixelShader(second.pixel);
                first.pixel = second.pixel;
                p = p + 1;
                continue;
            }
            break;
        case 8: {
            int iVar3 = p->b;
            if (p->a == stamps.rs[p->b])
            {
                ApplyRenderState(device, p->b);
                first.rs[p->b] = second.rs[p->b];
                p = p + 1;
                continue;
            }
            break;
        }
        case 9: {
            int iVar3 = p->b;
            if (p->a == stamps.tex[p->b])
            {
                ApplyTexture(device, p->b);
                first.tex[p->b] = second.tex[p->b];
                p = p + 1;
                continue;
            }
            break;
        }
        case 10: {
            if (p->a == stamps.tss[p->b * 0x21 + p->c])
            {
                int stage = ((volatile D3DStateChange *)p)->b;
                int type = (p)->c;
                ApplyTextureStageState(device, stage, type);
                SetTextureStageShadow(p->b, p->c, GetTextureStage(p->b, p->c));
                p = p + 1;
                continue;
            }
            break;
        }
        case 0xb: {
            if (p->a == stamps.ss[p->c + p->b * 0xe])
            {
                int stage = ((volatile D3DStateChange *)p)->b;
                int type = (p)->c;
                ApplySamplerState(device, stage, type);
                int iVar3 = p->c + p->b * 0xe;
                first.ss[iVar3] = second.ss[iVar3];
                p = p + 1;
                continue;
            }
            break;
        }
        case 0xc:
            if (p->a == stamps.decl)
            {
                device->SetVertexDeclaration(second.decl);
                first.decl = second.decl;
                p = p + 1;
                continue;
            }
            break;
        case 0xd: {
            int iVar3 = p->b;
            if (p->a == stamps.stream[p->b])
            {
                ApplyStreamSource(device, p->b);
                SetStreamShadow(p->b, GetStream(p->b));
                p = p + 1;
                continue;
            }
            break;
        }
        case 0xe: {
            int iVar3 = p->b;
            if (p->a != stamps.stream[p->b + 0x10])
            {
                break;
            }
            ApplyStreamSourceFreq(device, p->b);
            first.freq[p->b] = second.freq[p->b];
            p = p + 1;
            continue;
        }
        case 0xf:
            if (p->a == stamps.serial)
            {
                device->SetIndices(second.indices);
                first.indices = second.indices;
            }
            break;
        }
        p = p + 1;
    }
}

// Unbinds all sixteen texture stages.
// FUNCTION: 0x0086F420
void D3DDriver::D3DStateCache::UnbindTextures()
{
    for (unsigned int stage = 0; stage < 16; ++stage)
        SetTexture(stage, 0, false);
}

// From src/Rendering/0x0086F440_D3DDriver_D3DStateCache_DrawPrimitive.cpp
// FUNCTION: 0x0086F440
void D3DDriver::D3DStateCache::DrawPrimitive(int primitiveType, unsigned int startVertex, unsigned int primitiveCount)
{
    Flush(0);
    device->DrawPrimitive((D3DPRIMITIVETYPE)primitiveType, startVertex, primitiveCount);
}

// From
// src/Rendering/0x0086F470_D3DDriver_D3DStateCache_DrawIndexedPrimitive.cpp
// FUNCTION: 0x0086F470
void D3DDriver::D3DStateCache::DrawIndexedPrimitive(D3DPRIMITIVETYPE type, INT baseVertexIndex, UINT minVertexIndex,
                                                    UINT numVertices, UINT startIndex, UINT primCount)
{
    Flush(0);
    device->DrawIndexedPrimitive(type, baseVertexIndex, minVertexIndex, numVertices, startIndex, primCount);
}

// FUNCTION: 0x0086F4B0
void D3DDriver::D3DDeviceStateCache::DrawPrimitiveUP(unsigned int primitiveType, unsigned int primitiveCount,
                                                     const void *vertexData, unsigned int stride)
{
    this->Flush(0);
    device->DrawPrimitiveUP((D3DPRIMITIVETYPE)primitiveType, primitiveCount, vertexData, stride);
}

// FUNCTION: 0x0086F4E0
void D3DDriver::D3DDeviceStateCache::DrawIndexedPrimitiveUP(unsigned int primitiveType, unsigned int minVertexIndex,
                                                            unsigned int numVertices, unsigned int primitiveCount,
                                                            const void *indexData, unsigned int indexFormat,
                                                            const void *vertexData,
                                                            unsigned int stride)
{
    this->Flush(0);
    device->DrawIndexedPrimitiveUP((D3DPRIMITIVETYPE)primitiveType, minVertexIndex, numVertices, primitiveCount,
                                   indexData, (D3DFORMAT)indexFormat, vertexData, stride);
    this->SetStreamSource(0, first.slots[0].vertexBuffer, first.slots[0].offset, first.slots[0].stride, true);
}

// FUNCTION: 0x0086F550
void D3DDriver::D3DStateCache::Reset(Graphics::GraphicsDriver *param)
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
        SetSamplerState(i, 10, param->GetMaxAnisotropy(), true);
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
