#include "SetOfferSeenMessage.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    wstring(const wstring& s);
    wstring();
    ~wstring();
    wstring& operator=(const wstring& s);
    int unk0;
    union {
        int buf[4];
        void* ptr;
    } storage;
    unsigned size;
    unsigned capacity;
};
}

unsigned int Crc32Wide(void* data, int length);

namespace stdext {
template<class K, class V> class hash_map {
public:
    V* operator[](const K* key);
};
}

namespace Messages {
class MessageFactoryEntry {
public:
    MessageFactoryEntry(void* c, const std::wstring& n) : create(c), name(n), unk20(0) {}
    ~MessageFactoryEntry();
    void* create;
    std::wstring name;
    int unk20;
};
}



class MessageFactoryRegistry {
public:
    static MessageFactoryRegistry* Get();
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> entries;
    template<class T> void RegisterText(const std::wstring& name);
};

// FUNCTION: 0x004B4B80
template<class T> void MessageFactoryRegistry::RegisterText(const std::wstring& name)
{
    int size = name.size;
    void* data = name.capacity >= 8 ? (void*)name.storage.ptr : (void*)&name.storage;
    unsigned key = Crc32Wide(data, size);
    Messages::MessageFactoryEntry local(T::Create, name);
    Messages::MessageFactoryEntry* e = entries[&key];
    e->create = local.create;
    e->name = local.name;
    e->unk20 = local.unk20;
}

void Instantiate(MessageFactoryRegistry* r, const std::wstring& n) {
    r->RegisterText<SetOfferSeenMessage>(n);
}
