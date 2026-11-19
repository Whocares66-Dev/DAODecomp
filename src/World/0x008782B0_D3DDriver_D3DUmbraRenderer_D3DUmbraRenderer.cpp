#include <windows.h>

void operator_delete(void* p) throw();

namespace std {
template<class T> struct list {
    int pad[4];
    void _Tidy() throw();
};
template<class T> struct vector {
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Renderer {
class IUmbraRenderer {
public:
    virtual ~IUmbraRenderer() {}
    virtual bool CreateQuery(unsigned int key) = 0;
    virtual void DestroyQuery(unsigned int key) = 0;
    virtual void BeginQuery(unsigned int key) = 0;
    virtual int EndQuery(unsigned int key) = 0;
    virtual bool GetQueryResult(unsigned int key, void* data, bool flush) = 0;
    virtual void BeginBatch() = 0;
    virtual void EndBatch() = 0;
    virtual void DrawQuery(void* query) = 0;
    virtual void SetCamera(void* unused, void* projection, void* eye, void* target, void* up) = 0;
    virtual void DrawLine(void* from, void* to, void* color) = 0;
    virtual void FlushLines() = 0;
};
}

namespace D3DDriver {
struct QueryMap {
    char pad0[4];
    std::list<int> queriesList;
    void* queryFirst;
    void* queryLast;
    void* queryEnd;
    char pad1[0x10];
    ~QueryMap() throw() {
        if (queryFirst != 0) {
            operator_delete(queryFirst);
        }
        queryFirst = 0;
        queryLast = 0;
        queryEnd = 0;
        queriesList._Tidy();
    }
};

class D3DUmbraRenderer : public Renderer::IUmbraRenderer {
public:
    virtual ~D3DUmbraRenderer();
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

    void ReleaseResources(int a1);

    void* device;
    void* vertexDeclaration;
    QueryMap queries;
    std::vector<void*> debugLines;
    char pad2[0x70 - 0x4c];
};
}

// FUNCTION: 0x008782B0
D3DDriver::D3DUmbraRenderer::~D3DUmbraRenderer()
{
    ReleaseResources((int)device);
}
