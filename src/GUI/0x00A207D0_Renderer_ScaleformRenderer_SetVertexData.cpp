// Candidate for 0x00A207D0 Renderer::ScaleformRenderer::SetVertexData.

extern bool DAT_00C4BDE4;
void* operator_new(unsigned int size);

namespace Renderer {

class GDynamicVertexStream {
public:
    char pad0[0x2C];
    void SetVertexData(void* vertices, int count, int format);
};

class ScaleformRenderer;

struct VertexHandle {
    int buffer;
    int unk4;
    int unk8;
    int unkC;
    VertexHandle(int b) { unk8 = 0; buffer = b; unk4 = 0; }
};

struct CachedData {
    ScaleformRenderer* renderer;
    void* data;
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
    class Device {
    public:
        virtual void slot0();  virtual void slot1();  virtual void slot2();  virtual void slot3();
        virtual void slot4();  virtual void slot5();  virtual void slot6();  virtual void slot7();
        virtual void slot8();  virtual void slot9();  virtual void slot10(); virtual void slot11();
        virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
        virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
        virtual void slot20();
        virtual int slot21(void* a, int b, int c, int d, int e, int f);
    };

    virtual ~ScaleformRenderer();
    virtual void slot1();  virtual void slot2();  virtual void slot3();  virtual void slot4();
    virtual void slot5();  virtual void slot6();  virtual void slot7();  virtual void slot8();
    virtual void slot9();  virtual void slot10(); virtual void slot11(); virtual void slot12();
    virtual void slot13();
    virtual void SetVertexData(void* vertices, int count, int format, CacheProvider* cache);
    virtual void SetIndexData();
    virtual void ReleaseCachedData(void* data, int type);

    int pad0[(0x38 - 4) / 4];
    Device* unk38;
    int pad1[(0x23C - 0x3C) / 4];
    GDynamicVertexStream stream;   // 0x23C
    int unk268;                    // 0x268
};

__forceinline void CachedData::ReleaseData()
{
    if (renderer) renderer->ReleaseCachedData(this, 1);
    renderer = 0;
    data = 0;
}

}

// FUNCTION: 0x00A207D0
void Renderer::ScaleformRenderer::SetVertexData(void* vertices, int count, int format, CacheProvider* cache)
{
    unk268 = 0;
    if (DAT_00C4BDE4 && cache && format) {
        int size = format == 3 ? 8 : (format == 4 ? 12 : 4);
        if (!cache->GetCachedData(this)) {
            CachedData* cd = cache->CreateCachedData(this);
            if (cd) {
                int r = unk38->slot21(vertices, size * count, 2, 1, 0, 0);
                if (r) {
                    VertexHandle* h = (VertexHandle*)operator_new(0x10);
                    h->unk8 = 0;
                    h->buffer = r;
                    h->unk4 = 0;
                    cd->data = h;
                }
            }
        }
        CachedData* q = cache->GetCachedData(this);
        if (q && q->data) {
            unk268 = (int)q->data;
        }
    }
    stream.SetVertexData(vertices, count, format);
}
