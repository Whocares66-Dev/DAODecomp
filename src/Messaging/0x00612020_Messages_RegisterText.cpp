#include "GUI/HideCharGenGUIMessage.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"


unsigned int Crc32Wide(void* data, int length);

namespace stdext {
template<class K, class V> class hash_map {
public:
    V* operator[](const K* key);
};
}

class MessageFactoryRegistry {
public:
    class MessageFactoryEntry {
    public:
        GUI::HideCharGenGUIMessage* (*create)();
        ECBase::ECString name;
        int unk20;
        MessageFactoryEntry(GUI::HideCharGenGUIMessage* (*c)(), const ECBase::ECString& n) : create(c), name(n) {
            unk20 = 0;
        }
        ~MessageFactoryEntry();
    };
    stdext::hash_map<unsigned int, MessageFactoryEntry> table;
    template<class T> void RegisterText(const ECBase::ECString& name);
};

// FUNCTION: 0x00612020
template<> void MessageFactoryRegistry::RegisterText<GUI::HideCharGenGUIMessage>(const ECBase::ECString& name) {
    int length = name.size();
    unsigned int key = Crc32Wide((void*)name.c_str(), length);
    *table[&key] = MessageFactoryEntry(GUI::HideCharGenGUIMessage::Create, name);
}
