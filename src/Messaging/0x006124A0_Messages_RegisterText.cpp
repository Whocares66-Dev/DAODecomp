// Candidate for 0x006124A0 Messages::RegisterText<GUI::GoToQuestMessage>.
#include "GUI/GoToQuestMessage.h"

#pragma inline_depth(0)

unsigned int Crc32Wide(void* data, int length);

namespace Messages {
class MessageFactoryEntry {
public:
    void* (*create)();
    std::wstring name;
    int nameCapacity;
    int unk20;
    __forceinline MessageFactoryEntry(void* (*c)(), const std::wstring& n) : create(c), name(n) {
        unk20 = 0;
    }
    ~MessageFactoryEntry();
    __forceinline MessageFactoryEntry& operator=(const MessageFactoryEntry& other) {
        create = other.create;
        std::wstring& (std::wstring::*assign)(const std::wstring&) = &std::wstring::operator=;
        (name.*assign)(other.name);
        unk20 = other.unk20;
        return *this;
    }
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

// FUNCTION: 0x006124A0
template<> void MessageFactoryRegistry::RegisterText<GUI::GoToQuestMessage>(const std::wstring& name) {
    int length = name.pad[5];
    unsigned int key = Crc32Wide(((const unsigned int*)&name)[6] >= 8 ? (void*)name.pad[1] : (void*)&name.pad[1], length);
    Messages::MessageFactoryEntry entry(GUI::GoToQuestMessage::CreateDefault, name);
    *table[&key] = entry;
}







