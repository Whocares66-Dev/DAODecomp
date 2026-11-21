#include "DeleteSelectedScreenshotsMessage.h"  // verified class header (tools/adopt.py)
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

namespace stdext {
template<class K, class V>
class hash_map {
public:
    V& operator[](const K& key);
};
}



unsigned int Crc32Wide(void* data, int length);

namespace Messages {
class MessageFactoryEntry {
public:
    void* create;
    std::wstring name;
    int unk20;
    MessageFactoryEntry(void* f, const std::wstring& n) : create(f), name(n), unk20(0) {}
    ~MessageFactoryEntry();
};
}

class MessageFactoryRegistry {
public:
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> entries;
    template<class T> void RegisterText(const std::wstring& name);
};

// FUNCTION: 0x00626050
template<class T>
void MessageFactoryRegistry::RegisterText(const std::wstring& name)
{
    int len = name.len14;
    const void* data = (name.cap18 >= 8) ? (const void*)name.p4 : (const void*)&name.p4;
    unsigned int key = Crc32Wide((void*)data, len);
    Messages::MessageFactoryEntry entry((void*)T::Create, name);
    Messages::MessageFactoryEntry& slot = entries[key];
    slot.create = entry.create;
    slot.name = entry.name;
    slot.unk20 = entry.unk20;
}

template void MessageFactoryRegistry::RegisterText<DeleteSelectedScreenshotsMessage>(const std::wstring& name);
