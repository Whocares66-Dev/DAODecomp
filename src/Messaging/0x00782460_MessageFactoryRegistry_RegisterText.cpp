#include "MarkCodexAsReadMessage.h"  // verified class header (tools/adopt.py)


unsigned int Crc32Wide(void* data, int length);

namespace Messages {
class MessageFactoryEntry {
public:
    void* create;
    std::wstring name;
    unsigned char namePadding0, namePadding1, namePadding2;
    int nameStorage0, nameStorage1, nameStorage2, nameStorage3, nameStorage4, nameStorage5;
    int flag;
    MessageFactoryEntry(void* c, const std::wstring& n) : create(c), name(n) {
        flag = 0;
    }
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

// FUNCTION: 0x00782460
template<class T> void MessageFactoryRegistry::RegisterText(const std::wstring& name)
{
    int len = *reinterpret_cast<const int*>(reinterpret_cast<const char*>(&name) + 0x14);
    const void* data = (*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(&name) + 0x18) >= 8) ? *reinterpret_cast<void* const*>(reinterpret_cast<const char*>(&name) + 4) : (const void*)(reinterpret_cast<const char*>(&name) + 4);
    unsigned int key = Crc32Wide((void*)data, len);
    Messages::MessageFactoryEntry entry(T::Create, name);
    Messages::MessageFactoryEntry& slot = entries[key];
    slot.create = entry.create;
    std::wstring& (std::wstring::*assign)(const std::wstring&) = &std::wstring::operator=;
    (slot.name.*assign)(entry.name);
    slot.flag = entry.flag;
}

template void MessageFactoryRegistry::RegisterText<MarkCodexAsReadMessage>(const std::wstring& name);




