#include <windows.h>
#include <hash_map>

namespace D3DDriver {
struct D3DGraphicsDriver;

#define V7(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); virtual void n##5(); virtual void n##6();

struct GfxObj {
    V7(a) virtual void a7();
    V7(b) virtual void b7();
    V7(c) virtual void c7();
    V7(d) virtual void d7();
    V7(e) virtual void e7();
    V7(f) virtual void f7();
    V7(g) virtual void g7();
    V7(h) virtual D3DGraphicsDriver* h7();
};

struct D3DGraphicsDriverManager {
    static D3DGraphicsDriverManager* Get();
    V7(a) virtual GfxObj* a7();
};
}


namespace ECBase {
struct ECHashMap : stdext::hash_map<unsigned int, void*> {
    unsigned int defaultKey;
    void* defaultValue;
    ECHashMap() { defaultKey = 0; defaultValue = 0; }
};
}

namespace Renderer {
class IUmbraRenderer {
public:
    virtual ~IUmbraRenderer();
    virtual bool CreateQuery(unsigned int key);
    virtual void DestroyQuery(unsigned int key);
    virtual void BeginQuery(unsigned int key);
    virtual int EndQuery(unsigned int key);
    virtual bool GetQueryResult(unsigned int key, void* data, bool flush);
    virtual void BeginBatch();
    virtual void EndBatch();
    virtual void DrawQuery(void* query);
    virtual void SetCamera(void* unused, void* projection, void* eye, void* target, void* up);
    virtual void DrawLine(void* from, void* to, void* color);
    virtual void FlushLines();
};
}

namespace D3DDriver {

struct DebugLine {
    float v[6];
};
}

namespace std {
template<> class vector<D3DDriver::DebugLine> {
public:
    vector(unsigned int n);
    void _Tidy();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

namespace D3DDriver {

class D3DUmbraRenderer : public Renderer::IUmbraRenderer {
public:
    D3DUmbraRenderer(void* device, void* driver);
    virtual ~D3DUmbraRenderer() {}
    virtual bool CreateQuery(unsigned int key);
    virtual void DestroyQuery(unsigned int key);
    virtual void BeginQuery(unsigned int key);
    virtual int EndQuery(unsigned int key);
    virtual bool GetQueryResult(unsigned int key, void* data, bool flush);
    virtual void BeginBatch();
    virtual void EndBatch();
    virtual void DrawQuery(void* query);
    virtual void SetCamera(void* unused, void* projection, void* eye, void* target, void* up);
    virtual void DrawLine(void* from, void* to, void* color);
    virtual void FlushLines();

    void CreatePositionVertexDeclaration();

    void* device;                                   // +0x4
    void* vertexDeclaration;                        // +0x8
    ECBase::ECHashMap queries;                      // +0xC
    std::vector<DebugLine> debugLines;              // +0x3C
    D3DGraphicsDriver* driver;                      // +0x4C
    unsigned int savedRenderStates[8];              // +0x50
};

}

// FUNCTION: 0x00878F90
D3DDriver::D3DUmbraRenderer::D3DUmbraRenderer(void* device, void* driver)
    : device(device), vertexDeclaration(0), debugLines(0)
{
    D3DGraphicsDriverManager* mgr = D3DGraphicsDriverManager::Get();
    GfxObj* obj = mgr->a7();
    this->driver = obj->h7();
    CreatePositionVertexDeclaration();
}
