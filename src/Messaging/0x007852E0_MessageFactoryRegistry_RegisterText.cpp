#include <windows.h>
#include "SetFullScreenGUIMessage.h"  // verified class header (tools/adopt.py)

unsigned int Crc32Wide(void* data, int length);

namespace Messages {
class MessageFactoryEntry {
public:
    void* (*create)();
    std::wstring name;
    int flag;
    MessageFactoryEntry(void* (*c)(), const std::wstring& n) : create(c), name(n) {
        flag = 0;
    }
    ~MessageFactoryEntry();
};
}

// Integer-backed storage avoids treating the opaque string representation as a local buffer.
class MessageFactoryEntryStorage {
    int data[9];
public:
    __forceinline MessageFactoryEntryStorage(void* (*c)(), const std::wstring& n) {
        ((Messages::MessageFactoryEntry*)data)->Messages::MessageFactoryEntry::MessageFactoryEntry(c, n);
    }
    __forceinline ~MessageFactoryEntryStorage() {
        ((Messages::MessageFactoryEntry*)data)->Messages::MessageFactoryEntry::~MessageFactoryEntry();
    }
    __forceinline Messages::MessageFactoryEntry& get() { return *(Messages::MessageFactoryEntry*)data; }
};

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

// FUNCTION: 0x007852E0
template<class T> void MessageFactoryRegistry::RegisterText(const std::wstring& name)
{
    int len = *(const int*)((const unsigned char*)&name + 0x14);
    const void* data = (*(const unsigned int*)((const unsigned char*)&name + 0x18) >= 8) ? *(void* const*)((const unsigned char*)&name + 4) : (const void*)((const unsigned char*)&name + 4);
    unsigned int key = Crc32Wide((void*)data, len);
    MessageFactoryEntryStorage storage(T::Create, name);
    Messages::MessageFactoryEntry& entry = storage.get();
    Messages::MessageFactoryEntry& slot = entries[key];
    slot.create = entry.create;
    std::wstring& (std::wstring::*assign)(const std::wstring&) = &std::wstring::operator=;
    (slot.name.*assign)(entry.name);
    slot.flag = entry.flag;
}

template void MessageFactoryRegistry::RegisterText<SetFullScreenGUIMessage>(const std::wstring& name);
