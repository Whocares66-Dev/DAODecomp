#include "CharGenSelectRaceMessage.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    int pad0;
    int buf[4];
    int len;
    unsigned int cap;
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

unsigned int Crc32Wide(void* data, int length);



namespace Messages {
class MessageFactoryEntry {
public:
    void* create;
    std::wstring name;
    int flags;
    MessageFactoryEntry(void* c, const std::wstring& n) : create(c), name(n), flags(0) {}
    ~MessageFactoryEntry();
};
}

namespace stdext {
template<class K, class V> class hash_map {
public:
    V* operator[](const K* key);
};
}

class MessageFactoryRegistry {
public:
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> entries;
    template<class T> void RegisterText(const std::wstring* name);
};

// FUNCTION: 0x0073A820
template<class T> void MessageFactoryRegistry::RegisterText(const std::wstring* name)
{
    int length = name->len;
    unsigned int key = Crc32Wide(name->cap >= 8 ? (void*)name->buf[0] : (void*)&name->buf[0], length);
    Messages::MessageFactoryEntry entry(T::Create, *name);
    Messages::MessageFactoryEntry* slot = entries[&key];
    slot->create = entry.create;
    slot->name = entry.name;
    slot->flags = entry.flags;
}

template void MessageFactoryRegistry::RegisterText<CharGenSelectRaceMessage>(const std::wstring* name);
