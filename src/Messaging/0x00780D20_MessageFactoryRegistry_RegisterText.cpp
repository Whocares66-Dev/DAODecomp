#include "SelectPartyMemberIndexMessage.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    int unk0;
    void* p4;
    int unk8[3];
    int len14;
    unsigned int cap18;
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace stdext {
template<class K, class V>
class hash_map {
public:
    V* operator[](const K* key);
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

class MessageFactoryRegistry {
public:
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> entries;
    template<class T> void RegisterText(const std::wstring& name);
};

// FUNCTION: 0x00780D20
template<class T> void MessageFactoryRegistry::RegisterText(const std::wstring& name)
{
    int len = name.len14;
    unsigned int key = Crc32Wide(name.cap18 >= 8 ? name.p4 : (void*)&name.p4, len);
    Messages::MessageFactoryEntry entry(T::Create, name);
    Messages::MessageFactoryEntry* slot = entries[&key];
    slot->create = entry.create;
    slot->name = entry.name;
    slot->flags = entry.flags;
}

template void MessageFactoryRegistry::RegisterText<SelectPartyMemberIndexMessage>(const std::wstring& name);
