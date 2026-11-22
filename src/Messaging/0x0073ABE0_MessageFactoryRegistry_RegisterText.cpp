#include "CharGenSelectAppearanceAndSoundSetMessage.h"  // verified class header (tools/adopt.py)

// VC8's wide-string implementation stores 28 bytes. The message header
// exposes only the wstring interface, so retain the implementation layout here.
namespace std {
template<class Char> class basic_string {
public:
    int pad[7];
    basic_string(const basic_string& other);
    ~basic_string();
    basic_string& operator=(const basic_string& other);
};
}
unsigned int Crc32Wide(void* data, int length);


namespace Messages {
class MessageFactoryEntry {
public:
    void* create;
    std::basic_string<wchar_t> name;
    int flags;
    MessageFactoryEntry(void* c, const std::wstring& n) : create(c), name(reinterpret_cast<const std::basic_string<wchar_t>&>(n)), flags(0) {}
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

// FUNCTION: 0x0073ABE0
template<class T> void MessageFactoryRegistry::RegisterText(const std::wstring& name)
{
    int len = *(const int*)((const unsigned char*)&name + 0x14);
    const void* data = *(const unsigned int*)((const unsigned char*)&name + 0x18) >= 8 ? *(void* const*)((const unsigned char*)&name + 4) : (const void*)((const unsigned char*)&name + 4);
    unsigned int key = Crc32Wide((void*)data, len);
    Messages::MessageFactoryEntry entry(T::Create, name);
    Messages::MessageFactoryEntry& slot = entries[key];
    slot.create = entry.create;
    slot.name = entry.name;
    slot.flags = entry.flags;
}

template void MessageFactoryRegistry::RegisterText<CharGenSelectAppearanceAndSoundSetMessage>(const std::wstring& name);
