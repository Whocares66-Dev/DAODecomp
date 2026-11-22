#include <windows.h>
#include "SetClientOptionMessage.h"  // verified class header (tools/adopt.py)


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




// FUNCTION: 0x0078B520
template<class T> void MessageFactoryRegistry::RegisterText(const std::wstring& name)
{
    int len = name.unk[5];
    const void* data = ((unsigned int)name.unk[6] >= 8) ? (const void*)name.unk[1] : (const void*)&name.unk[1];
    unsigned int key = Crc32Wide((void*)data, len);
    Messages::MessageFactoryEntry entry(T::Create, name);
    Messages::MessageFactoryEntry& slot = entries[key];
    slot.create = entry.create;
    union {
        std::wstring& (std::wstring::*member)(const std::wstring&);
        std::wstring& (__thiscall *function)(std::wstring*, const std::wstring&);
    } assignment;
    assignment.member = &std::wstring::operator=;
    assignment.function(&slot.name, entry.name);
    slot.flag = entry.flag;
}

template void MessageFactoryRegistry::RegisterText<SetClientOptionMessage>(const std::wstring& name);








