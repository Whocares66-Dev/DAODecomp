// Candidate for 0x00611EA0 Messages::RegisterText<GUI::HideConversationGUIMessage>.

#include "GUI/HideConversationGUIMessage.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"


unsigned int Crc32Wide(void* data, int length);

namespace Messages {
class MessageFactoryEntry {
public:
    Message* (*create)();
    ECBase::ECString name;
    int unk20;
    MessageFactoryEntry(Message* (*c)(), const ECBase::ECString& n) : create(c), name(n) {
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
    template<class T> void RegisterText(const ECBase::ECString& name);
};

// FUNCTION: 0x00611EA0
template<> void MessageFactoryRegistry::RegisterText<GUI::HideConversationGUIMessage>(const ECBase::ECString& name) {
    int length = name.size();
    unsigned int key = Crc32Wide((void*)name.c_str(), length);
    *table[&key] = Messages::MessageFactoryEntry(GUI::HideConversationGUIMessage::Create, name);
}
