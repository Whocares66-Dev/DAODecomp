// Candidate for 0x00611F60 Messages::RegisterText<GUI::ShowCharGenGUIMessage>.

#include "GUI/ShowCharGenGUIMessage.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"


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
        Messages::Message* (*create)();
        ECBase::ECString name;
        int unk20;
        MessageFactoryEntry(Messages::Message* (*c)(), const ECBase::ECString& n) : create(c), name(n) {
            unk20 = 0;
        }
        ~MessageFactoryEntry();
    };
}

class MessageFactoryRegistry {
public:
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> table;
    template<class T> void RegisterText(const ECBase::ECString& name);
};

// FUNCTION: 0x00611F60
template<> void MessageFactoryRegistry::RegisterText<GUI::ShowCharGenGUIMessage>(const ECBase::ECString& name) {
    int length = name.size();
    unsigned int key = Crc32Wide((void*)name.c_str(), length);
    *table[&key] = Messages::MessageFactoryEntry(GUI::ShowCharGenGUIMessage::Create, name);
}
