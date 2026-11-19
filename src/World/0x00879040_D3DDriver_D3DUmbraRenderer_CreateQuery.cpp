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
    virtual void GetQueryResult();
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

// FUNCTION: 0x00879040
bool D3DDriver::D3DUmbraRenderer::CreateQuery(unsigned int key)
{
    typedef int (__stdcall *Fn)(void* self, unsigned int type, unsigned int* out);
    unsigned int out = 0;
    void* dev = this->device;
    void** vtbl = *(void***)dev;
    int hr = ((Fn)vtbl[0x1d8 / 4])(dev, 9, &out);
    if (hr >= 0) {
        void** slot = (void**)this->queries[key];
        *slot = (void*)out;
        return true;
    }
    return false;
}
