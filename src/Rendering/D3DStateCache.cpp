#include "PCH/GraphicsPCH.h"
#include "D3DDriver/D3DDeviceStateCache.h"
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DStateCache.h"
#include <string.h>

static inline D3DDriver::D3DStateChange DefaultStateChange(const D3DDriver::D3DStateChange &value)
{
    return value;
}

// FUNCTION: 0x00AD3C10 `dynamic initializer for 'ECBase::ECDynArray<D3DDriver::D3DStateChange>::s_default''
template <>
D3DDriver::D3DStateChange ECBase::ECDynArray<D3DDriver::D3DStateChange>::s_default =
    DefaultStateChange(D3DDriver::D3DStateChange());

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
    streamCount = n;
}

// FUNCTION: 0x0086E660
void D3DDriver::D3DStateCache::SetVertexShaderConstantB(unsigned int start_register, const void *data,
                                                        unsigned int count, int unused)
{
    device->SetVertexShaderConstantB(start_register, static_cast<const BOOL *>(data), count);
}

// FUNCTION: 0x0086E690
void D3DDriver::D3DStateCache::SetVertexShaderConstantF(unsigned int start_register, const void *data,
                                                        unsigned int count, int unused)
{
    device->SetVertexShaderConstantF(start_register, static_cast<const float *>(data), count);
}

// FUNCTION: 0x0086E6C0
void D3DDriver::D3DStateCache::SetVertexShaderConstantI(unsigned int start_register, const void *data,
                                                        unsigned int count, int unused)
{
    device->SetVertexShaderConstantI(start_register, static_cast<const int *>(data), count);
}

// FUNCTION: 0x0086E6F0
void D3DDriver::D3DStateCache::SetPixelShaderConstantF(unsigned int start_register, const void *data,
                                                       unsigned int count, int unused)
{
    device->SetPixelShaderConstantF(start_register, static_cast<const float *>(data), count);
}

// FUNCTION: 0x0086E720
void D3DDriver::D3DStateCache::SetPixelShaderConstantI(unsigned int start_register, const void *data,
                                                       unsigned int count, int unused)
{
    device->SetPixelShaderConstantI(start_register, static_cast<const int *>(data), count);
}

// FUNCTION: 0x0086E750 ECBase::ECDynArray<D3DDriver::D3DStateChange>::Back
// FUNCTION: 0x0086E7B0 std::vector<D3DDriver::D3DStateChange>::resize(unsigned int,D3DDriver::D3DStateChange)
// FUNCTION: 0x0086E860 ECBase::ECDynArray<D3DDriver::D3DStateChange>::ECDynArray
// FUNCTION: 0x0086E8E0 std::vector<D3DDriver::D3DStateChange>::resize(unsigned int)
template __declspec(noinline) void std::vector<D3DDriver::D3DStateChange>::resize(size_type);

// FUNCTION: 0x0086E920
D3DDriver::D3DStateCache::D3DStateCache() : device(0), first(0), second(0), stateChanges(0)
{
    counter719c = 0;
    stateChanges.ReserveIfAboveSize(0x400);
}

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
        p->pixelShader = pixel_shader;
    }
}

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

// FUNCTION: 0x0086F030
void D3DDriver::D3DStateCache::Flush(int unused)
{
    const D3DStateChange *p = stateChanges.GetData();
    for (;;)
    {
        ECBase::ECDynArray<D3DStateChange> *vec = &stateChanges;
        D3DStateChange *p2 = vec->End();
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
            if (p->a == stamps.tss[p->b * 33 + p->c])
            {
                int stage = static_cast<const volatile D3DStateChange *>(p)->b;
                int type = p->c;
                ApplyTextureStageState(device, stage, type);
                SetTextureStageShadow(p->b, p->c, GetTextureStage(p->b, p->c));
                p = p + 1;
                continue;
            }
            break;
        }
        case 0xb: {
            if (p->a == stamps.ss[p->c + p->b * 14])
            {
                int stage = static_cast<const volatile D3DStateChange *>(p)->b;
                int type = p->c;
                ApplySamplerState(device, stage, type);
                int index = p->c + p->b * 14;
                first.ss[index] = second.ss[index];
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

// FUNCTION: 0x0086F440
void D3DDriver::D3DStateCache::DrawPrimitive(int primitiveType, unsigned int startVertex, unsigned int primitiveCount)
{
    Flush(0);
    device->DrawPrimitive(static_cast<D3DPRIMITIVETYPE>(primitiveType), startVertex, primitiveCount);
}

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
    device->DrawPrimitiveUP(static_cast<D3DPRIMITIVETYPE>(primitiveType), primitiveCount, vertexData, stride);
}

// FUNCTION: 0x0086F4E0
void D3DDriver::D3DDeviceStateCache::DrawIndexedPrimitiveUP(unsigned int primitiveType, unsigned int minVertexIndex,
                                                            unsigned int numVertices, unsigned int primitiveCount,
                                                            const void *indexData, unsigned int indexFormat,
                                                            const void *vertexData, unsigned int stride)
{
    this->Flush(0);
    device->DrawIndexedPrimitiveUP(static_cast<D3DPRIMITIVETYPE>(primitiveType), minVertexIndex, numVertices,
                                   primitiveCount, indexData, static_cast<D3DFORMAT>(indexFormat), vertexData, stride);
    this->SetStreamSource(0, first.slots[0].vertexBuffer, first.slots[0].offset, first.slots[0].stride, true);
}

// FUNCTION: 0x0086F550
void D3DDriver::D3DStateCache::Reset(Graphics::GraphicsDriver *param)
{
    float zero = 0.0f, one = 1.0f, sixtyFour = 64.0f;
    int zeroBits, oneBits, sixtyFourBits;
    memcpy(&zeroBits, &zero, sizeof(zero));
    memcpy(&oneBits, &one, sizeof(one));
    memcpy(&sixtyFourBits, &sixtyFour, sizeof(sixtyFour));
    SetVertexShader(0, true);
    SetPixelShader(0, true);
    SetRenderState(D3DRS_ZENABLE, 1, true);
    SetRenderState(D3DRS_FILLMODE, 3, true);
    SetRenderState(D3DRS_SHADEMODE, 2, true);
    SetRenderState(D3DRS_ZWRITEENABLE, 1, true);
    SetRenderState(D3DRS_ALPHATESTENABLE, 0, true);
    SetRenderState(D3DRS_LASTPIXEL, 1, true);
    SetRenderState(D3DRS_SRCBLEND, 2, true);
    SetRenderState(D3DRS_DESTBLEND, 1, true);
    SetRenderState(D3DRS_CULLMODE, 3, true);
    SetRenderState(D3DRS_ZFUNC, 4, true);
    SetRenderState(D3DRS_ALPHAREF, 0, true);
    SetRenderState(D3DRS_ALPHAFUNC, 8, true);
    SetRenderState(D3DRS_DITHERENABLE, 0, true);
    SetRenderState(D3DRS_ALPHABLENDENABLE, 0, true);
    SetRenderState(D3DRS_FOGENABLE, 0, true);
    SetRenderState(D3DRS_SPECULARENABLE, 0, true);
    SetRenderState(D3DRS_FOGCOLOR, 0, true);
    SetRenderState(D3DRS_FOGTABLEMODE, 0, true);
    SetRenderState(D3DRS_FOGSTART, zeroBits, true);
    SetRenderState(D3DRS_FOGEND, oneBits, true);
    SetRenderState(D3DRS_FOGDENSITY, zeroBits, true);
    SetRenderState(D3DRS_RANGEFOGENABLE, 0, true);
    SetRenderState(D3DRS_STENCILENABLE, 0, true);
    SetRenderState(D3DRS_STENCILFAIL, 1, true);
    SetRenderState(D3DRS_STENCILZFAIL, 1, true);
    SetRenderState(D3DRS_STENCILPASS, 1, true);
    SetRenderState(D3DRS_STENCILFUNC, 8, true);
    SetRenderState(D3DRS_STENCILREF, 0, true);
    SetRenderState(D3DRS_STENCILMASK, -1, true);
    SetRenderState(D3DRS_STENCILWRITEMASK, -1, true);
    SetRenderState(D3DRS_TEXTUREFACTOR, -1, true);
    SetRenderState(D3DRS_WRAP0, 0, true);
    SetRenderState(D3DRS_WRAP1, 0, true);
    SetRenderState(D3DRS_WRAP2, 0, true);
    SetRenderState(D3DRS_WRAP3, 0, true);
    SetRenderState(D3DRS_WRAP4, 0, true);
    SetRenderState(D3DRS_WRAP5, 0, true);
    SetRenderState(D3DRS_WRAP6, 0, true);
    SetRenderState(D3DRS_WRAP7, 0, true);
    SetRenderState(D3DRS_CLIPPING, 1, true);
    SetRenderState(D3DRS_LIGHTING, 1, true);
    SetRenderState(D3DRS_AMBIENT, 0, true);
    SetRenderState(D3DRS_FOGVERTEXMODE, 0, true);
    SetRenderState(D3DRS_COLORVERTEX, 1, true);
    SetRenderState(D3DRS_LOCALVIEWER, 1, true);
    SetRenderState(D3DRS_NORMALIZENORMALS, 0, true);
    SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, 1, true);
    SetRenderState(D3DRS_SPECULARMATERIALSOURCE, 2, true);
    SetRenderState(D3DRS_AMBIENTMATERIALSOURCE, 0, true);
    SetRenderState(D3DRS_EMISSIVEMATERIALSOURCE, 0, true);
    SetRenderState(D3DRS_VERTEXBLEND, 0, true);
    SetRenderState(D3DRS_CLIPPLANEENABLE, 0, true);
    SetRenderState(D3DRS_POINTSIZE, sixtyFourBits, true);
    SetRenderState(D3DRS_POINTSIZE_MIN, oneBits, true);
    SetRenderState(D3DRS_POINTSPRITEENABLE, 0, true);
    SetRenderState(D3DRS_POINTSCALEENABLE, 0, true);
    SetRenderState(D3DRS_POINTSCALE_A, zeroBits, true);
    SetRenderState(D3DRS_POINTSCALE_B, zeroBits, true);
    SetRenderState(D3DRS_POINTSCALE_C, zeroBits, true);
    SetRenderState(D3DRS_MULTISAMPLEANTIALIAS, 1, true);
    SetRenderState(D3DRS_MULTISAMPLEMASK, -1, true);
    SetRenderState(D3DRS_PATCHEDGESTYLE, 0, true);
    SetRenderState(D3DRS_DEBUGMONITORTOKEN, 0, true);
    SetRenderState(D3DRS_POINTSIZE_MAX, sixtyFourBits, true);
    SetRenderState(D3DRS_INDEXEDVERTEXBLENDENABLE, 0, true);
    SetRenderState(D3DRS_COLORWRITEENABLE, 0xf, true);
    SetRenderState(D3DRS_TWEENFACTOR, zeroBits, true);
    SetRenderState(D3DRS_BLENDOP, 1, true);
    SetRenderState(D3DRS_POSITIONDEGREE, 3, true);
    SetRenderState(D3DRS_NORMALDEGREE, 1, true);
    SetRenderState(D3DRS_SCISSORTESTENABLE, 0, true);
    SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS, 0, true);
    SetRenderState(D3DRS_ANTIALIASEDLINEENABLE, 0, true);
    SetRenderState(D3DRS_MINTESSELLATIONLEVEL, oneBits, true);
    SetRenderState(D3DRS_MAXTESSELLATIONLEVEL, oneBits, true);
    SetRenderState(D3DRS_ADAPTIVETESS_X, zeroBits, true);
    SetRenderState(D3DRS_ADAPTIVETESS_Y, zeroBits, true);
    SetRenderState(D3DRS_ADAPTIVETESS_Z, oneBits, true);
    SetRenderState(D3DRS_ADAPTIVETESS_W, zeroBits, true);
    SetRenderState(D3DRS_ENABLEADAPTIVETESSELLATION, 0, true);
    SetRenderState(D3DRS_TWOSIDEDSTENCILMODE, 0, true);
    SetRenderState(D3DRS_CCW_STENCILFAIL, 1, true);
    SetRenderState(D3DRS_CCW_STENCILZFAIL, 1, true);
    SetRenderState(D3DRS_CCW_STENCILPASS, 1, true);
    SetRenderState(D3DRS_CCW_STENCILFUNC, 8, true);
    SetRenderState(D3DRS_COLORWRITEENABLE1, 0xf, true);
    SetRenderState(D3DRS_COLORWRITEENABLE2, 0xf, true);
    SetRenderState(D3DRS_COLORWRITEENABLE3, 0xf, true);
    SetRenderState(D3DRS_BLENDFACTOR, -1, true);
    SetRenderState(D3DRS_SRGBWRITEENABLE, 0, true);
    SetRenderState(D3DRS_DEPTHBIAS, 0, true);
    SetRenderState(D3DRS_WRAP8, 0, true);
    SetRenderState(D3DRS_WRAP9, 0, true);
    SetRenderState(D3DRS_WRAP10, 0, true);
    SetRenderState(D3DRS_WRAP11, 0, true);
    SetRenderState(D3DRS_WRAP12, 0, true);
    SetRenderState(D3DRS_WRAP13, 0, true);
    SetRenderState(D3DRS_WRAP14, 0, true);
    SetRenderState(D3DRS_WRAP15, 0, true);
    SetRenderState(D3DRS_SEPARATEALPHABLENDENABLE, 0, true);
    SetRenderState(D3DRS_SRCBLENDALPHA, 2, true);
    SetRenderState(D3DRS_DESTBLENDALPHA, 1, true);
    SetRenderState(D3DRS_BLENDOPALPHA, 1, true);
    unsigned int i;
    for (i = 0; i < samplerCount; ++i)
        SetTexture(i, 0, true);
    for (i = 0; i < textureStageCount; ++i)
    {
        SetTextureStageState(i, D3DTSS_COLOROP, 1, true);
        SetTextureStageState(i, D3DTSS_COLORARG1, 2, true);
        SetTextureStageState(i, D3DTSS_COLORARG2, 1, true);
        SetTextureStageState(i, D3DTSS_ALPHAOP, 1, true);
        SetTextureStageState(i, D3DTSS_ALPHAARG1, 2, true);
        SetTextureStageState(i, D3DTSS_ALPHAARG2, 1, true);
        SetTextureStageState(i, D3DTSS_BUMPENVMAT00, zeroBits, true);
        SetTextureStageState(i, D3DTSS_BUMPENVMAT01, zeroBits, true);
        SetTextureStageState(i, D3DTSS_BUMPENVMAT10, zeroBits, true);
        SetTextureStageState(i, D3DTSS_BUMPENVMAT11, zeroBits, true);
        SetTextureStageState(i, D3DTSS_TEXCOORDINDEX, i, true);
        SetTextureStageState(i, D3DTSS_BUMPENVLSCALE, zeroBits, true);
        SetTextureStageState(i, D3DTSS_BUMPENVLOFFSET, zeroBits, true);
        SetTextureStageState(i, D3DTSS_TEXTURETRANSFORMFLAGS, 0, true);
        SetTextureStageState(i, D3DTSS_COLORARG0, 1, true);
        SetTextureStageState(i, D3DTSS_ALPHAARG0, 1, true);
        SetTextureStageState(i, D3DTSS_RESULTARG, 1, true);
        SetTextureStageState(i, D3DTSS_CONSTANT, 0, true);
    }
    for (i = 0; i < samplerCount; ++i)
    {
        SetSamplerState(i, D3DSAMP_ADDRESSU, 1, true);
        SetSamplerState(i, D3DSAMP_ADDRESSV, 1, true);
        SetSamplerState(i, D3DSAMP_ADDRESSW, 1, true);
        SetSamplerState(i, D3DSAMP_BORDERCOLOR, 0, true);
        SetSamplerState(i, D3DSAMP_MAGFILTER, 1, true);
        SetSamplerState(i, D3DSAMP_MINFILTER, 1, true);
        SetSamplerState(i, D3DSAMP_MIPFILTER, 0, true);
        SetSamplerState(i, D3DSAMP_MIPMAPLODBIAS, 0, true);
        SetSamplerState(i, D3DSAMP_MAXMIPLEVEL, 0, true);
        SetSamplerState(i, D3DSAMP_MAXANISOTROPY, param->GetMaxAnisotropy(), true);
        SetSamplerState(i, D3DSAMP_SRGBTEXTURE, 0, true);
        SetSamplerState(i, D3DSAMP_ELEMENTINDEX, 0, true);
        SetSamplerState(i, D3DSAMP_DMAPOFFSET, 0, true);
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
