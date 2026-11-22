#include <windows.h>
#include "LoadExternalSaveMessage.h"  // verified class header (tools/adopt.py)

struct WStringLayout {
    int unk0;
    void* p4;
    int unk8[3];
    int len14;
    unsigned int cap18;
};

unsigned int Crc32Wide(void* data, int length);

namespace Messages {
class MessageFactoryEntry {
public:
    void* (*create)();
    std::wstring name;
    int nameStorage[6];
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
// FUNCTION: 0x00786960
template<class T> void MessageFactoryRegistry::RegisterText(const std::wstring& name)
{
    const WStringLayout& layout = reinterpret_cast<const WStringLayout&>(name);
    int len = layout.len14;
    const void* data = (layout.cap18 >= 8) ? (const void*)layout.p4 : (const void*)&layout.p4;
    unsigned int key = Crc32Wide((void*)data, len);
    Messages::MessageFactoryEntry entry(T::Create, name);
    Messages::MessageFactoryEntry& slot = entries[key];
    slot.create = entry.create;
    std::wstring& (std::wstring::*assign)(const std::wstring&) = &std::wstring::operator=;
    (slot.name.*assign)(entry.name);
    slot.flag = entry.flag;
}

template void MessageFactoryRegistry::RegisterText<LoadExternalSaveMessage>(const std::wstring& name);
