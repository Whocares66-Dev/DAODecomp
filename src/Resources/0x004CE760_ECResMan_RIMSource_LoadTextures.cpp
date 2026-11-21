namespace std {
struct wstring {
    int pad[7];
    ~wstring();
};
}

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
void __cdecl operator_delete(void*);
void __cdecl _invalid_parameter_noinfo();

class Resource {
public:
    void* GetBuffer();
    char pad0[0x28];
    int offset;
    int unk2C;
    int length;
};

namespace ECBase {
struct ECString : std::wstring {
    bool operator==(const ECString& other) const;
};

template<class K, class V> struct ECList {
    struct Node {
        Node* next;
        Node* prev;
        K key;
        V value;
    };
    struct Head {
        int unk0;
        Node* sentinel;
    };
    struct Iterator {
        Head* owner;
        Node* pos;
        bool valid;
        Iterator() : owner(0), pos(0), valid(false) {}
        __forceinline Node& checked() const {
            if (!owner) _invalid_parameter_noinfo();
            if (pos == owner->sentinel) _invalid_parameter_noinfo();
            return *pos;
        }
    };
    int unk0;
    Head head;
    unsigned count;
    int unk10[6];
    K defaultKey;
    V defaultValue;
    int unk30[4];
    void FUN_004CD5E0(Iterator& it);
    void Advance(Iterator& it);
    __forceinline const K& key(const Iterator& it) const {
        if (it.valid) return it.checked().key;
        return defaultKey;
    }
};
}
class Core {
public:
    template<class V, class Iter> V& InsertedValue(Iter& it);
};

class TexManager {
public:
    static void PreloadTexture(void* resource, void* data, int size);
};

extern ECBase::ECString g_ddsExtension;

namespace ECResMan {
ECBase::ECString GetFileExtension(std::wstring* path);
typedef ECBase::ECList<std::wstring*, Resource*> ResourceList;
class ResourceSource {
public:
    bool Lock(bool block);
    bool Unlock();
    char pad0[0x20];
    ResourceList list;
};
class ErfSource : public ResourceSource {
public:
    bool OpenFile();
};
class RIMSource : public ErfSource {
public:
    bool ReadBlock();
    bool Inflate();
    void LoadTextures();
    char pad60[0xe8 - 0x60];
    char* ptrE8;
    char padEC[0x100 - 0xec];
    int unk100;
    char pad104[0x10c - 0x104];
    unsigned char unk10C;
};
}

template<class K, class V>
__declspec(noinline) void ECBase::ECList<K,V>::FUN_004CD5E0(Iterator& it) {
    if (!count) {
        it.valid = false;
        return;
    }
    it.owner = &head;
    it.pos = head.sentinel->next;
    it.valid = true;
}
template<class K, class V>
__declspec(noinline) void ECBase::ECList<K,V>::Advance(Iterator& it) {
    if (it.valid) {
        if (!it.owner) _invalid_parameter_noinfo();
        if (it.pos == it.owner->sentinel) _invalid_parameter_noinfo();
        it.pos = it.pos->next;
        Node* end = head.sentinel;
        if (!it.owner || it.owner != &head) _invalid_parameter_noinfo();
        if (it.pos == end) it.valid = false;
    }
}
template<class V, class Iter>
__declspec(noinline) V& Core::InsertedValue(Iter& it) {
    if (it.valid) {
        if (!it.owner) _invalid_parameter_noinfo();
        if (it.pos == it.owner->sentinel) _invalid_parameter_noinfo();
        return it.pos->value;
    }
    return *reinterpret_cast<V*>(reinterpret_cast<char*>(this) + 0x2c);
}


// FUNCTION: 0x004CE760
void ECResMan::RIMSource::LoadTextures()
{
    if ((unk10C & 0x10) == 0 || !Lock(false)) return;
    if (OpenFile() == true) {
        if (ReadBlock() == true && Inflate() == true) {
            ResourceList::Iterator it;
            list.FUN_004CD5E0(it);
            while (it.valid) {
                std::wstring* path = list.key(it);
                _ReadWriteBarrier();
                if (GetFileExtension(path) == g_ddsExtension) {
                    Resource* r = reinterpret_cast<Core*>(&list)->InsertedValue<Resource*>(it);
                    if (r) {
                        void* buf = r->GetBuffer();
                        if (buf) {
                            char* data = ptrE8 - unk100 + r->offset;
                            TexManager::PreloadTexture(buf, data, r->length);
                        }
                    }
                }
                list.Advance(it);
            }
        }
        operator_delete(ptrE8);
        ptrE8 = 0;
    }
    Unlock();
}
