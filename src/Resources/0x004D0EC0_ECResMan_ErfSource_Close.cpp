#include <string>
#include <hash_map>
#include <utility>

class Resource {
public:
    int UpdateLoadState();
    unsigned char ReplaceBuffer(unsigned int length, unsigned int fileSize, void* newBytes);
    int pad0[14];
    unsigned short unk38;
};

class ResourceArray {
public:
    void Clear(bool destroy);
};

namespace ECBase {
template<class K> struct ECHashParams {};

template<class K, class V, class P>
struct ECHashMap : stdext::hash_map<K, V> {
    typedef stdext::hash_map<K, V> Base;
    typedef std::pair<typename Base::iterator, bool> Cursor;

    // 0x004D0B30: the matched callee proves this engine cursor overload.
    // The address library still labels it as stdext::hash_map::erase(iterator).
    Cursor erase(Cursor* input);
    void Previous(Cursor* input);

    __forceinline void last(Cursor& cursor) {
        cursor.second = false;
        if (!empty()) { cursor.first = end(); cursor.second = true; }
    }

    __forceinline V& value(Cursor& cursor) {
        return cursor.second ? cursor.first->second : unk2C;
    }

    __forceinline void next(Cursor& cursor) {
        if (cursor.second) {
            ++cursor.first;
            if (cursor.first == end())
                cursor.second = false;
        }
    }

    __forceinline void previous(Cursor& cursor) {
        if (cursor.second) {
            if (cursor.first == begin()) cursor.second = false;
            else --cursor.first;
        }
    }
    int unk28;
    V unk2C;
};
}

namespace ECResMan {
class ResourceSource {
public:
    virtual ~ResourceSource();
    bool Lock(bool block);
    bool Unlock();

    int pad4[7];
    ECBase::ECHashMap<std::wstring*, Resource*, ECBase::ECHashParams<std::wstring*> > resources;
    int pad50[6];
    bool closed;
    bool open;
    char pad6A[0x8c - 0x6a];
};

class ErfSource : public ResourceSource {
public:
    void Close();
    int pad8C[12];
    ResourceArray array;
};
}

namespace ECBase {
template<class K, class V, class P>
void ECHashMap<K,V,P>::Previous(Cursor* input) {
    if (input->second) {
        if (input->first == Base::begin()) { input->second = false; return; }
        --input->first;
    }
}
}
// FUNCTION: 0x004D0EC0
void ECResMan::ErfSource::Close() {
    closed = true;
    bool all = true;
    typedef ECBase::ECHashMap<std::wstring*, Resource*, ECBase::ECHashParams<std::wstring*> > Map;
    Map::Cursor it;
    Map::Cursor old;
    resources.last(it);
    resources.Previous(&it);
    if (it.second) {
        do {
            Resource* resource = resources.value(it);
            if (resource) {
                int canDelete = 1;
                if (resource->unk38 > 0) canDelete = resource->UpdateLoadState();
                if (canDelete == 1) {
                    old.first = it.first;
                    old.second = it.second;
                    resources.previous(it);
                    resources.erase(&old);
                    resource->ReplaceBuffer(0, 0, 0);
                } else {
                    resources.previous(it);
                    all = false;
                }
            }
        } while (it.second);
        if (!all) return;
    }
    array.Clear(false);
}
