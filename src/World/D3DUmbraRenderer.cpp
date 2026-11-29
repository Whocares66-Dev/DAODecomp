#include "D3DDriver/D3DUmbraRenderer.h"

template __declspec(noinline) __declspec(nothrow) void std::vector<D3DDriver::DebugLine>::_Tidy();

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
void __cdecl _invalid_parameter_noinfo();

inline Renderer::IUmbraRenderer::~IUmbraRenderer()
{
}
void *__stdcall D3DXMatrixLookAtLH(void *, const void *, const void *, const void *);
extern IDirect3DVertexShader9 *g_umbraSavedVertexShader;
extern IDirect3DPixelShader9 *g_umbraSavedPixelShader;
struct QIter
{
    QueryHead *cont;
    QNode *ptr;
};

template <> void std::vector<unsigned int>::_Tidy() throw();
template <> std::vector<unsigned int>::iterator std::vector<unsigned int>::insert(iterator, const unsigned int &);
template <> __forceinline void std::vector<unsigned int>::push_back(const unsigned int &key)
{
    if (size() < capacity())
        _Mylast = _Ufill(_Mylast, 1, key);
    else
        insert(end(), key);
}

namespace D3DDriver
{
#define V7(n)                                                                                                          \
    virtual void n##0();                                                                                               \
    virtual void n##1();                                                                                               \
    virtual void n##2();                                                                                               \
    virtual void n##3();                                                                                               \
    virtual void n##4();                                                                                               \
    virtual void n##5();                                                                                               \
    virtual void n##6();
} // namespace D3DDriver

namespace D3DDriver
{
struct GfxObj
{
    V7(a) virtual void a7();
    V7(b) virtual void b7();
    V7(c) virtual void c7();
    V7(d) virtual void d7();
    V7(e) virtual void e7();
    V7(f) virtual void f7();
    V7(g) virtual void g7();
    V7(h) virtual D3DGraphicsDriver *h7();
};
} // namespace D3DDriver

namespace D3DDriver
{
struct D3DGraphicsDriverManager
{
    static D3DGraphicsDriverManager *Get();
    V7(a) virtual GfxObj *a7();
};
} // namespace D3DDriver

namespace Renderer
{
struct IRenderObject
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual int __stdcall slot6(int) = 0;
};
} // namespace Renderer
// From
// src/World/0x008772A0_D3DDriver_D3DUmbraRenderer_CreatePositionVertexDeclaration.cpp
// FUNCTION: 0x008772A0
void D3DDriver::D3DUmbraRenderer::CreatePositionVertexDeclaration()
{
    D3DVERTEXELEMENT9 elems[2] = {{0, 0, 2, 0, 0, 0}, {0xff, 0, 0x11, 0, 0, 0}};
    device->CreateVertexDeclaration(elems, &vertexDeclaration);
}

// From src/World/0x00877300_D3DDriver_D3DUmbraRenderer_BeginBatch.cpp
// FUNCTION: 0x00877300
void D3DDriver::D3DUmbraRenderer::BeginBatch()
{
    device->GetRenderState((D3DRENDERSTATETYPE)0xe, &savedRenderStates[0]);
    device->GetRenderState((D3DRENDERSTATETYPE)8, &savedRenderStates[1]);
    device->GetRenderState((D3DRENDERSTATETYPE)0xa8, &savedRenderStates[2]);
    device->GetRenderState((D3DRENDERSTATETYPE)0x16, &savedRenderStates[3]);
    device->GetRenderState((D3DRENDERSTATETYPE)7, &savedRenderStates[4]);
    device->GetRenderState((D3DRENDERSTATETYPE)0x1b, &savedRenderStates[5]);
    device->GetRenderState((D3DRENDERSTATETYPE)0x34, &savedRenderStates[6]);
    device->GetRenderState((D3DRENDERSTATETYPE)0xf, &savedRenderStates[7]);
    device->SetRenderState((D3DRENDERSTATETYPE)0xe, 0);
    device->SetRenderState((D3DRENDERSTATETYPE)8, 3);
    device->SetRenderState((D3DRENDERSTATETYPE)0xa8, 0);
    device->SetRenderState((D3DRENDERSTATETYPE)0x16, 1);
    device->SetRenderState((D3DRENDERSTATETYPE)7, 1);
    device->SetRenderState((D3DRENDERSTATETYPE)0x1b, 0);
    device->SetRenderState((D3DRENDERSTATETYPE)0x34, 0);
    device->SetRenderState((D3DRENDERSTATETYPE)0xf, 0);
    device->GetVertexShader(&g_umbraSavedVertexShader);
    device->GetPixelShader(&g_umbraSavedPixelShader);
    device->SetVertexShader(0);
    device->SetPixelShader(0);
    driver->stateCache.SetVertexDeclaration(vertexDeclaration, false);
}

// From src/World/0x008774A0_D3DDriver_D3DUmbraRenderer_EndBatch.cpp
// FUNCTION: 0x008774A0
void D3DDriver::D3DUmbraRenderer::EndBatch()
{
    device->SetRenderState((D3DRENDERSTATETYPE)0xe, savedRenderStates[0]);
    device->SetRenderState((D3DRENDERSTATETYPE)8, savedRenderStates[1]);
    device->SetRenderState((D3DRENDERSTATETYPE)0xa8, savedRenderStates[2]);
    device->SetRenderState((D3DRENDERSTATETYPE)0x16, savedRenderStates[3]);
    device->SetRenderState((D3DRENDERSTATETYPE)7, savedRenderStates[4]);
    device->SetRenderState((D3DRENDERSTATETYPE)0x1b, savedRenderStates[5]);
    device->SetRenderState((D3DRENDERSTATETYPE)0x34, savedRenderStates[6]);
    device->SetRenderState((D3DRENDERSTATETYPE)0xf, savedRenderStates[7]);
    device->SetVertexShader(g_umbraSavedVertexShader);
    device->SetPixelShader(g_umbraSavedPixelShader);
    if (g_umbraSavedVertexShader != 0)
    {
        g_umbraSavedVertexShader->Release();
    }
    if (g_umbraSavedPixelShader != 0)
    {
        g_umbraSavedPixelShader->Release();
    }
}

// From src/World/0x008775A0_D3DDriver_D3DUmbraRenderer_SetCamera.cpp
// FUNCTION: 0x008775A0
void D3DDriver::D3DUmbraRenderer::SetCamera(void *unused, void *projection, void *eye, void *target, void *up)
{
    float m[16];
    ((float *)eye)[2] = ((float *)eye)[2] * -1.0;
    ((float *)target)[2] = ((float *)target)[2] * -1.0;
    ((float *)up)[2] = ((float *)up)[2] * -1.0;
    D3DXMatrixLookAtLH(m, eye, target, up);
    m[8] = m[8] * -1.0;
    m[9] = m[9] * -1.0;
    m[10] = m[10] * -1.0;
    m[11] = m[11] * -1.0;
    device->SetTransform(D3DTS_PROJECTION, (const D3DMATRIX *)projection);
    device->SetTransform(D3DTS_VIEW, (const D3DMATRIX *)m);
}

// From src/World/0x00877640_D3DDriver_D3DUmbraRenderer_DrawQuery.cpp
// FUNCTION: 0x00877640
void D3DDriver::D3DUmbraRenderer::DrawQuery(void *q)

{
    Umbra::Commander::OcclusionQuery *query = (Umbra::Commander::OcclusionQuery *)q;
    D3DDeviceStateCache *sc = &this->driver->stateCache;
    sc->DrawIndexedPrimitiveUP(4, 0, query->getVertexCount(), query->getTriangleCount(), query->getTriangles(), 0x66,
                               query->getVertices(), 0xc);
}

// From src/World/0x00877C30_D3DDriver_D3DUmbraRenderer_ReleaseResources.cpp
// FUNCTION: 0x00877C30
void D3DDriver::D3DUmbraRenderer::ReleaseResources(int a1)
{
    QNode *endPtr;
    if (((QueryHead *)((char *)&queries + 4))->count != 0)
    {
        QIter it;
        QIter last;
        it.cont = (QueryHead *)((char *)&queries + 4);
        it.ptr = ((QueryHead *)((char *)&queries + 4))->listHead->next;
        do
        {
            if (it.cont == 0)
            {
                it.cont = 0;
                _invalid_parameter_noinfo();
            }
            if (it.ptr == it.cont->listHead)
            {
                _invalid_parameter_noinfo();
            }
            it.ptr->value->Release();

            if (it.ptr == it.cont->listHead)
            {
                _invalid_parameter_noinfo();
            }
            it.ptr = it.ptr->next;
            _ReadWriteBarrier();
            last.cont = (QueryHead *)((char *)&queries + 4);
            last.ptr = ((QueryHead *)((char *)&queries + 4))->listHead;
            _ReadWriteBarrier();
            if (it.cont != last.cont)
            {
                _invalid_parameter_noinfo();
            }
            if (it.ptr == last.ptr)
            {
                break;
            }
        } while (1);
    }
    ((IDirect3DVertexDeclaration9 *)vertexDeclaration)->Release();
    vertexDeclaration = 0;
}

// From src/World/0x008782B0_D3DDriver_D3DUmbraRenderer_D3DUmbraRenderer.cpp
// FUNCTION: 0x008782B0
D3DDriver::D3DUmbraRenderer::~D3DUmbraRenderer()
{
    ReleaseResources((int)device);
}

// From src/World/0x008784E0_D3DDriver_D3DUmbraRenderer_FlushLines.cpp
// FUNCTION: 0x008784E0
void D3DDriver::D3DUmbraRenderer::FlushLines()
{
    if (!debugLines.empty())
    {
        driver->SetRenderState(0, 1);
        driver->SetRenderState(0x20, 0xf);
        driver->SetRenderState(1, 5);
        driver->SetRenderState(0xb, 0);
        driver->SetRenderState(3, 1);
        driver->SetRenderState(4, 0);
        device->SetVertexShader(0);
        device->SetPixelShader(0);
        D3DMatrix m;
        m._43 = 0.0f;
        m._42 = 0.0f;
        m._41 = 0.0f;
        m._34 = 0.0f;
        m._32 = 0.0f;
        m._31 = 0.0f;
        m._24 = 0.0f;
        m._23 = 0.0f;
        m._21 = 0.0f;
        m._14 = 0.0f;
        m._13 = 0.0f;
        m._12 = 0.0f;
        m._44 = 1.0f;
        m._33 = 1.0f;
        m._22 = 1.0f;
        m._11 = 1.0f;
        device->SetTransform(D3DTS_WORLD, (D3DMATRIX *)&m);
        ((IDirect3DDevice9 *)device)->SetFVF(2);
        for (unsigned int i = 0; i < debugLines.size(); ++i)
        {
            D3DDriver::DebugLine *line = &debugLines[i];
            LinePair v;
            v.a = line->from3;
            v.b = line->to3;
            D3DMATERIAL9 material;
            material.Diffuse.r = 0.0f;
            material.Diffuse.g = 0.0f;
            material.Diffuse.b = 0.0f;
            material.Diffuse.a = 0.0f;
            material.Ambient.r = 0.0f;
            material.Ambient.g = 0.0f;
            material.Ambient.b = 0.0f;
            material.Ambient.a = 0.0f;
            material.Specular.r = 0.0f;
            material.Specular.g = 0.0f;
            material.Specular.b = 0.0f;
            material.Specular.a = 0.0f;
            material.Emissive.r = *(float *)&line->color.x;
            material.Emissive.g = *(float *)&line->color.y;
            material.Emissive.b = *(float *)&line->color.z;
            material.Emissive.a = 1.0f;
            material.Power = 0.0f;
            ((IDirect3DDevice9 *)device)->SetMaterial(&material);
            driver->stateCache.DrawPrimitiveUP(2, 1, &v, 0xc);
        }
        debugLines.Clear(false);
    }
}

// From src/World/0x00878740_D3DDriver_D3DUmbraRenderer_DrawLine.cpp
// FUNCTION: 0x00878740
void D3DDriver::D3DUmbraRenderer::DrawLine(void *from, void *to, void *color)
{
    Vec4 tmp;
    __declspec(align(16)) DebugLine line;
    *(float *)&line.c0 = 0.0f;
    *(float *)&line.c1 = 0.0f;
    *(float *)&line.c2 = 0.0f;
    *(float *)&line.c3 = 0.0f;
    tmp.x = ((float *)from)[0];
    tmp.y = ((float *)from)[1];
    tmp.z = ((float *)from)[2];
    tmp.w = 1.0f;
    ((Math::VectorUA4f *)&line.from)->Math::VectorUA4f::VectorUA4f(&tmp);
    tmp.x = ((float *)to)[0];
    tmp.y = ((float *)to)[1];
    tmp.z = ((float *)to)[2];
    tmp.w = 1.0f;
    ((Math::VectorUA4f *)&line.to)->Math::VectorUA4f::VectorUA4f(&tmp);
    line.c0 = ((unsigned *)color)[0];
    line.c1 = ((unsigned *)color)[1];
    line.c2 = ((unsigned *)color)[2];
    line.c3 = ((unsigned *)color)[3];
    debugLines.push_back(line);
}

// From src/World/0x008787F0_D3DDriver_D3DUmbraRenderer_RecreateQueries.cpp
// FUNCTION: 0x008787F0
void D3DDriver::D3DUmbraRenderer::RecreateQueries(int unused)
{
    ECBase::ECDynArray<unsigned int> keys;
    ECBase::ECHashMap<unsigned int, void *>::Cursor position = queries.First();
    while (position.second)
    {
        keys.push_back(queries.GetKey(position));
        queries.Next(position);
    }
    for (unsigned int i = 0; i < keys.size(); ++i)
        CreateQuery(keys[i]);
    CreatePositionVertexDeclaration();
}

// From src/World/0x00878F90_D3DDriver_D3DUmbraRenderer_D3DUmbraRenderer.cpp
// FUNCTION: 0x00878F90
D3DDriver::D3DUmbraRenderer::D3DUmbraRenderer(void *device, void *driver)
    : device((IDirect3DDevice9 *)device), vertexDeclaration(0), debugLines(0)
{
    D3DGraphicsDriverManager *mgr = D3DGraphicsDriverManager::Get();
    GfxObj *obj = mgr->a7();
    this->driver = obj->h7();
    CreatePositionVertexDeclaration();
}

// From src/World/0x00879040_D3DDriver_D3DUmbraRenderer_CreateQuery.cpp
// FUNCTION: 0x00879040
bool D3DDriver::D3DUmbraRenderer::CreateQuery(unsigned int key)
{
    typedef int(__stdcall * Fn)(void *self, unsigned int type, unsigned int *out);
    unsigned int out = 0;
    void *dev = this->device;
    void **vtbl = *(void ***)dev;
    int hr = ((Fn)vtbl[0x1d8 / 4])(dev, 9, &out);
    if (hr >= 0)
    {
        void **slot = (void **)&this->queries[key];
        *slot = (void *)out;
        return true;
    }
    return false;
}

// From src/World/0x00879090_D3DDriver_D3DUmbraRenderer_BeginQuery.cpp
// FUNCTION: 0x00879090
void D3DDriver::D3DUmbraRenderer::BeginQuery(unsigned int key)
{
    void **slot = (void **)&this->queries[key];
    void *obj = *slot;
    void **vtbl = *(void ***)obj;
    typedef void(__stdcall * Method)(void *self, int arg);
    ((Method)vtbl[6])(obj, 2);
}

// From src/World/0x008790B0_D3DDriver_D3DUmbraRenderer_EndQuery.cpp
// FUNCTION: 0x008790B0
int D3DDriver::D3DUmbraRenderer::EndQuery(unsigned int key)
{
    Renderer::IRenderObject *obj = (Renderer::IRenderObject *)queries[key];
    return obj->slot6(1);
}

// From src/World/0x008790D0_D3DDriver_D3DUmbraRenderer_GetQueryResult.cpp
// FUNCTION: 0x008790D0
bool D3DDriver::D3DUmbraRenderer::GetQueryResult(unsigned int key, void *data, bool flush)
{
    typedef int(__stdcall * Fn)(void *self, void *data, unsigned int size, int wait);
    void *q = this->queries[key];
    void *d = data;
    int wait = flush != 0;
    int r;
    do
    {
        void **vtbl = *(void ***)q;
        Fn fn = (Fn)vtbl[7];
        r = fn(q, d, 4, wait);
        if (r != 1)
            break;
    } while (flush == 1);
    return r == 0;
}

// From src/World/0x00879120_D3DDriver_D3DUmbraRenderer_DestroyQuery.cpp
// FUNCTION: 0x00879120
void D3DDriver::D3DUmbraRenderer::DestroyQuery(unsigned int key)
{
    void **slot = (void **)&this->queries[key];
    void *obj = *slot;
    void **vtbl = *(void ***)obj;
    typedef void(__stdcall * Method)(void *self);
    ((Method)vtbl[2])(obj);
    this->queries.erase(key);
}
