#include "ECResMan/ResourceSource.h"

// ResourceSource.h omits this separately compiled member.
#pragma warning(push)
#pragma warning(disable: 4483)
extern "C" void __cdecl __identifier("?ReplaceBuffer@Resource@@QAEEIIPAX@Z")();
static __forceinline void ClearResourceBuffer(Resource* resource) {
    typedef unsigned char (__thiscall *ReplaceBufferMethod)(Resource*, unsigned int, unsigned int, void*);
    reinterpret_cast<ReplaceBufferMethod>(&__identifier("?ReplaceBuffer@Resource@@QAEEIIPAX@Z"))(resource, 0, 0, 0);
}
#pragma warning(pop)

class ResourceArray {
public:
    void Clear(bool destroy);
};

namespace ECResMan {
class ErfSource : public ResourceSource {
public:
    virtual void Close();
    int pad8C[12];
    ResourceArray array;
};
}

// FUNCTION: 0x004D0EC0
void ECResMan::ErfSource::Close() {
    closed = true;
    bool all = true;

    ResourceMap::Cursor it;
    ResourceMap::Cursor old;
    map.Last(&it);
    if (it.second) {
        do {
            Resource* resource = map.GetValue(it);
            if (resource) {
                int canDelete = 1;
                if (resource->referenceCount > 0) canDelete = resource->UpdateLoadState();
                if (canDelete == 1) {
                    old.first = it.first;
                    old.second = it.second;
                    map.Previous(&it);
                    map.erase(&old);
                    ClearResourceBuffer(resource);
                } else {
                    map.Previous(&it);
                    all = false;
                }
            }
        } while (it.second);
        if (!all) return;
    }
    array.Clear(false);
}
