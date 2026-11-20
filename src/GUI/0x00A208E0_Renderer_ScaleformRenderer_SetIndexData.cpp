extern bool DAT_00C4BDE4;

namespace Graphics {
class D3DIndexStreamDriver;
class GraphicsDriver {
public:
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
    virtual void slot20(); virtual void slot21();
    virtual D3DIndexStreamDriver* CreateIndexStream(void* indices, int count, int usage, int flags);
};
}

namespace Renderer {
class GDynamicVertexStream {
public:
    int pad0[0x2C / 4];
    void SetIndexData(void* indices, int count);
};
class ScaleformRenderer;
struct CachedData {
    ScaleformRenderer* renderer;
    Graphics::D3DIndexStreamDriver* data;
    __forceinline void ReleaseData();
};
struct CacheProvider {
    CachedData* pData;
    bool discardSharedData;
    __forceinline CachedData* GetCachedData(ScaleformRenderer* r) {
        if (r == pData->renderer && pData) return pData;
        return 0;
    }
    __forceinline CachedData* CreateCachedData(ScaleformRenderer* r) {
        if (pData->renderer != r) pData->ReleaseData();
        pData->renderer = r;
        CachedData* d = pData;
        discardSharedData = 0;
        return d;
    }
};
class ScaleformRenderer {
public:
    virtual ~ScaleformRenderer();
    virtual void slot1(); virtual void slot2(); virtual void slot3(); virtual void slot4();
    virtual void slot5(); virtual void slot6(); virtual void slot7(); virtual void slot8();
    virtual void slot9(); virtual void slot10(); virtual void slot11(); virtual void slot12();
    virtual void slot13(); virtual void slot14();
    virtual void SetIndexData(void* indices, int count, int format, CacheProvider* cache);
    virtual void ReleaseCachedData(void* data, int type);
    int pad0[(0x38 - 4) / 4];
    Graphics::GraphicsDriver* driver;
    int pad1[(0x23C - 0x3C) / 4];
    GDynamicVertexStream stream;
    int unk268;
    Graphics::D3DIndexStreamDriver* unk26C;
};
__forceinline void CachedData::ReleaseData() {
    if (renderer) renderer->ReleaseCachedData(this, 2);
    renderer = 0;
    data = 0;
}
}

// FUNCTION: 0x00A208E0
void Renderer::ScaleformRenderer::SetIndexData(void* indices, int count, int format, CacheProvider* cache)
{
    if (format != 1) return;
    unk26C = 0;
    if (DAT_00C4BDE4 && cache) {
        if (!cache->GetCachedData(this)) {
            CachedData* cd = cache->CreateCachedData(this);
            if (cd) cd->data = driver->CreateIndexStream(indices, count * 2, 2, 0);
        }
        CachedData* q = cache->GetCachedData(this);
        if (q && q->data) unk26C = q->data;
    }
    stream.SetIndexData(indices, count);
}
