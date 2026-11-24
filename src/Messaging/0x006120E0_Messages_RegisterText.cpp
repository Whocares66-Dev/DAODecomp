#include "ECBase/ECString.h"
// Candidate for 0x006120E0 Messages::RegisterText<GUI::ShowCraftingGUIMessage>.



unsigned int Crc32Wide(void* data, int length);

namespace GUI {
class ShowCraftingGUIMessage {
public:
    static void* Create();
};
}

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

namespace Messages {
class MessageRegistry {
public:
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> table;
    template<class T> void RegisterText(const ECBase::ECString& name);
};
}

// FUNCTION: 0x006120E0
template<> void Messages::MessageRegistry::RegisterText<GUI::ShowCraftingGUIMessage>(const ECBase::ECString& name) {
    int length = name.size();
    unsigned int key = Crc32Wide((void*)name.c_str(), length);
    *table[&key] = Messages::MessageFactoryEntry(GUI::ShowCraftingGUIMessage::Create, name);
}
