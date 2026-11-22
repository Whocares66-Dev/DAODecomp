#include "AddInStatusMessage.h"  // verified class header (tools/adopt.py)
// The game calls the out-of-line wide string assignment operator.
#pragma warning(disable: 4483)
extern "C" void __cdecl __identifier("??4wstring@std@@QAEAAV01@ABV01@@Z")();
typedef std::wstring& (__thiscall *WideStringAssign)(std::wstring*, const std::wstring&);

namespace Messages {

struct MessageFactoryEntry {
    void* create;
    std::wstring name;
    int unk14[3];
    int flags;
    MessageFactoryEntry(void* c, const std::wstring& n) : create(c), name(n), flags(0) {}
    ~MessageFactoryEntry();
};
}

namespace stdext {
template<class K, class V> class hash_map {
public:
    V* operator[](const K* key);
};
}

unsigned int Crc32Wide(void* data, int length);

class MessageFactoryRegistry {
public:
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> entries;
    template<class T> void RegisterText(const std::wstring& name);
};

// FUNCTION: 0x00724180
template<class T> void MessageFactoryRegistry::RegisterText(const std::wstring& name)
{
    int len = *(const int*)((const unsigned char*)&name + 0x14);
    const void* data = *(const unsigned int*)((const unsigned char*)&name + 0x18) >= 8 ? *(void* const*)((const unsigned char*)&name + 4) : (const void*)((const unsigned char*)&name + 4);
    unsigned int key = Crc32Wide((void*)data, len);
    Messages::MessageFactoryEntry entry(T::Create, name);
    Messages::MessageFactoryEntry* slot = entries[&key];
    slot->create = entry.create;
    reinterpret_cast<WideStringAssign>(&__identifier("??4wstring@std@@QAEAAV01@ABV01@@Z"))(&slot->name, entry.name);
    slot->flags = entry.flags;
}

template void MessageFactoryRegistry::RegisterText<AddInStatusMessage>(const std::wstring& name);
