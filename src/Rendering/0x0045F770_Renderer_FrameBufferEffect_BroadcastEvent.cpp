// The two layout headers supply distinct VC8 string stand-ins.
#define wstring FrameBufferResourceWString
#include "Renderer/FrameBufferResource.h"  // verified class header (tools/adopt.py)
#undef wstring
#define wstring NamedMapWString
#define _Tree NamedMapTree
#include "NamedWStringMap.h"  // verified class header (tools/adopt.py)
#undef _Tree
#undef wstring
#include "std/_Tree/const_iterator.h"  // verified class header (tools/adopt.py)

namespace {
struct ResourceIterator {
    DAO_WStringMultimapTree::const_iterator it;
    bool valid;
};

__forceinline std::multimap<std::wstring, void*>& ResourceMap(NamedWStringMap& resources) {
    return reinterpret_cast<std::multimap<std::wstring, void*>&>(resources.map);
}

__forceinline void Begin(NamedWStringMap& resources, ResourceIterator& i) {
    if (ResourceMap(resources).size() != 0) {
        i.it = ResourceMap(resources).begin();
        i.valid = true;
    } else {
        i.valid = false;
    }
}

__forceinline void* const& Value(const NamedWStringMap& resources, const ResourceIterator& i) {
    return i.valid ? i.it->second : resources.defaultValue;
}

__forceinline void Next(NamedWStringMap& resources, ResourceIterator& i) {
    if (i.valid) {
        ++i.it;
        if (i.it == ResourceMap(resources).end()) i.valid = false;
    }
}
}

namespace Renderer {
class FrameBufferEffect {
public:
    void BroadcastEvent(int event);
    int pad0[0x34/4];
    NamedWStringMap resources;
};
}

// FUNCTION: 0x0045F770
void Renderer::FrameBufferEffect::BroadcastEvent(int event) {
    ResourceIterator i;
    for (Begin(resources, i); i.valid; Next(resources, i)) {
        static_cast<FrameBufferResource*>(Value(resources, i))->OnEvent(event);
    }
}
