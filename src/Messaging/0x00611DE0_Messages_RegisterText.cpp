// Candidate for 0x00611DE0 Messages::RegisterText<GUI::ShowConversationGUIMessage>.

#include "GUI/ShowConversationGUIMessage.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    int pad0;
    int buf[4];
    int len;
    unsigned int cap;
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

unsigned int Crc32Wide(void* data, int length);

namespace Messages {
class MessageFactoryEntry {
public:
    Messages::Message* (*create)();
    std::wstring name;
    int unk20;
    MessageFactoryEntry(Messages::Message* (*c)(), const std::wstring& n) : create(c), name(n) {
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

namespace Messages {
class Registry {
public:
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> table;
    template<class T> void RegisterText(const std::wstring& name);
};
}

// FUNCTION: 0x00611DE0
template<> void Messages::Registry::RegisterText<GUI::ShowConversationGUIMessage>(const std::wstring& name) {
    int length = name.len;
    unsigned int key = Crc32Wide(name.cap >= 8 ? (void*)name.buf[0] : (void*)&name.buf[0], length);
    Messages::MessageFactoryEntry entry(GUI::ShowConversationGUIMessage::Create, name);
    *table[&key] = entry;
}
