#include <windows.h>
#include "DisplayFloatyMessage.h"  // verified class header (tools/adopt.py)

unsigned int Crc32Wide(void* data, int length);

// The verified string declaration omits the external copy-assignment operation.
class StringAssignment {
public:
    std::wstring& FUN_004C2AB0(const std::wstring& other);
};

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

// FUNCTION: 0x00789D20
template<class T> void MessageFactoryRegistry::RegisterText(const std::wstring& name)
{
    int len = name.pad[5];
    const void* data = ((unsigned int)name.pad[6] >= 8) ? (const void*)name.pad[1] : (const void*)&name.pad[1];
    unsigned int key = Crc32Wide((void*)data, len);
    Messages::MessageFactoryEntry entry(T::Create, name);
    Messages::MessageFactoryEntry& slot = entries[key];
    slot.create = entry.create;
    reinterpret_cast<StringAssignment*>(&slot.name)->FUN_004C2AB0(entry.name);
    slot.flag = entry.flag;
}

template void MessageFactoryRegistry::RegisterText<DisplayFloatyMessage>(const std::wstring& name);
