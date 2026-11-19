#include <windows.h>

namespace stdext {
template<class K, class V>
struct hash_map {
    V* operator[](const K& key);
    unsigned int erase(const K& key);
};
}

namespace D3DDriver {
struct D3DUmbraRenderer {
    char pad0[0xc];
    stdext::hash_map<unsigned int, void*> queries;

    void DestroyQuery(unsigned int key);
};
}

// FUNCTION: 0x00879120
void D3DDriver::D3DUmbraRenderer::DestroyQuery(unsigned int key)
{
    void** slot = (void**)this->queries[key];
    void* obj = *slot;
    void** vtbl = *(void***)obj;
    typedef void (__stdcall *Method)(void* self);
    ((Method)vtbl[2])(obj);
    this->queries.erase(key);
}
