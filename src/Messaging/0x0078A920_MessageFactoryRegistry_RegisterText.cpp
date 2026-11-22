#include <windows.h>
#include "RimUnloadedMessage.h"  // verified class header (tools/adopt.py)


unsigned int Crc32Wide(void* data, int length);


inline void* operator new(unsigned int, void* p) { return p; }

namespace Messages {
class MessageFactoryEntry {
public:
    void* (*create)();
    unsigned int nameStorage[7];
    int flag;
    __forceinline MessageFactoryEntry(void* (*c)(), const std::wstring& n) : create(c) {
        new (nameStorage) std::wstring(n);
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
// FUNCTION: 0x0078A920
template<class T> void MessageFactoryRegistry::RegisterText(const std::wstring& name)
{
    int len = *(const int*)(name.storage + 20);
    const void* data = (*(const unsigned int*)(name.storage + 24) >= 8) ? (const void*)*(void* const*)(name.storage + 4) : (const void*)(name.storage + 4);
    unsigned int key = Crc32Wide((void*)data, len);
    Messages::MessageFactoryEntry entry(T::Create, name);
    Messages::MessageFactoryEntry& slot = entries[key];
    slot.create = entry.create;
    std::wstring& (std::wstring::*assign)(const std::wstring&) = &std::wstring::operator=;
    (reinterpret_cast<std::wstring&>(slot.nameStorage).*assign)(reinterpret_cast<const std::wstring&>(entry.nameStorage));
    slot.flag = entry.flag;
}

template void MessageFactoryRegistry::RegisterText<RimUnloadedMessage>(const std::wstring& name);




