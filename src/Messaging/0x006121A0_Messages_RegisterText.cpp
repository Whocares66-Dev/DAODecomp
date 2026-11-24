// Candidate for 0x006121A0 Messages::RegisterText<GUI::HideCraftingGUIMessage>.

#include "HideCraftingGUIMessage.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"


unsigned int Crc32Wide(void* data, int length);



namespace Messages {
class MessageFactoryEntry {
public:
    void* (*create)();
    ECBase::ECString name;
    int unk20;
    MessageFactoryEntry(void* (*c)(), const ECBase::ECString& n) : create(c), name(n) {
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

class Messages_Registry {
public:
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> table;
    template<class T> void RegisterText(const ECBase::ECString& name);
};

// FUNCTION: 0x006121A0
template<> void Messages_Registry::RegisterText<HideCraftingGUIMessage>(const ECBase::ECString& name) {
    int length = name.size();
    unsigned int key = Crc32Wide((void*)name.c_str(), length);
    *table[&key] = Messages::MessageFactoryEntry(HideCraftingGUIMessage::Create, name);
}
