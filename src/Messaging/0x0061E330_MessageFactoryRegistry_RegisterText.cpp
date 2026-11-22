#include "SetForwardingIdMessage.h"  // verified class header (tools/adopt.py)

unsigned int Crc32Wide(void* data, int length);


namespace Messages {
class MessageFactoryEntry {
public:
    void* (*create)();
    std::wstring name;
    int unk18[2];
    int unk20;
    MessageFactoryEntry(void* (*c)(), const std::wstring& n) : create(c), name(n) {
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
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> table;
    template<class T> void RegisterText(const std::wstring& name);
};

// FUNCTION: 0x0061E330
template<> void MessageFactoryRegistry::RegisterText<SetForwardingIdMessage>(const std::wstring& name) {
    int length = reinterpret_cast<const int*>(&name)[5];
    unsigned int key = Crc32Wide(reinterpret_cast<const unsigned int*>(&name)[6] >= 8 ? (void*)name.pad[1] : (void*)&name.pad[1], length);
    Messages::MessageFactoryEntry entry(SetForwardingIdMessage::Create, name);
    Messages::MessageFactoryEntry* dst = table[&key];
    dst->create = entry.create;
    std::wstring& (std::wstring::*assign)(const std::wstring&) = &std::wstring::operator=;
    (dst->name.*assign)(entry.name);
    dst->unk20 = entry.unk20;
}


