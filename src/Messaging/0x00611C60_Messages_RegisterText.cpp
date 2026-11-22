// Candidate for 0x00611C60 Messages::RegisterText<GUI::ShowJournalGUIMessage>. Check: python tools/daocheck.py <this file>

#include "GUI/ShowJournalGUIMessage.h"
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "StdWString.h"

unsigned int Crc32Wide(void* data, int length);

namespace Messages {
class MessageFactoryEntry {
public:
    Message* (*create)();
    std::wstring name;
    int unk20;
    MessageFactoryEntry(Message* (*c)(), const std::wstring& n) : create(c), name(n) {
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

// FUNCTION: 0x00611C60
template<> void MessageFactoryRegistry::RegisterText<GUI::ShowJournalGUIMessage>(const std::wstring& name) {
    int length = name.size;
    unsigned int key = Crc32Wide(name.cap >= 8 ? name.ptr : (void*)name.buf, length);
    Messages::MessageFactoryEntry entry(GUI::ShowJournalGUIMessage::Create, name);
    *table[&key] = entry;
}
