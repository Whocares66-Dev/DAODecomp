#include <windows.h>
#include "LoadModuleSkipUnauthorizedMessage.h"  // verified class header (tools/adopt.py)

namespace std {
class wstring {
public:
    wstring(const wstring& other);
    ~wstring();
    void operator=(const wstring& other);
    int unk0;
    union {
        int buf[4];
        wchar_t* ptr;
    } u;
    int size;
    unsigned int capacity;
};
}

unsigned int Crc32Wide(void* data, int length);

namespace Messages {
class MessageFactoryEntry {
public:
    MessageFactoryEntry(void* c, const std::wstring& n) : create(c), name(n) { flags = 0; }
    ~MessageFactoryEntry();
    void* create;
    std::wstring name;
    int flags;
};
}

namespace stdext {
template<class K, class V> class hash_map {
public:
    V& operator[](const K& key);
};
}

class MessageFactoryRegistry {
public:
    template<class T> void RegisterText(const std::wstring& name);
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> map;
};



// FUNCTION: 0x005DC2C0
template<class T>
void MessageFactoryRegistry::RegisterText(const std::wstring& name)
{
    int len = name.size;
    void* data = name.capacity >= 8 ? (void*)name.u.ptr : (void*)name.u.buf;
    unsigned int key = Crc32Wide(data, len);
    Messages::MessageFactoryEntry tmp(T::Create, name);
    Messages::MessageFactoryEntry& e = map[key];
    e.create = tmp.create;
    e.name = tmp.name;
    e.flags = tmp.flags;
}

void Instantiate(MessageFactoryRegistry* r, const std::wstring& n) {
    r->RegisterText<LoadModuleSkipUnauthorizedMessage>(n);
}
