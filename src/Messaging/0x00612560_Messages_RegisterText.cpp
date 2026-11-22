// Candidate for 0x00612560 Messages::RegisterText<GUI::GoToCodexMessage>. Check: python tools/daocheck.py <this file>

#include "GUI/GoToCodexMessage.h"  // verified class header (tools/adopt.py)

unsigned int Crc32Wide(void* data, int length);


struct RegisteredText : std::wstring {
    int bufferEnd;
    int length;
    unsigned int capacity;
    RegisteredText(const std::wstring& n) : std::wstring(n) {}

};

namespace Messages {
class MessageFactoryEntry {
public:
    void* (*create)();
    RegisteredText name;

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

// FUNCTION: 0x00612560
template<> void MessageFactoryRegistry::RegisterText<GUI::GoToCodexMessage>(const std::wstring& name) {
    const RegisteredText& text = static_cast<const RegisteredText&>(name);
    int length = text.length;
    unsigned int key = Crc32Wide(text.capacity >= 8 ? (void*)text.pad[1] : (void*)&text.pad[1], length);
    Messages::MessageFactoryEntry entry(GUI::GoToCodexMessage::CreateDefault, name);
    Messages::MessageFactoryEntry* dst = table[&key];
    dst->create = entry.create;
    std::wstring& (std::wstring::*assign)(const std::wstring&) = &std::wstring::operator=;
    (dst->name.*assign)(entry.name);
    dst->unk20 = entry.unk20;
}
