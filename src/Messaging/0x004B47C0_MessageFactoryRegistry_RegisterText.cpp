#include "BuyDownloadMessage.h"  // verified class header (tools/adopt.py)
// The registry uses the original 28-byte string ABI.  The verified message
// header exposes only its 12-byte string prefix; retain the registry's tail.
namespace std {
template<class Char> class basic_string {
public:
    void operator=(const wstring& other);
};
}

unsigned int Crc32Wide(void* data, int length);

namespace Messages {
class MessageFactoryEntry {
public:
    void* (*create)();
    std::wstring name;
    int stringTail[4];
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

// FUNCTION: 0x004B47C0
template<class T> void MessageFactoryRegistry::RegisterText(const std::wstring& name)
{
    int len = *(const int*)((const char*)&name + 0x14);
    const void* data = (*(const unsigned int*)((const char*)&name + 0x18) >= 8)
        ? *(const void* const*)((const char*)&name + 4) : (const char*)&name + 4;
    unsigned int key = Crc32Wide((void*)data, len);
    Messages::MessageFactoryEntry entry(T::Create, name);
    Messages::MessageFactoryEntry& slot = entries[key];
    slot.create = entry.create;
    *(std::basic_string<wchar_t>*)&slot.name = entry.name;
    slot.flag = entry.flag;
}

template void MessageFactoryRegistry::RegisterText<BuyDownloadMessage>(const std::wstring& name);
