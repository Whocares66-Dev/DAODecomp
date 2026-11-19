#include <windows.h>

namespace Umbra { namespace Commander {
struct OcclusionQuery;
} }

namespace stdext {
template<class K, class V>
struct hash_map {
    V* operator[](const K& key);
};
}

namespace D3DDriver {
class D3DUmbraRenderer {
public:
    virtual void vf0();
    virtual bool CreateQuery(unsigned int key);
    virtual void DestroyQuery(unsigned int key);
    virtual void BeginQuery(unsigned int key);
    virtual int EndQuery(unsigned int key);
    virtual bool GetQueryResult(unsigned int key, void* data, bool flush);
    virtual void BeginBatch();
    virtual void EndBatch();
    virtual void DrawQuery(Umbra::Commander::OcclusionQuery* query);
    virtual void SetCamera(void* unused, void* projection, void* eye, void* target, void* up);
    virtual void DrawLine(void* from, void* to, void* color);
    virtual void FlushLines();

    void* device;
    void* vertexDeclaration;
    stdext::hash_map<unsigned int, void*> queries;
};
}

// FUNCTION: 0x008790D0
bool D3DDriver::D3DUmbraRenderer::GetQueryResult(unsigned int key, void* data, bool flush)
{
    typedef int (__stdcall *Fn)(void* self, void* data, unsigned int size, int wait);
    void* q = *this->queries[key];
    void* d = data;
    int wait = flush != 0;
    int r;
    do {
        void** vtbl = *(void***)q;
        Fn fn = (Fn)vtbl[7];
        r = fn(q, d, 4, wait);
        if (r != 1) break;
    } while (flush == 1);
    return r == 0;
}
