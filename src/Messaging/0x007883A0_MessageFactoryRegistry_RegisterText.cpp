#include <windows.h>
#include "PerformSecondaryActionOnTargetUnderCursorMessage.h"  // verified class header (tools/adopt.py)

namespace std {
class wstring {
public:
    int unk0;
    void* p4;
    int unk8[3];
    int len14;
    unsigned int cap18;
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

unsigned int Crc32Wide(void* data, int length);

namespace Messages {
class MessageFactoryEntry {
public:
    Message* (*create)();
    std::wstring name;
    int flag;
    MessageFactoryEntry(Message* (*c)(), const std::wstring& n) : create(c), name(n) {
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

// FUNCTION: 0x007883A0
template<class T> void MessageFactoryRegistry::RegisterText(const std::wstring& name)
{
    int len = name.len14;
    const void* data = (name.cap18 >= 8) ? (const void*)name.p4 : (const void*)&name.p4;
    unsigned int key = Crc32Wide((void*)data, len);
    Messages::MessageFactoryEntry entry(T::Create, name);
    Messages::MessageFactoryEntry& slot = entries[key];
    slot.create = entry.create;
    slot.name = entry.name;
    slot.flag = entry.flag;
}

template void MessageFactoryRegistry::RegisterText<PerformSecondaryActionOnTargetUnderCursorMessage>(const std::wstring& name);
