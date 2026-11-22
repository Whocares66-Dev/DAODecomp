#include <windows.h>
#include "GUIDialogResultMessage.h"  // verified class header (tools/adopt.py)

unsigned int Crc32Wide(void* data, int length);

namespace Messages {
class MessageFactoryEntry {
public:
    void* (*create)();
    std::wstring name;
    int flag;
    __forceinline MessageFactoryEntry(void* (*c)(), const std::wstring& n) : create(c), name(n) {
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

#pragma inline_depth(0)
#pragma auto_inline(off)

// FUNCTION: 0x005DC200
template<class T> void MessageFactoryRegistry::RegisterText(const std::wstring& name)
{
    int len = name.unk0[5];
    const void* data = ((unsigned int)name.unk0[6] >= 8) ? (const void*)name.unk0[1] : (const void*)&name.unk0[1];
    unsigned int key = Crc32Wide((void*)data, len);
    Messages::MessageFactoryEntry entry(T::Create, name);
    Messages::MessageFactoryEntry& slot = entries[key];
    slot.create = entry.create;
    std::wstring& (std::wstring::*assign)(const std::wstring&) = &std::wstring::operator=;
    (slot.name.*assign)(entry.name);
    slot.flag = entry.flag;
}

template void MessageFactoryRegistry::RegisterText<GUIDialogResultMessage>(const std::wstring& name);
