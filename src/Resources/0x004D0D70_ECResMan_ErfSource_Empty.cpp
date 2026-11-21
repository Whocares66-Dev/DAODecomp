// best attempt, score 8 (0 = match), GPT-6.1 Sol (Codex): Score 8: zero bytes differ across all 333 bytes; only two erase callee name checks fail at +0xEF and +0x110. Real VC8 hash_map iterator plus pair cursor, explicit fieldwise saved cursor copy, conditional first cursor and combined resource condition reproduce frame, registers, branches and all instructions; no volatile needed. Earlier unconditional first caused register/padding differences; implicit pair copy changed stack and DWORD bool copy; ==0 changed JBE to JE. Ghidra extent 93 omits continuation; checker correctly recognizes exact 333-byte span. NAME: 0x004D0B30 stdext::hash_map<std::wstring *,?>::erase(iterator) cannot be right because matched src/ThirdParty_STL/0x004D0B30_stdext_hash_map_erase_iterator.cpp proves ECBase::ECHashMap::erase(Cursor*) returns a pair cursor through a hidden pointer, whereas real STL erase takes an iterator by value. Address library name requires correction; declaring this as an STL member would fake the name.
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

    __forceinline Cursor first() {
        Cursor cursor;
        if (!empty()) {
            cursor.first = begin();
            cursor.second = true;
        }
        return cursor;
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
    virtual bool Empty(bool a, bool b);
    int pad8C[12];
    ResourceArray array;
};
}

// FUNCTION: 0x004D0D70
bool ECResMan::ErfSource::Empty(bool a, bool b) {
    bool all = true;
    if (!Lock(true))
        return true;
    if (closed && open) {
        typedef ECBase::ECHashMap<std::wstring*, Resource*, ECBase::ECHashParams<std::wstring*> > Map;
        Map::Cursor old;
        Map::Cursor it = resources.first();
        if (it.second) {
            do {
                Resource* resource = resources.value(it);
                old.first = it.first;
                old.second = it.second;
                resources.next(it);
                if (resource && (resource->unk38 <= 0 || resource->UpdateLoadState() == 1)) {
                    resources.erase(&old);
                    resource->ReplaceBuffer(0, 0, 0);
                } else if (!resource) {
                    resources.erase(&old);
                } else {
                    all = false;
                }
            } while (it.second);
            if (!all)
                goto unlock;
        }
        array.Clear(false);
    }
unlock:
    Unlock();
    return true;
}
