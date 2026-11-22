#include "GUI/PrintToConsoleMessage.h"  // verified class header (tools/adopt.py)
unsigned int Crc32Wide(void* data, int length);

// The registry uses the legacy wide-string ABI: its payload is 28 bytes.
// The verified message header exposes only the first 20 bytes.
namespace Messages {
class MessageFactoryEntry {
public:
    MessageFactoryEntry(void* (*c)(), const std::wstring& n) : create(c), name(n), flags(0) {}
    ~MessageFactoryEntry();
    void* (*create)();
    std::wstring name;
    int nameTail[2];
    unsigned flags;
};
}

namespace stdext {
template<class K, class V> class hash_map {
public:
    V* operator[](const K* key);
};
}

class MessageFactoryRegistry {
public:
    static MessageFactoryRegistry* Get();
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> map;
    template<class T> void RegisterText(const std::wstring& name);
};

#pragma auto_inline(off)

// FUNCTION: 0x00525EF0
template<> void MessageFactoryRegistry::RegisterText<GUI::PrintToConsoleMessage>(const std::wstring& name)
{
    int len = ((const int*)&name)[5];
    void* data;
    if (((const unsigned*)&name)[6] >= 8) data = *(void* const*)((const char*)&name + 4);
    else data = (void*)((const char*)&name + 4);
    unsigned key = Crc32Wide(data, len);
    Messages::MessageFactoryEntry temp(&GUI::PrintToConsoleMessage::Create, name);
    Messages::MessageFactoryEntry* e = map[&key];
    e->create = temp.create;
    std::wstring& (std::wstring::*assign)(const std::wstring&) = &std::wstring::operator=;
    (e->name.*assign)(temp.name);
    e->flags = temp.flags;
}
