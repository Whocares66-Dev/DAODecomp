#include <windows.h>

namespace stdext {
template<class K, class V>
struct hash_map {
    V* operator[](const K& key);
};
}

namespace D3DDriver {
struct D3DUmbraRenderer {
    char pad0[0xc];
    stdext::hash_map<unsigned int, void*> queries;

    void BeginQuery(unsigned int key);
};
}

// FUNCTION: 0x00879090
void D3DDriver::D3DUmbraRenderer::BeginQuery(unsigned int key)
{
    void** slot = (void**)this->queries[key];
    void* obj = *slot;
    void** vtbl = *(void***)obj;
    typedef void (__stdcall *Method)(void* self, int arg);
    ((Method)vtbl[6])(obj, 2);
}
