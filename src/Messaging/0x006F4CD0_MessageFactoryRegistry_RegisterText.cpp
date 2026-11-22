// Candidate for 0x006F4CD0 MessageFactoryRegistry::RegisterText<SetActiveQuestMessage>.

#include "SetActiveQuestMessage.h"  // verified class header (tools/adopt.py)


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
    V& operator[](const K& key);
};
}

class MessageFactoryRegistry {
public:
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> entries;
    template<class T> void RegisterText(const std::wstring& name);
};


// FUNCTION: 0x006F4CD0
template<class T> void MessageFactoryRegistry::RegisterText(const std::wstring& name)
{
    int len = *(const int*)((const unsigned char*)&name + 0x14);
    const void* data = *(const unsigned int*)((const unsigned char*)&name + 0x18) >= 8 ? *(void* const*)((const unsigned char*)&name + 4) : (const void*)((const unsigned char*)&name + 4);
    unsigned int key = Crc32Wide((void*)data, len);
    Messages::MessageFactoryEntry entry(T::Create, name);
    Messages::MessageFactoryEntry& slot = entries[key];
    slot.create = entry.create;
    std::wstring& (std::wstring::*assign)(const std::wstring&) = &std::wstring::operator=;
    (slot.name.*assign)(entry.name);
    slot.flags = entry.flags;
}

template void MessageFactoryRegistry::RegisterText<SetActiveQuestMessage>(const std::wstring& name);





