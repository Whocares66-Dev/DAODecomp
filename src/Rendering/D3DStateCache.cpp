#include "PCH/GraphicsPCH.h"
#include "D3DDriver/D3DDeviceStateCache.h"
#include "Graphics/GraphicsDriver.h"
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
    memset(stream, 0, sizeof(stream));
    memset(freq, 0, sizeof(freq));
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
D3DDriver::D3DStateCache::D3DStateCache() : device(0), stateChanges(0)
{
    changeCounter = 0;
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
        ++changeCounter;
        ECBase::ECDynArray<D3DStateChange> *sc = &stateChanges;
        int v = changeCounter;
        stamps.vs = v;
        int n = sc->size();
        sc->resize(n + 1);
        D3DStateChange *p = &sc->Back();
        p->stamp = v;
        p->type = D3DStateChange::VertexShader;
        p->vertexShader = vertex_shader;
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
        ++changeCounter;
        int v = changeCounter;
        stamps.ps = v;
        ECBase::ECDynArray<D3DStateChange> *vec = &stateChanges;
        int n = vec->size();
        vec->resize(n + 1);
        D3DStateChange *p = &vec->Back();
        p->stamp = v;
        p->type = D3DStateChange::PixelShader;
        p->pixelShader = pixel_shader;
    }
}

// FUNCTION: 0x0086EB00
void D3DDriver::D3DStateCache::SetRenderState(D3DRENDERSTATETYPE state, int value, bool force)
{
    if (force || second.rs[state] != value)
    {
        second.rs[state] = value;
        if (!force && first.rs[state] == value)
        {
            stamps.rs[state] = 0;
            return;
        }
        ++changeCounter;
        int stamp = changeCounter;
        stamps.rs[state] = stamp;
        ECBase::ECDynArray<D3DStateChange> *v = &stateChanges;
        int size = v->size();
        v->resize(size + 1);
        D3DStateChange *p = &v->Back();
        p->stamp = stamp;
        p->type = D3DStateChange::RenderState;
        p->renderState = state;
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
        ++changeCounter;
        unsigned int v = changeCounter;
        stamps.tex[stage] = v;
        ECBase::ECDynArray<D3DStateChange> *vec = &stateChanges;
        int n = vec->size();
        vec->resize(n + 1);
        D3DStateChange *p = &vec->Back();
        p->stamp = v;
        p->type = D3DStateChange::Texture;
        p->index = stage;
    }
}

// FUNCTION: 0x0086EC20
void D3DDriver::D3DStateCache::SetTextureStageState(int stage, D3DTEXTURESTAGESTATETYPE type, int value, bool force)
{
    if (force || second.tss[stage][type] != value)
    {
        second.tss[stage][type] = value;
        if (!force && first.tss[stage][type] == value)
        {
            stamps.tss[stage][type] = 0;
            return;
        }
        ++changeCounter;
        int n = changeCounter;
        stamps.tss[stage][type] = n;
        int count = stateChanges.size();
        stateChanges.resize(count + 1);
        D3DStateChange *p = &stateChanges.Back();
        p->stamp = n;
        p->type = D3DStateChange::TextureStage;
        p->index = stage;
        p->textureStageType = type;
    }
}

// FUNCTION: 0x0086ECD0
void D3DDriver::D3DStateCache::SetSamplerState(int sampler, D3DSAMPLERSTATETYPE type, int value, bool force)
{
    if (force || second.ss[sampler][type] != value)
    {
        second.ss[sampler][type] = value;
        if (!force && first.ss[sampler][type] == value)
        {
            stamps.ss[sampler][type] = 0;
            return;
        }
        int stamp = ++changeCounter;
        stamps.ss[sampler][type] = stamp;
        ECBase::ECDynArray<D3DStateChange> &changes = stateChanges;
        int n = changes.size();
        changes.resize(n + 1);
        D3DStateChange *e = &changes.Back();
        e->stamp = stamp;
        e->type = D3DStateChange::Sampler;
        e->index = sampler;
        e->samplerType = type;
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
        ++changeCounter;
        ECBase::ECDynArray<D3DStateChange> *v = &stateChanges;
        int id = changeCounter;
        stamps.decl = id;
        int n = v->size();
        v->resize(n + 1);
        D3DStateChange *c = &v->Back();
        c->stamp = id;
        c->type = D3DStateChange::VertexDeclaration;
    }
}

// FUNCTION: 0x0086EE20
void D3DDriver::D3DStateCache::SetStreamSource(unsigned int stream, IDirect3DVertexBuffer9 *vertexBuffer,
                                               unsigned int offset, unsigned int stride, bool force)
{
    if (stream < streamCount)
    {
        if (!force && second.slots[stream].vertexBuffer == vertexBuffer)
        {
            StreamSlot *c = &second.slots[stream];
            if (c->offset == offset && c->stride == stride)
            {
                return;
            }
        }
        StreamSlot *c = &second.slots[stream];
        c->vertexBuffer = vertexBuffer;
        c->offset = offset;
        c->stride = stride;
        if (!force)
        {
            StreamSlot *pv = &first.slots[stream];
            if (pv->vertexBuffer == vertexBuffer && pv->offset == offset && pv->stride == stride)
            {
                stamps.stream[stream] = 0;
                return;
            }
        }
        ++changeCounter;
        int stamp = changeCounter;
        stamps.stream[stream] = stamp;
        ECBase::ECDynArray<D3DStateChange> *vec = &stateChanges;
        int n = vec->size();
        vec->resize(n + 1);
        D3DStateChange *p = &vec->Back();
        p->type = D3DStateChange::StreamSource;
        p->stamp = stamp;
        p->index = stream;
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
            stamps.freq[stream] = 0;
            return;
        }
        ++changeCounter;
        int v = changeCounter;
        stamps.freq[stream] = v;
        ECBase::ECDynArray<D3DStateChange> *vec = &stateChanges;
        int n = vec->size();
        vec->resize(n + 1);
        D3DStateChange *p = &vec->Back();
        p->stamp = v;
        p->type = D3DStateChange::StreamFrequency;
        p->index = stream;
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
        ++changeCounter;
        unsigned int n = changeCounter;
        stamps.serial = n;
        ECBase::ECDynArray<D3DStateChange> &v = stateChanges;
        int count = v.size();
        v.resize(count + 1);
        D3DStateChange *p = &v.Back();
        p->stamp = n;
        p->type = D3DStateChange::Indices;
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
            changeCounter = 0;
            return;
        }
        switch (p->type)
        {
        case D3DStateChange::VertexShader:
            if (p->stamp == stamps.vs)
            {
                device->SetVertexShader(second.shader);
                first.shader = second.shader;
                ++p;
                continue;
            }
            break;
        case D3DStateChange::PixelShader:
            if (p->stamp == stamps.ps)
            {
                device->SetPixelShader(second.pixel);
                first.pixel = second.pixel;
                ++p;
                continue;
            }
            break;
        case D3DStateChange::RenderState: {
            int iVar3 = p->renderState;
            if (p->stamp == stamps.rs[p->renderState])
            {
                ApplyRenderState(device, p->renderState);
                first.rs[p->renderState] = second.rs[p->renderState];
                ++p;
                continue;
            }
            break;
        }
        case D3DStateChange::Texture: {
            int iVar3 = p->index;
            if (p->stamp == stamps.tex[p->index])
            {
                ApplyTexture(device, p->index);
                first.tex[p->index] = second.tex[p->index];
                ++p;
                continue;
            }
            break;
        }
        case D3DStateChange::TextureStage: {
            if (p->stamp == stamps.tss[p->index][p->textureStageType])
            {
                int stage = static_cast<const volatile D3DStateChange *>(p)->index;
                D3DTEXTURESTAGESTATETYPE type = p->textureStageType;
                ApplyTextureStageState(device, stage, type);
                SetTextureStageShadow(p->index, p->textureStageType, GetTextureStage(p->index, p->textureStageType));
                ++p;
                continue;
            }
            break;
        }
        case D3DStateChange::Sampler: {
            if (p->stamp == stamps.ss[p->index][p->samplerType])
            {
                int stage = static_cast<const volatile D3DStateChange *>(p)->index;
                D3DSAMPLERSTATETYPE type = p->samplerType;
                ApplySamplerState(device, stage, type);
                first.ss[p->index][p->samplerType] = second.ss[p->index][p->samplerType];
                ++p;
                continue;
            }
            break;
        }
        case D3DStateChange::VertexDeclaration:
            if (p->stamp == stamps.decl)
            {
                device->SetVertexDeclaration(second.decl);
                first.decl = second.decl;
                ++p;
                continue;
            }
            break;
        case D3DStateChange::StreamSource: {
            int iVar3 = p->index;
            if (p->stamp == stamps.stream[p->index])
            {
                ApplyStreamSource(device, p->index);
                SetStreamShadow(p->index, GetStream(p->index));
                ++p;
                continue;
            }
            break;
        }
        case D3DStateChange::StreamFrequency: {
            int iVar3 = p->index;
            if (p->stamp != stamps.freq[p->index])
            {
                break;
            }
            ApplyStreamSourceFreq(device, p->index);
            first.freq[p->index] = second.freq[p->index];
            ++p;
            continue;
        }
        case D3DStateChange::Indices:
            if (p->stamp == stamps.serial)
            {
                device->SetIndices(second.indices);
                first.indices = second.indices;
            }
            break;
        }
        ++p;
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
void D3DDriver::D3DStateCache::DrawPrimitive(D3DPRIMITIVETYPE primitiveType, unsigned int startVertex,
                                             unsigned int primitiveCount)
{
    Flush(0);
    device->DrawPrimitive(primitiveType, startVertex, primitiveCount);
}

// FUNCTION: 0x0086F470
void D3DDriver::D3DStateCache::DrawIndexedPrimitive(D3DPRIMITIVETYPE type, INT baseVertexIndex, UINT minVertexIndex,
                                                    UINT numVertices, UINT startIndex, UINT primCount)
{
    Flush(0);
    device->DrawIndexedPrimitive(type, baseVertexIndex, minVertexIndex, numVertices, startIndex, primCount);
}

// FUNCTION: 0x0086F4B0
void D3DDriver::D3DDeviceStateCache::DrawPrimitiveUP(D3DPRIMITIVETYPE primitiveType, unsigned int primitiveCount,
                                                     const void *vertexData, unsigned int stride)
{
    this->Flush(0);
    device->DrawPrimitiveUP(primitiveType, primitiveCount, vertexData, stride);
}

// FUNCTION: 0x0086F4E0
void D3DDriver::D3DDeviceStateCache::DrawIndexedPrimitiveUP(D3DPRIMITIVETYPE primitiveType, unsigned int minVertexIndex,
                                                            unsigned int numVertices, unsigned int primitiveCount,
                                                            const void *indexData, D3DFORMAT indexFormat,
                                                            const void *vertexData, unsigned int stride)
{
    this->Flush(0);
    device->DrawIndexedPrimitiveUP(primitiveType, minVertexIndex, numVertices, primitiveCount, indexData, indexFormat,
                                   vertexData, stride);
    SetStreamSource(0, first.slots[0].vertexBuffer, first.slots[0].offset, first.slots[0].stride, true);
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
    SetRenderState(D3DRS_ZENABLE, D3DZB_TRUE, true);
    SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID, true);
    SetRenderState(D3DRS_SHADEMODE, D3DSHADE_GOURAUD, true);
    SetRenderState(D3DRS_ZWRITEENABLE, TRUE, true);
    SetRenderState(D3DRS_ALPHATESTENABLE, FALSE, true);
    SetRenderState(D3DRS_LASTPIXEL, TRUE, true);
    SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, true);
    SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO, true);
    SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW, true);
    SetRenderState(D3DRS_ZFUNC, D3DCMP_LESSEQUAL, true);
    SetRenderState(D3DRS_ALPHAREF, 0, true);
    SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_ALWAYS, true);
    SetRenderState(D3DRS_DITHERENABLE, FALSE, true);
    SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE, true);
    SetRenderState(D3DRS_FOGENABLE, FALSE, true);
    SetRenderState(D3DRS_SPECULARENABLE, FALSE, true);
    SetRenderState(D3DRS_FOGCOLOR, 0, true);
    SetRenderState(D3DRS_FOGTABLEMODE, D3DFOG_NONE, true);
    SetRenderState(D3DRS_FOGSTART, zeroBits, true);
    SetRenderState(D3DRS_FOGEND, oneBits, true);
    SetRenderState(D3DRS_FOGDENSITY, zeroBits, true);
    SetRenderState(D3DRS_RANGEFOGENABLE, FALSE, true);
    SetRenderState(D3DRS_STENCILENABLE, FALSE, true);
    SetRenderState(D3DRS_STENCILFAIL, D3DSTENCILOP_KEEP, true);
    SetRenderState(D3DRS_STENCILZFAIL, D3DSTENCILOP_KEEP, true);
    SetRenderState(D3DRS_STENCILPASS, D3DSTENCILOP_KEEP, true);
    SetRenderState(D3DRS_STENCILFUNC, D3DCMP_ALWAYS, true);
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
    SetRenderState(D3DRS_CLIPPING, TRUE, true);
    SetRenderState(D3DRS_LIGHTING, TRUE, true);
    SetRenderState(D3DRS_AMBIENT, 0, true);
    SetRenderState(D3DRS_FOGVERTEXMODE, D3DFOG_NONE, true);
    SetRenderState(D3DRS_COLORVERTEX, TRUE, true);
    SetRenderState(D3DRS_LOCALVIEWER, TRUE, true);
    SetRenderState(D3DRS_NORMALIZENORMALS, FALSE, true);
    SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, D3DMCS_COLOR1, true);
    SetRenderState(D3DRS_SPECULARMATERIALSOURCE, D3DMCS_COLOR2, true);
    SetRenderState(D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_MATERIAL, true);
    SetRenderState(D3DRS_EMISSIVEMATERIALSOURCE, D3DMCS_MATERIAL, true);
    SetRenderState(D3DRS_VERTEXBLEND, D3DVBF_DISABLE, true);
    SetRenderState(D3DRS_CLIPPLANEENABLE, 0, true);
    SetRenderState(D3DRS_POINTSIZE, sixtyFourBits, true);
    SetRenderState(D3DRS_POINTSIZE_MIN, oneBits, true);
    SetRenderState(D3DRS_POINTSPRITEENABLE, FALSE, true);
    SetRenderState(D3DRS_POINTSCALEENABLE, FALSE, true);
    SetRenderState(D3DRS_POINTSCALE_A, zeroBits, true);
    SetRenderState(D3DRS_POINTSCALE_B, zeroBits, true);
    SetRenderState(D3DRS_POINTSCALE_C, zeroBits, true);
    SetRenderState(D3DRS_MULTISAMPLEANTIALIAS, TRUE, true);
    SetRenderState(D3DRS_MULTISAMPLEMASK, -1, true);
    SetRenderState(D3DRS_PATCHEDGESTYLE, D3DPATCHEDGE_DISCRETE, true);
    SetRenderState(D3DRS_DEBUGMONITORTOKEN, D3DDMT_ENABLE, true);
    SetRenderState(D3DRS_POINTSIZE_MAX, sixtyFourBits, true);
    SetRenderState(D3DRS_INDEXEDVERTEXBLENDENABLE, FALSE, true);
    const int colorChannels =
        D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN | D3DCOLORWRITEENABLE_BLUE | D3DCOLORWRITEENABLE_ALPHA;
    SetRenderState(D3DRS_COLORWRITEENABLE, colorChannels, true);
    SetRenderState(D3DRS_TWEENFACTOR, zeroBits, true);
    SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD, true);
    SetRenderState(D3DRS_POSITIONDEGREE, D3DDEGREE_CUBIC, true);
    SetRenderState(D3DRS_NORMALDEGREE, D3DDEGREE_LINEAR, true);
    SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE, true);
    SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS, 0, true);
    SetRenderState(D3DRS_ANTIALIASEDLINEENABLE, FALSE, true);
    SetRenderState(D3DRS_MINTESSELLATIONLEVEL, oneBits, true);
    SetRenderState(D3DRS_MAXTESSELLATIONLEVEL, oneBits, true);
    SetRenderState(D3DRS_ADAPTIVETESS_X, zeroBits, true);
    SetRenderState(D3DRS_ADAPTIVETESS_Y, zeroBits, true);
    SetRenderState(D3DRS_ADAPTIVETESS_Z, oneBits, true);
    SetRenderState(D3DRS_ADAPTIVETESS_W, zeroBits, true);
    SetRenderState(D3DRS_ENABLEADAPTIVETESSELLATION, FALSE, true);
    SetRenderState(D3DRS_TWOSIDEDSTENCILMODE, FALSE, true);
    SetRenderState(D3DRS_CCW_STENCILFAIL, D3DSTENCILOP_KEEP, true);
    SetRenderState(D3DRS_CCW_STENCILZFAIL, D3DSTENCILOP_KEEP, true);
    SetRenderState(D3DRS_CCW_STENCILPASS, D3DSTENCILOP_KEEP, true);
    SetRenderState(D3DRS_CCW_STENCILFUNC, D3DCMP_ALWAYS, true);
    SetRenderState(D3DRS_COLORWRITEENABLE1, colorChannels, true);
    SetRenderState(D3DRS_COLORWRITEENABLE2, colorChannels, true);
    SetRenderState(D3DRS_COLORWRITEENABLE3, colorChannels, true);
    SetRenderState(D3DRS_BLENDFACTOR, -1, true);
    SetRenderState(D3DRS_SRGBWRITEENABLE, FALSE, true);
    SetRenderState(D3DRS_DEPTHBIAS, 0, true);
    SetRenderState(D3DRS_WRAP8, 0, true);
    SetRenderState(D3DRS_WRAP9, 0, true);
    SetRenderState(D3DRS_WRAP10, 0, true);
    SetRenderState(D3DRS_WRAP11, 0, true);
    SetRenderState(D3DRS_WRAP12, 0, true);
    SetRenderState(D3DRS_WRAP13, 0, true);
    SetRenderState(D3DRS_WRAP14, 0, true);
    SetRenderState(D3DRS_WRAP15, 0, true);
    SetRenderState(D3DRS_SEPARATEALPHABLENDENABLE, FALSE, true);
    SetRenderState(D3DRS_SRCBLENDALPHA, D3DBLEND_ONE, true);
    SetRenderState(D3DRS_DESTBLENDALPHA, D3DBLEND_ZERO, true);
    SetRenderState(D3DRS_BLENDOPALPHA, D3DBLENDOP_ADD, true);
    unsigned int i;
    for (i = 0; i < samplerCount; ++i)
        SetTexture(i, 0, true);
    for (i = 0; i < textureStageCount; ++i)
    {
        SetTextureStageState(i, D3DTSS_COLOROP, D3DTOP_DISABLE, true);
        SetTextureStageState(i, D3DTSS_COLORARG1, D3DTA_TEXTURE, true);
        SetTextureStageState(i, D3DTSS_COLORARG2, D3DTA_CURRENT, true);
        SetTextureStageState(i, D3DTSS_ALPHAOP, D3DTOP_DISABLE, true);
        SetTextureStageState(i, D3DTSS_ALPHAARG1, D3DTA_TEXTURE, true);
        SetTextureStageState(i, D3DTSS_ALPHAARG2, D3DTA_CURRENT, true);
        SetTextureStageState(i, D3DTSS_BUMPENVMAT00, zeroBits, true);
        SetTextureStageState(i, D3DTSS_BUMPENVMAT01, zeroBits, true);
        SetTextureStageState(i, D3DTSS_BUMPENVMAT10, zeroBits, true);
        SetTextureStageState(i, D3DTSS_BUMPENVMAT11, zeroBits, true);
        SetTextureStageState(i, D3DTSS_TEXCOORDINDEX, i, true);
        SetTextureStageState(i, D3DTSS_BUMPENVLSCALE, zeroBits, true);
        SetTextureStageState(i, D3DTSS_BUMPENVLOFFSET, zeroBits, true);
        SetTextureStageState(i, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE, true);
        SetTextureStageState(i, D3DTSS_COLORARG0, D3DTA_CURRENT, true);
        SetTextureStageState(i, D3DTSS_ALPHAARG0, D3DTA_CURRENT, true);
        SetTextureStageState(i, D3DTSS_RESULTARG, D3DTA_CURRENT, true);
        SetTextureStageState(i, D3DTSS_CONSTANT, 0, true);
    }
    for (i = 0; i < samplerCount; ++i)
    {
        SetSamplerState(i, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP, true);
        SetSamplerState(i, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP, true);
        SetSamplerState(i, D3DSAMP_ADDRESSW, D3DTADDRESS_WRAP, true);
        SetSamplerState(i, D3DSAMP_BORDERCOLOR, 0, true);
        SetSamplerState(i, D3DSAMP_MAGFILTER, D3DTEXF_POINT, true);
        SetSamplerState(i, D3DSAMP_MINFILTER, D3DTEXF_POINT, true);
        SetSamplerState(i, D3DSAMP_MIPFILTER, D3DTEXF_NONE, true);
        SetSamplerState(i, D3DSAMP_MIPMAPLODBIAS, 0, true);
        SetSamplerState(i, D3DSAMP_MAXMIPLEVEL, 0, true);
        SetSamplerState(i, D3DSAMP_MAXANISOTROPY, param->GetMaxAnisotropy(), true);
        SetSamplerState(i, D3DSAMP_SRGBTEXTURE, FALSE, true);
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
