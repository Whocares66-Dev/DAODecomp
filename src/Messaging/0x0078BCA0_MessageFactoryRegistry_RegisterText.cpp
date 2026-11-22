#include <windows.h>
#include "TakeScreenshotMessage.h"  // verified class header (tools/adopt.py)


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

#pragma auto_inline(off)

// FUNCTION: 0x0078BCA0
template<class T> void MessageFactoryRegistry::RegisterText(const std::wstring& name)
{
    int len = name.pad[5];
    const void* data = ((unsigned int)name.pad[6] >= 8) ? (const void*)name.pad[1] : (const void*)&name.pad[1];
    unsigned int key = Crc32Wide((void*)data, len);
    Messages::MessageFactoryEntry entry(T::Create, name);
    Messages::MessageFactoryEntry& slot = entries[key];
    slot.create = entry.create;
    std::wstring& (std::wstring::*assign)(const std::wstring&) = &std::wstring::operator=;
    (slot.name.*assign)(entry.name);
    slot.flag = entry.flag;
}

template void MessageFactoryRegistry::RegisterText<TakeScreenshotMessage>(const std::wstring& name);

