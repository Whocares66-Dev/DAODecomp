#include "ToggleFullScreenGUIMessage.h"  // verified class header (tools/adopt.py)
unsigned int Crc32Wide(void* data, int length);

// The registry stores length and capacity after the string storage.
class RegistryName : public std::wstring {
public:
    int length;
    unsigned int capacity;
    std::wstring& FUN_004c2ab0(const std::wstring& other);
};

namespace Messages {
class MessageFactoryEntry {
public:
    void* (*create)();
    std::wstring name;
    int length;
    unsigned int capacity;
    int flag;
    MessageFactoryEntry(void* (*c)(), const std::wstring& n) : create(c), name(n) {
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

// FUNCTION: 0x00785460
template<class T> void MessageFactoryRegistry::RegisterText(const std::wstring& name)
{
    const RegistryName& stored = reinterpret_cast<const RegistryName&>(name);
    int len = stored.length;
    const void* data = (stored.capacity >= 8) ? (const void*)name.raw[1] : (const void*)&name.raw[1];
    unsigned int key = Crc32Wide((void*)data, len);
    Messages::MessageFactoryEntry entry(T::Create, name);
    Messages::MessageFactoryEntry& slot = entries[key];
    slot.create = entry.create;
    reinterpret_cast<RegistryName&>(slot.name).FUN_004c2ab0(entry.name);
    slot.flag = entry.flag;
}

template void MessageFactoryRegistry::RegisterText<ToggleFullScreenGUIMessage>(const std::wstring& name);
