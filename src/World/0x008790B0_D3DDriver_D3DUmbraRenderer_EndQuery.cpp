#include <windows.h>

namespace stdext {
template<class K, class V>
struct hash_map {
    void** operator[](const K& key);
};
}

namespace Renderer {
struct IRenderObject {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual int __stdcall slot6(int arg) = 0;
};
}

namespace D3DDriver {
struct D3DUmbraRenderer {
    char pad0[0xc];
    stdext::hash_map<unsigned int, void*> queries;
    int EndQuery(unsigned int key);
};
}

// FUNCTION: 0x008790B0
int D3DDriver::D3DUmbraRenderer::EndQuery(unsigned int key)
{
    Renderer::IRenderObject* obj = (Renderer::IRenderObject*)*queries[key];
    return obj->slot6(1);
}
