#include <map>

namespace std {
struct wstring_ext {
    int pad[7];
    ~wstring_ext();
};
}

struct Obj {
    int unk0;
    std::wstring_ext text;
};
typedef std::map<int, Obj*> ObjMap;

struct ObjMapEntryGuard {
    ObjMap::iterator it;
    bool active;
};

struct ObjMapOwner {
    ObjMap map;
    void Release(ObjMapEntryGuard& g);
};

// FUNCTION: 0x0062BCA0
void ObjMapOwner::Release(ObjMapEntryGuard& g)
{
    if (g.active) {
        delete g.it->second;
        map.erase(g.it);
        g.active = false;
    }
}
