#include <hash_map>
#include "ECResMan/ResourceSource.h"  // verified class header (tools/adopt.py)
namespace ECBase {
template<class T> class ECDynArray {
public:
    static char s_default;
};
class ECString;
}

namespace ECResMan {
class ResMan {
public:
    void NoOp_4(void* name);
    bool ReleaseSource(void* param_1);
    void UnregisterRimsOfSource(void* source);
};

ResMan* __cdecl Manager();

struct DirEntry {
    char pad[0x1c];
};

__forceinline ECBase::ECString* const& NextKey(ResourceMap& map, ResourceMap::Cursor& p) {
    ResourceMap::Cursor old(p.first, p.second);
    if (p.second) {
        ++p.first;
        if (p.first == map.end())
            p.second = false;
        return old.first->first;
    }
    return map.defaultKey;
}
class DirectorySource : public ResourceSource {
public:
    virtual bool Remove(void* name);
    char pad8C[0x98 - 0x8C];
    DirEntry* first98;
    DirEntry* last9C;
    void ReleaseChildren();
    bool Scan(void* skip);
    void Rescan();
};
}

void ECResMan::DirectorySource::ReleaseChildren()
{
    unsigned int count = (first98 == 0) ? 0 : (unsigned int)(last9C - first98);
    for (unsigned int i = 0; i < count; ++i) {
        ECResMan::DirEntry* p;
        if (first98 == 0 || i >= (unsigned int)(last9C - first98)) {
            p = (DirEntry*)&ECBase::ECDynArray<ECBase::ECString>::s_default;
        } else {
            p = (*(DirEntry* volatile*)&first98) + i;
        }
        Manager()->ReleaseSource(p);
    }
    Manager()->UnregisterRimsOfSource(this);
}

// FUNCTION: 0x004CFB80
void ECResMan::DirectorySource::Rescan()
{
    ReleaseChildren();
    if (!map.empty()) {
        ResourceMap::Cursor pos(map.begin(), true);
        do {
            ECBase::ECString* name = NextKey(map, pos);
            Manager()->NoOp_4(name);
            Remove(name);
        } while (pos.second);
    }
    Scan(0);
}



