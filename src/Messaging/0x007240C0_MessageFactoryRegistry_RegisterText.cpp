#include "AddInDetailsMessage.h"  // verified class header (tools/adopt.py)
unsigned int Crc32Wide(void* data, int length);


namespace Messages {
class MessageFactoryEntry {
public:
    void* (*create)();
    std::wstring name;
    int unk1C;
    int unk20;
    __forceinline MessageFactoryEntry(void* (*c)(), const std::wstring& n) : create(c), name(n) {
        unk20 = 0;
    }
    ~MessageFactoryEntry();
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
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> entries;
    template<class T> void RegisterText(const std::wstring& name);
};

// FUNCTION: 0x007240C0
template<> void MessageFactoryRegistry::RegisterText<AddInDetailsMessage>(const std::wstring& name) {
    int length = name.pad[5];
    unsigned int key = Crc32Wide(((const unsigned int*)name.pad)[6] >= 8 ? (void*)name.pad[1] : (void*)&name.pad[1], length);
    Messages::MessageFactoryEntry entry(AddInDetailsMessage::Create, name);
    Messages::MessageFactoryEntry* slot = entries[&key];
    slot->create = entry.create;
    std::wstring& (std::wstring::*assign)(const std::wstring&) = &std::wstring::operator=;
    (slot->name.*assign)(entry.name);
    slot->unk20 = entry.unk20;
}
