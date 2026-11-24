// Candidate for 0x006123E0 Messages::RegisterText<GUI::UpdateFloatyLayerStageSizeMessage>.

#include "GUI/UpdateFloatyLayerStageSizeMessage.h"  // verified class header (tools/adopt.py)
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
        GUI::UpdateFloatyLayerStageSizeMessage* (*create)();
        ECBase::ECString name;
        int unk20;
        MessageFactoryEntry(GUI::UpdateFloatyLayerStageSizeMessage* (*c)(), const ECBase::ECString& n) : create(c), name(n) {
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

// FUNCTION: 0x006123E0
template<> void MessageFactoryRegistry::RegisterText<GUI::UpdateFloatyLayerStageSizeMessage>(const ECBase::ECString& name) {
    int length = name.size();
    unsigned int key = Crc32Wide((void*)name.c_str(), length);
    *table[&key] = Messages::MessageFactoryEntry(GUI::UpdateFloatyLayerStageSizeMessage::Create, name);
}
