#include "UploadSelectedScreenshotsMessage.h"  // verified class header (tools/adopt.py)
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
    void* unk0;
    std::wstring name;
    int unk1C;
    MessageFactoryEntry(void* f, const std::wstring& n) : unk0(f), name(n), unk1C(0) {}
    ~MessageFactoryEntry();
};
}

class MessageFactoryRegistry {
public:
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> entries;
    template<class T> void RegisterText(const std::wstring& name);
};

// FUNCTION: 0x00625F90
template<class T>
void MessageFactoryRegistry::RegisterText(const std::wstring& name)
{
    int len = name.len14;
    const void* data = (name.cap18 >= 8) ? (const void*)name.p4 : (const void*)&name.p4;
    unsigned int key = Crc32Wide((void*)data, len);
    Messages::MessageFactoryEntry entry((void*)T::Create, name);
    Messages::MessageFactoryEntry& slot = entries[key];
    slot.unk0 = entry.unk0;
    slot.name = entry.name;
    slot.unk1C = entry.unk1C;
}

template void MessageFactoryRegistry::RegisterText<UploadSelectedScreenshotsMessage>(const std::wstring& name);
