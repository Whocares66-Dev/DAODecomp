
#include "GUI/GoToGuiWithFollowerMessage.h"  // verified class header (tools/adopt.py)

unsigned int Crc32Wide(void* data, int length);

namespace stdext {
template<class K, class V> class hash_map {
public:
    V* operator[](const K* key);
};
}

namespace Messages {
class MessageFactoryEntry {
public:
    void* (*create)();
    std::wstring name;
    int unk20;
    __forceinline MessageFactoryEntry(void* (*c)(), const std::wstring& n) : create(c), name(n) {
        unk20 = 0;
    }
    ~MessageFactoryEntry();
};
}

class MessageFactoryRegistry {
public:
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> table;
    template<class T> void RegisterText(const std::wstring& name);
};


// FUNCTION: 0x00612860
template<> void MessageFactoryRegistry::RegisterText<GUI::GoToGuiWithFollowerMessage>(const std::wstring& name) {
    int length = name.pad[5];
    unsigned int key = Crc32Wide((unsigned int)name.pad[6] >= 8 ? (void*)name.pad[1] : (void*)&name.pad[1], length);
    Messages::MessageFactoryEntry entry(GUI::GoToGuiWithFollowerMessage::CreateDefault, name);
    Messages::MessageFactoryEntry* slot = table[&key];
    slot->create = entry.create;
    std::wstring& (std::wstring::*assign)(const std::wstring&) = &std::wstring::operator=;
    (slot->name.*assign)(entry.name);
    slot->unk20 = entry.unk20;
}






